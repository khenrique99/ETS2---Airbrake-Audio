#pragma once
// Alarme sonoro da seta, como o apito externo de algumas carretas: um apito a cada vez que a
// LAMPADA do pisca acende, enquanto houver reboque engatado. Sem Windows nem SDK: recebe o estado
// dos canais de fora e fala com ISoundOutput, entao roda nos testes.
#include "config.h"
#include "sound_output.h"
#include "wav.h"

namespace aa {

enum class BlinkerAction { None, Play, Stop };

// `lampOn` e o estado da lampada (pisca), nao o da alavanca: cada acendida toca um apito.
BlinkerAction decideBlinkerAction(bool wasLampOn, bool lampOn, bool enabled, bool trailerCoupled);

// Apito embutido (mono, 16 bits): tom agudo de buzzer, uma acendida do pisca de duracao.
// O volume nao esta nas amostras: vem do volume da voz.
Wav makeBlinkerBeep();

class BlinkerAlarm {
public:
    // Tempo minimo entre duas previas ao mexer no volume: uma por apito, sem engasgar.
    static constexpr double kPreviewGapS = 0.4;

    BlinkerAlarm(ISoundOutput &out, const Config &config) : out_(out), config_(config) {}

    // Uma vez por frame (nunca com o jogo pausado). now em segundos (monotonico).
    void update(bool leftLamp, bool rightLamp, bool trailerCoupled, double now);

    // Jogo pausou: silencia e esquece a lampada.
    void stopAll();

    // Ajustes carregados do .ini na partida: nao toca a previa.
    void reset(const Config &config);
    // Ajustes mudados pela tela: se o volume mudou, toca uma previa no proximo frame.
    void applyConfig(const Config &config);

    bool enabled() const { return config_.blinkerVolume > 0.0f; }

private:
    ISoundOutput &out_;
    Config config_;
    bool wasLampOn_ = false;
    bool playing_ = false;
    bool previewPending_ = false;
    double lastPreviewAt_ = -1e9;
};

} // namespace aa
