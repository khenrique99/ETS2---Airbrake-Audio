#include "blinker_alarm.h"

#include <algorithm>
#include <cmath>

namespace aa {

namespace {
constexpr int kSampleRate = 44100;
constexpr double kBeepSeconds = 0.35; // metade do ciclo do pisca: apita enquanto a luz esta acesa
constexpr double kBeepHz = 2800.0;    // tom agudo de buzzer
constexpr double kFadeSeconds = 0.004;
constexpr double kPeak = 0.4;         // pico das amostras; o volume da voz (0..1) fica por cima
constexpr double kPi = 3.14159265358979323846;
} // namespace

BlinkerAction decideBlinkerAction(bool wasLampOn, bool lampOn, bool enabled, bool trailerCoupled) {
    const bool active = enabled && trailerCoupled;
    if (!active) return wasLampOn ? BlinkerAction::Stop : BlinkerAction::None;
    if (lampOn && !wasLampOn) return BlinkerAction::Play;
    if (!lampOn && wasLampOn) return BlinkerAction::Stop;
    return BlinkerAction::None;
}

Wav makeBlinkerBeep() {
    const int n = static_cast<int>(kBeepSeconds * kSampleRate);
    const int fade = static_cast<int>(kFadeSeconds * kSampleRate);

    Wav w;
    w.format.wFormatTag = WAVE_FORMAT_PCM;
    w.format.nChannels = 1;
    w.format.nSamplesPerSec = kSampleRate;
    w.format.wBitsPerSample = 16;
    w.format.nBlockAlign = 2;
    w.format.nAvgBytesPerSec = kSampleRate * 2;
    w.frames = static_cast<uint32_t>(n);
    w.samples.reserve(static_cast<size_t>(n));

    for (int i = 0; i < n; ++i) {
        const double t = static_cast<double>(i) / kSampleRate;
        // Onda quase quadrada (fundamental + harmonicos impares): soa como buzzer.
        const double x = 0.6 * std::sin(2 * kPi * kBeepHz * t) + 0.25 * std::sin(6 * kPi * kBeepHz * t) +
                         0.15 * std::sin(10 * kPi * kBeepHz * t);
        double env = 1.0;
        if (i < fade) env = static_cast<double>(i) / fade;
        else if (i > n - fade) env = static_cast<double>(n - i) / fade;
        const double s = std::clamp(kPeak * env * x, -1.0, 1.0);
        w.samples.push_back(static_cast<int16_t>(s * 32000.0));
    }
    return w;
}

void BlinkerAlarm::update(bool leftLamp, bool rightLamp, bool trailerCoupled, double now) {
    const bool lampOn = leftLamp || rightLamp;
    const bool active = enabled() && trailerCoupled;

    switch (decideBlinkerAction(wasLampOn_, lampOn, enabled(), trailerCoupled)) {
    case BlinkerAction::Play:
        out_.blinkerPlay(config_.blinkerVolume);
        playing_ = true;
        previewPending_ = false; // o proprio apito da seta ja serve de previa
        break;
    case BlinkerAction::Stop:
        out_.blinkerStop();
        playing_ = false;
        break;
    case BlinkerAction::None: break;
    }
    wasLampOn_ = lampOn && active;

    // Previa ao ajustar o volume pela tela, so se nao houver apito da seta tocando.
    if (previewPending_ && !wasLampOn_ && enabled() && now - lastPreviewAt_ >= kPreviewGapS) {
        out_.blinkerPlay(config_.blinkerVolume);
        lastPreviewAt_ = now;
        previewPending_ = false;
    }
}

void BlinkerAlarm::stopAll() {
    if (playing_ || wasLampOn_) out_.blinkerStop();
    playing_ = false;
    wasLampOn_ = false;
    previewPending_ = false;
}

void BlinkerAlarm::reset(const Config &config) {
    stopAll();
    config_ = config;
}

void BlinkerAlarm::applyConfig(const Config &config) {
    const bool volumeChanged = std::fabs(config.blinkerVolume - config_.blinkerVolume) > 1e-6f;
    config_ = config;
    if (volumeChanged) {
        previewPending_ = true;
        if (!enabled()) { // foi a zero: cala o que estiver tocando
            out_.blinkerStop();
            playing_ = false;
            wasLampOn_ = false;
            previewPending_ = false;
        }
    }
}

} // namespace aa
