#pragma once
// Ponte entre o jogo e a tela (painel dentro do jogo ou TrailerSounds.exe), numa thread propria:
//   - le command.txt (app externo) e os comandos do painel e aplica numa copia dos ajustes;
//   - grava status.json na partida, a cada comando e 10x por segundo enquanto a janela do app existir
//     (sem leitor nao ha gravacao: nada de escrever em Documentos o tempo todo);
//   - chama o atalho (abre o painel / o app).
// A thread do jogo nunca espera por ela: publica Metrics (atomicos) e pega os ajustes novos
// com takePending().
#include "brake_sounds.h"
#include "command_inbox.h"
#include "config.h"
#include "hotkeys.h"
#include "overlay/panel_host.h"

#include <atomic>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace aa {

// Escrito pela thread do jogo, lido pela ponte.
struct Metrics {
    std::atomic<float> pedal{0.0f};
    std::atomic<float> speedKmh{0.0f};
    std::atomic<float> heldS{0.0f};
    std::atomic<int> sound{0}; // SoundState
    std::atomic<bool> paused{true};
};

class AppBridge final : public PanelHost {
public:
    AppBridge(const Config &config, std::wstring iniPath, const Metrics &metrics);
    AppBridge(const AppBridge &) = delete;
    AppBridge &operator=(const AppBridge &) = delete;
    ~AppBridge() override { stop(); }

    // onHotkey roda na thread do teclado (so deve abrir/fechar a tela).
    void start(std::function<void()> onHotkey);
    void stop();

    // Thread do jogo: true quando a tela mudou os ajustes desde a ultima chamada. hasPending() e a pergunta barata
    // (um atomic), para nao montar uma Config a cada frame.
    bool hasPending() const { return dirty_.load(std::memory_order_acquire); }
    bool takePending(Config &out);

    // Qualquer thread: resultado do carregamento dos sons (que roda em segundo plano).
    void setSoundStatus(bool loaded, const std::string &error);

    // PanelHost (qualquer thread)
    PanelSnapshot snapshot() const override;
    void submit(const std::string &action) override;

private:
    void run();
    bool handleCommands(); // true se havia comando (a resposta precisa ir para o status.json)
    void execute(const Command &cmd);
    void publish();
    void reloadHotkey();
    void wake(); // tira a thread da espera (comando novo do painel, parada)

    const Metrics &metrics_;
    const std::wstring iniPath_;

    mutable std::mutex mutex_; // protege tudo desta secao
    Config shown_;             // ajustes vistos pela tela; vao para o jogo via takePending
    std::atomic<bool> dirty_{false}; // escrito sob mutex_; lido sem lock por hasPending()
    bool soundsLoaded_ = true;       // ate o carregamento terminar, a tela nao mostra erro
    std::string soundError_;
    bool unsaved_ = false;
    bool lastOk_ = true;
    std::string lastResult_;
    std::vector<Command> localCommands_; // vindos do painel (seq = 0)

    // So a thread da ponte mexe nestes.
    long long lastSeq_ = 0;
    unsigned long long lastPublishMs_ = 0;

    HotkeyListener hotkeys_;
    void *wakeEvent_ = nullptr; // HANDLE de um evento: submit() e stop() acordam a thread
    std::atomic<bool> running_{false};
    std::thread thread_;
};

} // namespace aa
