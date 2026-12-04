#include "app_bridge.h"

#include "command_inbox.h"
#include "log.h"
#include "settings_commands.h"
#include "shared/hotkey_combo.h"
#include "shared/ipc.h"
#include "status_writer.h"

#include <windows.h>


namespace aa {

namespace {
constexpr size_t kMaxLocalCommands = 64;
// Com a janela do app aberta a tela atualiza 10x por segundo; sem ela so e preciso notar quando ela aparecer.
constexpr DWORD kPollWithAppMs = 50;
constexpr DWORD kPollIdleMs = 250;
}

AppBridge::AppBridge(const Config &config, std::wstring iniPath, const Metrics &metrics)
    : metrics_(metrics), iniPath_(std::move(iniPath)), shown_(config) {}

void AppBridge::start(std::function<void()> onHotkey) {
    if (running_) return;
    if (shown_.appEnabled && onHotkey) {
        hotkey::Combo combo;
        if (!hotkey::parse(shown_.hotkey, combo)) hotkey::parse(hotkey::kDefault, combo);
        hotkeys_.start(combo, std::move(onHotkey));
    }
    wakeEvent_ = CreateEventW(nullptr, FALSE, FALSE, nullptr); // auto-reset
    running_ = true;
    thread_ = std::thread(&AppBridge::run, this);
}

void AppBridge::stop() {
    hotkeys_.stop();
    running_ = false;
    wake();
    if (thread_.joinable()) thread_.join();
    if (wakeEvent_) {
        CloseHandle(wakeEvent_);
        wakeEvent_ = nullptr;
    }
}

void AppBridge::wake() {
    if (wakeEvent_) SetEvent(wakeEvent_);
}

bool AppBridge::takePending(Config &out) {
    if (!dirty_.load(std::memory_order_acquire)) return false;
    std::lock_guard<std::mutex> lock(mutex_);
    out = shown_;
    dirty_.store(false, std::memory_order_release);
    return true;
}

void AppBridge::setSoundStatus(bool loaded, const std::string &error) {
    std::lock_guard<std::mutex> lock(mutex_);
    soundsLoaded_ = loaded;
    soundError_ = error;
}

PanelSnapshot AppBridge::snapshot() const {
    PanelSnapshot s;
    constexpr auto relaxed = std::memory_order_relaxed;
    s.paused = metrics_.paused.load(relaxed);
    s.pedal = metrics_.pedal.load(relaxed);
    s.speedKmh = metrics_.speedKmh.load(relaxed);
    s.heldS = metrics_.heldS.load(relaxed);
    s.sound = static_cast<SoundState>(metrics_.sound.load(relaxed));
    std::lock_guard<std::mutex> lock(mutex_);
    s.soundsLoaded = soundsLoaded_;
    s.soundError = soundError_;
    s.config = shown_;
    s.unsaved = unsaved_;
    s.lastCommandOk = lastOk_;
    s.lastCommandResult = lastResult_;
    return s;
}

void AppBridge::submit(const std::string &action) {
    Command cmd;
    // O formato exige um numero de sequencia; o do painel e sempre 0 ("local", sem confirmacao em arquivo).
    if (!parseCommandLine("1 " + action, cmd)) {
        log::warn("Comando do painel recusado: '%s'", action.c_str());
        return;
    }
    cmd.seq = 0;
    std::lock_guard<std::mutex> lock(mutex_);
    if (localCommands_.size() < kMaxLocalCommands) localCommands_.push_back(std::move(cmd));
    wake(); // o painel espera a resposta logo: nao deixa a thread dormir ate o proximo ciclo
}

// A thread dorme ate acontecer algo: comando do painel (wakeEvent_), arquivo novo na pasta do IPC (command.txt do app)
// ou o fim do prazo. Sem app aberto o prazo e longo e nao ha gravacao: no jogo, com o painel interno, ela fica quase
// parada. (O app, por sua vez, so grava o command.txt com a janela aberta, quando o prazo e curto.)
void AppBridge::run() {
    const std::wstring folder = ipc::folder();
    HANDLE change = folder.empty() ? INVALID_HANDLE_VALUE
                                   : FindFirstChangeNotificationW(folder.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);
    HANDLE handles[2] = {static_cast<HANDLE>(wakeEvent_), change};
    const DWORD handleCount = (change != INVALID_HANDLE_VALUE) ? 2 : 1;

    bool appWasOpen = false;
    bool publishDue = true; // uma gravacao na partida (quem abrir o app depois ja encontra o arquivo)
    while (running_) {
        if (handleCommands()) publishDue = true; // a resposta do comando vai no status.json
        const bool appOpen = FindWindowW(ipc::kAppWindowClass, nullptr) != nullptr;
        if (appOpen && !appWasOpen) publishDue = true; // o app acabou de abrir: mostra o estado ja
        appWasOpen = appOpen;
        if (publishDue || (appOpen && GetTickCount64() - lastPublishMs_ >= ipc::kLiveMs)) {
            publish();
            publishDue = false;
        }

        const DWORD result = WaitForMultipleObjects(handleCount, handles, FALSE, appOpen ? kPollWithAppMs : kPollIdleMs);
        if (result == WAIT_OBJECT_0 + 1) FindNextChangeNotification(change);
    }
    if (change != INVALID_HANDLE_VALUE) FindCloseChangeNotification(change);
}

bool AppBridge::handleCommands() {
    std::vector<Command> commands = takeCommands();
    {
        std::lock_guard<std::mutex> lock(mutex_);
        for (Command &c : localCommands_) commands.push_back(std::move(c));
        localCommands_.clear();
    }
    if (commands.empty()) return false;

    for (const Command &cmd : commands) execute(cmd);
    return true;
}

void AppBridge::execute(const Command &cmd) {
    if (cmd.seq != 0 && cmd.seq <= lastSeq_) return; // reenvio do mesmo comando do app

    CommandOutcome outcome;
    Config snapshot;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        outcome = interpretCommand(cmd, shown_);
        if (outcome.configChanged) {
            dirty_.store(true, std::memory_order_release);
            unsaved_ = true;
        }
        snapshot = shown_;
    }
    if (outcome.saveRequested) {
        outcome.ok = saveConfig(iniPath_, snapshot);
        outcome.message = outcome.ok ? "Ajustes salvos no trailer_sounds.ini."
                                     : "Nao consegui gravar o trailer_sounds.ini (pasta protegida?).";
        if (outcome.ok) {
            std::lock_guard<std::mutex> lock(mutex_);
            unsaved_ = false;
        }
    }
    if (outcome.reloadHotkey) {
        reloadHotkey();
        std::lock_guard<std::mutex> lock(mutex_);
        outcome.message = "Atalho: " + shown_.hotkey;
    }
    {
        std::lock_guard<std::mutex> lock(mutex_);
        lastOk_ = outcome.ok;
        lastResult_ = outcome.message;
    }
    if (cmd.seq != 0) lastSeq_ = cmd.seq;
    if (!outcome.ok) log::warn("Comando '%s': %s", cmd.action.c_str(), outcome.message.c_str());
}

void AppBridge::reloadHotkey() {
    const Config fromFile = loadConfig(iniPath_);
    hotkey::Combo combo;
    if (!hotkey::parse(fromFile.hotkey, combo)) return;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        shown_.hotkey = fromFile.hotkey;
    }
    hotkeys_.setCombo(combo);
}

void AppBridge::publish() {
    const PanelSnapshot s = snapshot();
    StatusInfo info;
    info.config = &s.config;
    info.paused = s.paused;
    info.pedal = s.pedal;
    info.speedKmh = s.speedKmh;
    info.heldS = s.heldS;
    info.sound = s.sound;
    info.unsaved = s.unsaved;
    info.configPath = ipc::narrow(iniPath_);
    info.soundsLoaded = s.soundsLoaded;
    info.soundError = s.soundError;
    info.lastCommandSeq = lastSeq_;
    info.lastCommandOk = s.lastCommandOk;
    info.lastCommandResult = s.lastCommandResult;
    writeStatus(info);
    lastPublishMs_ = GetTickCount64();
}

} // namespace aa
