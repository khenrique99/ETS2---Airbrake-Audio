// Trailer Sounds: plugin de telemetria para Euro Truck Simulator 2 / American Truck Simulator.
//
// SO LEITURA. Le o pedal de freio e a velocidade pelo SCS Telemetry SDK oficial e toca som.
// Nao muda temperatura do freio, forca de frenagem nem fisica, e nunca toca na memoria do
// jogo: convive com outros plugins de freio/telemetria.
//
// Aqui ficam so as entradas do SDK e a ligacao entre os componentes:
//   BrakeSounds (logica)  ->  AudioEngine (XAudio2)
//   BlinkerAlarm (logica) ->  AudioEngine (alarme sonoro da seta)
//   AppBridge (thread)    <->  painel dentro do jogo (Overlay) ou TrailerSounds.exe (status.json / command.txt)
#include "app_bridge.h"
#include "app_launcher.h"
#include "audio_engine.h"
#include "blinker_alarm.h"
#include "brake_sounds.h"
#include "config.h"
#include "legacy_install.h"
#include "log.h"
#include "overlay/overlay.h"
#include "scs_sdk_min.h"
#include "shared/ipc.h"
#include "version.h"

#include <objbase.h>
#include <windows.h>

#include <cmath>
#include <memory>
#include <string>

namespace aa {

namespace {

struct Plugin {
    Config config;
    AudioEngine audio;
    BrakeSounds sounds{audio, config};
    BlinkerAlarm blinker{audio, config};
    Metrics metrics;
    std::unique_ptr<AppBridge> bridge;
    bool comInitialized = false;
    bool paused = true;

    // Valores dos canais (escritos pelo jogo antes do frame_end).
    float pedal = 0.0f;   // 0..1
    float speedMs = 0.0f; // m/s
    bool leftLamp = false;       // lampada da seta (pisca), nao a alavanca
    bool rightLamp = false;
    bool trailerCoupled = false; // primeiro reboque engatado
};

// Atalho (thread do teclado): abre/fecha o painel dentro do jogo; se ele nao estiver disponivel
// (modo external, jogo fora do DirectX 11, TruckersMP) abre o TrailerSounds.exe.
void onHotkey() {
    Overlay &overlay = Overlay::instance();
    if (overlay.active()) overlay.toggle();
    else log::info("%s", showSettingsApp().c_str());
}

// Quem vem do Airbrake Audio: copia os ajustes do airbrake_audio.ini para o trailer_sounds.ini (uma vez).
void migrateLegacyIni(const std::wstring &directory, const std::wstring &iniPath) {
    std::string oldText;
    if (!ipc::readAll(directory + legacy::kIniName, oldText)) return;
    std::string newText;
    ipc::readAll(iniPath, newText);
    const std::string migrated = legacy::migrateIni(newText, oldText);
    if (migrated.empty()) return;
    if (ipc::writeAtomic(iniPath, migrated)) log::info("Ajustes copiados do airbrake_audio.ini antigo.");
    else log::warn("Nao consegui copiar os ajustes do airbrake_audio.ini (pasta protegida?).");
}

// O plugin antigo e este abririam o mesmo atalho e desviariam o mesmo Present: so um pode rodar.
bool legacyPluginPresent(const std::wstring &directory) {
    return GetFileAttributesW((directory + legacy::kDllName).c_str()) != INVALID_FILE_ATTRIBUTES;
}

// Alocado no heap de proposito: um objeto estatico juntaria as threads no descarregamento da
// DLL, o que pode travar sob o loader lock se o jogo nao chamar shutdown.
Plugin *g_plugin = nullptr;

double nowSeconds() {
    static const LARGE_INTEGER frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) / static_cast<double>(frequency.QuadPart);
}

// Relaxed: cada metrica e independente e so a tela le (sem ordem entre elas); evita a barreira completa
// que o store padrao (seq_cst) faz a cada frame.
void publishMetrics(Plugin &p, double now, float speedKmh) {
    constexpr auto relaxed = std::memory_order_relaxed;
    p.metrics.pedal.store(p.pedal, relaxed);
    p.metrics.speedKmh.store(speedKmh, relaxed);
    p.metrics.heldS.store(p.sounds.heldSeconds(now), relaxed);
    p.metrics.sound.store(static_cast<int>(p.sounds.state()), relaxed);
}

void onFrameEnd(Plugin &p) {
    // Quase sempre nao ha ajuste novo: um atomic basta, sem montar uma Config (tres strings) a cada frame.
    if (p.bridge && p.bridge->hasPending()) {
        Config updated;
        if (p.bridge->takePending(updated)) {
            p.sounds.applyConfig(updated);
            p.blinker.applyConfig(updated);
        }
    }
    if (p.paused) return;

    const double now = nowSeconds();
    const float speedKmh = std::fabs(p.speedMs) * 3.6f;
    p.sounds.update(p.pedal, speedKmh, now);
    p.blinker.update(p.leftLamp, p.rightLamp, p.trailerCoupled, now);
    publishMetrics(p, now, speedKmh);
}

void onChannel(const scs_string_t, const scs_u32_t, const scs_value_t *value, const scs_context_t context) {
    auto *destination = static_cast<float *>(context);
    if (destination) *destination = (value && value->type == SCS_VALUE_TYPE_float) ? value->value_float : 0.0f;
}

// Canais booleanos (lampadas da seta, reboque engatado). Sem valor (ex.: sem reboque) = falso.
void onBoolChannel(const scs_string_t, const scs_u32_t, const scs_value_t *value, const scs_context_t context) {
    auto *destination = static_cast<bool *>(context);
    if (destination) *destination = value && value->type == SCS_VALUE_TYPE_bool && value->value_bool != 0;
}

void onEvent(const scs_event_t event, const void *, const scs_context_t) {
    if (!g_plugin) return;
    Plugin &p = *g_plugin;
    switch (event) {
    case SCS_TELEMETRY_EVENT_frame_end: onFrameEnd(p); break;
    case SCS_TELEMETRY_EVENT_paused:
        p.paused = true;
        p.metrics.paused = true;
        p.sounds.stopAll();
        p.blinker.stopAll();
        break;
    case SCS_TELEMETRY_EVENT_started:
        p.paused = false;
        p.metrics.paused = false;
        p.sounds.resume(nowSeconds());
        break;
    default: break;
    }
}

// Seta e engate sao so um enfeite (o alarme): se o jogo nao tiver o canal, o freio segue funcionando.
void registerBlinkerChannels(const scs_telemetry_init_params_v100_t &params, Plugin &p) {
    const scs_u32_t onChange = SCS_TELEMETRY_CHANNEL_FLAG_none;
    const scs_u32_t withEmpty = SCS_TELEMETRY_CHANNEL_FLAG_no_value; // chama tambem sem reboque
    auto reg = [&](const char *name, scs_u32_t flags, bool *destination) {
        return params.register_for_channel(name, SCS_U32_NIL, SCS_VALUE_TYPE_bool, flags, onBoolChannel,
                                           destination) == SCS_RESULT_ok;
    };
    if (!reg(SCS_TELEMETRY_TRUCK_CHANNEL_light_lblinker, onChange, &p.leftLamp) ||
        !reg(SCS_TELEMETRY_TRUCK_CHANNEL_light_rblinker, onChange, &p.rightLamp)) {
        log::warn("Sem os canais da seta: o alarme sonoro da seta nao vai tocar.");
    }
    if (!reg(SCS_TELEMETRY_TRAILER0_CHANNEL_connected, withEmpty, &p.trailerCoupled) &&
        !reg(SCS_TELEMETRY_TRAILER_CHANNEL_connected, withEmpty, &p.trailerCoupled)) {
        log::warn("Sem o canal de engate do reboque: o alarme sonoro da seta nao vai tocar.");
    }
}

bool registerTelemetry(const scs_telemetry_init_params_v100_t &params, Plugin &p) {
    const scs_u32_t flags = SCS_TELEMETRY_CHANNEL_FLAG_each_frame | SCS_TELEMETRY_CHANNEL_FLAG_no_value;
    registerBlinkerChannels(params, p);
    return params.register_for_event(SCS_TELEMETRY_EVENT_frame_end, onEvent, nullptr) == SCS_RESULT_ok &&
           params.register_for_event(SCS_TELEMETRY_EVENT_paused, onEvent, nullptr) == SCS_RESULT_ok &&
           params.register_for_event(SCS_TELEMETRY_EVENT_started, onEvent, nullptr) == SCS_RESULT_ok &&
           params.register_for_channel(SCS_TELEMETRY_TRUCK_CHANNEL_input_brake, SCS_U32_NIL, SCS_VALUE_TYPE_float,
                                       flags, onChannel, &p.pedal) == SCS_RESULT_ok &&
           params.register_for_channel(SCS_TELEMETRY_TRUCK_CHANNEL_speed, SCS_U32_NIL, SCS_VALUE_TYPE_float, flags,
                                       onChannel, &p.speedMs) == SCS_RESULT_ok;
}

void destroyPlugin() {
    if (!g_plugin) return;
    Plugin *p = g_plugin;
    g_plugin = nullptr;
    Overlay::instance().shutdown(); // antes da ponte: o painel usa o AppBridge
    if (p->bridge) p->bridge->stop();
    p->sounds.stopAll();
    p->blinker.stopAll();
    p->audio.shutdown();
    const bool com = p->comInitialized;
    delete p;
    if (com) CoUninitialize();
}

} // namespace

} // namespace aa

extern "C" {

scs_result_t scs_telemetry_init(const scs_u32_t version,
                                                      const scs_telemetry_init_params_v100_t *params) {
    using namespace aa;
    // O jogo tenta de novo com uma versao mais antiga quando respondemos "unsupported".
    if (version != SCS_TELEMETRY_VERSION_1_00 && version != SCS_TELEMETRY_VERSION_1_01) return SCS_RESULT_unsupported;
    if (!params) return SCS_RESULT_invalid_parameter;
    if (g_plugin) return SCS_RESULT_generic_error;
    log::init(params->common.log);

    const std::wstring directory = pluginDirectory();
    const std::wstring iniPath = directory + L"trailer_sounds.ini";
    migrateLegacyIni(directory, iniPath);
    if (legacyPluginPresent(directory)) {
        log::error("Achei o airbrake_audio.dll (nome antigo) na pasta plugins. Apague airbrake_audio.dll, "
                   "airbrake_audio.ini e a pasta airbrake_audio: o Trailer Sounds substitui o plugin antigo "
                   "(seus ajustes ja foram copiados). Trailer Sounds desligado.");
        log::shutdown();
        return SCS_RESULT_generic_error;
    }

    auto *p = new Plugin;
    g_plugin = p;
    p->config = loadConfig(iniPath);
    p->sounds.applyConfig(p->config);
    p->blinker.reset(p->config);

    // Se o jogo ja iniciou o COM em outro modo, isto falha sem problema.
    p->comInitialized = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));

    if (!registerTelemetry(*params, *p)) {
        log::error("Falha ao registrar eventos/canais da telemetria.");
        destroyPlugin();
        return SCS_RESULT_generic_error;
    }

    p->bridge = std::make_unique<AppBridge>(p->config, iniPath, p->metrics);
    p->bridge->start(onHotkey);
    Overlay::instance().configure(p->config.inGamePanel, p->bridge.get());

    // Os WAV carregam em outra thread (nao seguram a abertura do jogo). Sem som (arquivo faltando, sem
    // dispositivo) o plugin continua: a tela mostra o motivo. Ate ficar pronto, os sons simplesmente nao tocam.
    AppBridge *bridge = p->bridge.get();
    p->audio.start(p->config, directory + L"trailer_sounds\\", directory + legacy::kSoundFolder,
                   [bridge](bool ok, const std::string &error, unsigned elapsedMs) {
                       bridge->setSoundStatus(ok, error);
                       if (ok) log::info("Sons carregados em %u ms.", elapsedMs);
                       else log::error("Sem som: %s", error.c_str());
                   });

    // So silencia quando o jogo avisar que pausou (comportamento validado no jogo desde a 0.1).
    p->paused = false;
    p->metrics.paused = false;
    log::info("v" TRAILER_SOUNDS_VERSION " pronto (ganho %.1f dB, freio=%ls, ar=%ls, atalho %s)", p->config.boostDb,
              p->config.brakeFile.c_str(), p->config.airFile.c_str(),
              p->config.appEnabled ? p->config.hotkey.c_str() : "desligado");
    return SCS_RESULT_ok;
}

void scs_telemetry_shutdown(void) {
    aa::destroyPlugin();
    aa::log::shutdown();
}

} // extern "C"
