#pragma once
// Toca os WAV pelo XAudio2 (vem no Windows 10+). O ganho e aplicado nas amostras ao carregar,
// atras de um limitador suave; em tempo real so muda o volume da voz (sempre <= 1).
//
// Tudo que e pesado roda numa thread propria: carregar os WAV e abrir o dispositivo na partida e recalcular
// o ganho quando o usuario muda o ajuste. A thread do jogo so chama os metodos de ISoundOutput, que nunca esperam
// por ela (antes de o som ficar pronto eles nao fazem nada).
#include "config.h"
#include "sound_output.h"
#include "wav.h"

#include <atomic>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

struct IXAudio2;
struct IXAudio2MasteringVoice;
struct IXAudio2SourceVoice;

namespace aa {

class AudioEngine final : public ISoundOutput {
public:
    // Chamado na thread de carga quando terminou: ok, motivo da falha e quanto demorou.
    using LoadedCallback = std::function<void(bool ok, const std::string &error, unsigned elapsedMs)>;

    AudioEngine() = default;
    AudioEngine(const AudioEngine &) = delete;
    AudioEngine &operator=(const AudioEngine &) = delete;
    ~AudioEngine() override { shutdown(); }

    // Comeca a carregar os sons de soundDir (e, se um arquivo faltar la, de legacyDir: a pasta do nome antigo) e a
    // abrir o dispositivo de audio. Retorna na hora; o resultado vem em onLoaded.
    void start(const Config &config, const std::wstring &soundDir, const std::wstring &legacyDir,
               LoadedCallback onLoaded);
    // Espera a thread terminar e libera o dispositivo.
    void shutdown();

    void brakeStart(BrakeLevel level) override;
    void brakeSetVolume(BrakeLevel level, float volume) override;
    void brakeStop(BrakeLevel level) override;
    void airPlay(float volume) override;
    void airSetVolume(float volume) override;
    void airStop() override;
    float airSeconds() const override { return ready() ? air_.seconds() : 0.0f; }
    void blinkerPlay(float volume) override;
    void blinkerStop() override;
    void requestBoost(float gainDb) override;
    bool boostReady() const override { return boostReady_.load(std::memory_order_acquire); }
    void commitBoost() override;

private:
    static constexpr int kSounds = kBrakeLevels + 1; // os loops do freio e a saida de ar

    // Um loop de freio por nivel (indice = BrakeLevel), cada um com voz propria.
    struct BrakeLoop {
        IXAudio2SourceVoice *voice = nullptr;
        Wav wav;
        uint32_t loopStartFrame = 0;
    };

    bool ready() const { return ready_.load(std::memory_order_acquire); }
    BrakeLoop &loop(BrakeLevel level) { return brake_[static_cast<int>(level)]; }

    // Thread de carga
    void run(const Config &config, const std::wstring &soundDir, const std::wstring &legacyDir,
             const LoadedCallback &onLoaded);
    bool load(const Config &config, const std::wstring &soundDir, const std::wstring &legacyDir, std::string &error);
    bool loadBrakeLoop(BrakeLevel level, const std::wstring &path, float loopStartS, float boostDb, std::string &error);
    void loadBlinker(const Config &config, const std::wstring &path);
    bool openDevice(std::string &error);
    void releaseDevice();
    void serveBoostRequests();
    void recomputeBoost(float gainDb);

    // Os sons com ganho ficam so na memoria (nada de copia "crua"): ao mudar o ganho o WAV e lido de novo do disco.
    std::wstring path_[kSounds];
    std::vector<int16_t> next_[kSounds]; // recalculados, esperando o commitBoost (protegidos por mutex_)

    IXAudio2 *xaudio_ = nullptr;
    IXAudio2MasteringVoice *master_ = nullptr;
    IXAudio2SourceVoice *airVoice_ = nullptr;
    IXAudio2SourceVoice *blinkerVoice_ = nullptr;
    BrakeLoop brake_[kBrakeLevels];
    Wav air_;
    Wav blinker_; // sem ganho: o volume e o da voz

    std::atomic<bool> ready_{false}; // sons e voz prontos: a thread do jogo so usa o resto depois disto
    std::atomic<bool> boostReady_{false};

    std::mutex mutex_; // protege next_, o pedido de ganho e stopping_
    std::condition_variable wake_;
    bool hasRequest_ = false;
    float requestedDb_ = 0.0f;
    bool stopping_ = false;
    std::thread worker_;
};

} // namespace aa
