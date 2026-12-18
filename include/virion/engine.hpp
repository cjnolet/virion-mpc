#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

// Original portable prototype. No firmware, waveform dumps or Virus DSP emulation.
namespace virion {
constexpr double pi = 3.14159265358979323846;
inline double bounded(double value, double low, double high, double fallback) {
    return std::isfinite(value) ? std::clamp(value, low, high) : fallback;
}

enum class Waveform { sine, saw, pulse };
struct EnvelopeSettings {
    double attack = 0.01, decay = 0.15, sustain = 0.65, release = 0.25;
};
struct Patch {
    Waveform oscillator1 = Waveform::saw, oscillator2 = Waveform::saw;
    double oscillatorMix = 0.5, detuneCents = 7.0, pulseWidth = 0.5;
    double cutoffHz = 5000.0, resonanceQ = 0.707, gain = 0.18;
    EnvelopeSettings amplitude;
};

class Envelope {
public:
    enum class Stage { idle, attack, decay, sustain, release };
    void start() { level_ = 0.0; stage_ = Stage::attack; }
    void stop(double seconds, double sampleRate) {
        if (stage_ == Stage::idle || stage_ == Stage::release) return;
        releaseStep_ = level_ / std::max(1.0, seconds * sampleRate);
        stage_ = Stage::release;
    }
    double process(const EnvelopeSettings& settings, double sampleRate) {
        switch (stage_) {
        case Stage::idle: return 0.0;
        case Stage::attack:
            level_ = std::min(1.0, level_ + 1.0 / std::max(1.0, settings.attack * sampleRate));
            if (level_ >= 1.0) stage_ = Stage::decay;
            break;
        case Stage::decay:
            level_ = std::max(settings.sustain, level_ -
                (1.0 - settings.sustain) / std::max(1.0, settings.decay * sampleRate));
            if (level_ <= settings.sustain) stage_ = Stage::sustain;
            break;
        case Stage::sustain: level_ = settings.sustain; break;
        case Stage::release:
            level_ = std::max(0.0, level_ - releaseStep_);
            if (level_ < 1e-12) { level_ = 0.0; stage_ = Stage::idle; }
            break;
        }
        return level_;
    }
    bool active() const { return stage_ != Stage::idle; }
    bool releasing() const { return stage_ == Stage::release; }
    double level() const { return level_; }
private:
    Stage stage_ = Stage::idle;
    double level_ = 0.0, releaseStep_ = 0.0;
};

class Oscillator {
public:
    double process(Waveform waveform, double increment, double pulseWidth) {
        // Two-sample polynomial discontinuity correction, not a perfect bandlimit.
        const double dt = std::clamp(increment, 1e-9, 0.45);
        double value = 0.0;
        if (waveform == Waveform::saw) {
            value = 2.0 * phase_ - 1.0 - blep(phase_, dt);
        } else if (waveform == Waveform::pulse) {
            const double width = std::clamp(pulseWidth, dt, 1.0 - dt);
            double shifted = phase_ - width;
            if (shifted < 0.0) shifted += 1.0;
            value = (phase_ < width ? 1.0 : -1.0) + blep(phase_, dt) - blep(shifted, dt);
            // Remove the pulse's analytic DC offset for asymmetric widths.
            value -= 2.0 * width - 1.0;
        } else value = std::sin(2.0 * pi * phase_);
        phase_ += dt;
        if (phase_ >= 1.0) phase_ -= 1.0;
        return value;
    }
private:
    static double blep(double phase, double dt) {
        if (phase < dt) { const double t = phase / dt; return 2.0*t - t*t - 1.0; }
        if (phase > 1.0 - dt) { const double t = (phase - 1.0) / dt; return t*t + 2.0*t + 1.0; }
        return 0.0;
    }
    double phase_ = 0.0;
};

class Lowpass {
public:
    void configure(double cutoff, double q, double sampleRate) {
        const double g = std::tan(pi * cutoff / sampleRate);
        const double k = 1.0 / q;
        a1_ = 1.0 / (1.0 + g * (g + k));
        a2_ = g * a1_; a3_ = g * a2_;
    }
    double process(double input) {
        // Topology-preserving state-variable lowpass, two integrator states.
        const double v3 = input - state2_;
        const double v1 = a1_ * state1_ + a2_ * v3;
        const double v2 = state2_ + a2_ * state1_ + a3_ * v3;
        state1_ = 2.0 * v1 - state1_;
        state2_ = 2.0 * v2 - state2_;
        if (std::abs(state1_) < 1e-20) state1_ = 0.0;
        if (std::abs(state2_) < 1e-20) state2_ = 0.0;
        return v2;
    }
private:
    double a1_ = 1.0, a2_ = 0.0, a3_ = 0.0;
    double state1_ = 0.0, state2_ = 0.0;
};

class Engine {
public:
    static constexpr std::size_t voiceCount = 16;
    explicit Engine(double sampleRate = 48000.0) { prepare(sampleRate); }
    // Call on the audio thread while stopped. Changing rate resets all voices.
    void prepare(double sampleRate) {
        sampleRate_ = bounded(sampleRate, 8000.0, 192000.0, 48000.0);
        panic(); setPatch(patch_);
    }
    void setPatch(Patch patch) {
        patch.oscillatorMix = bounded(patch.oscillatorMix, 0.0, 1.0, 0.5);
        patch.detuneCents = bounded(patch.detuneCents, -100.0, 100.0, 0.0);
        patch.pulseWidth = bounded(patch.pulseWidth, 0.05, 0.95, 0.5);
        patch.cutoffHz = bounded(patch.cutoffHz, 20.0, sampleRate_ * 0.45, 1000.0);
        patch.resonanceQ = bounded(patch.resonanceQ, 0.5, 10.0, 0.707);
        patch.gain = bounded(patch.gain, 0.0, 1.0, 0.18);
        auto& env = patch.amplitude;
        env.attack = bounded(env.attack, 0.0, 30.0, 0.01);
        env.decay = bounded(env.decay, 0.0, 30.0, 0.15);
        env.sustain = bounded(env.sustain, 0.0, 1.0, 0.65);
        env.release = bounded(env.release, 0.0, 30.0, 0.25);
        patch_ = patch;
        for (auto& voice : voices_) configure(voice);
    }
    const Patch& patch() const { return patch_; }
    double sampleRate() const { return sampleRate_; }
    void noteOn(int note, int velocity) {
        if (note < 0 || note > 127 || velocity < 0 || velocity > 127) return;
        if (velocity == 0) { noteOff(note); return; }
        Voice* selected = nullptr;
        for (auto& voice : voices_) if (!voice.envelope.active()) { selected = &voice; break; }
        if (!selected) {
            // Prefer a quiet release; otherwise steal the oldest held voice.
            for (auto& voice : voices_) if (voice.envelope.releasing() &&
                (!selected || voice.envelope.level() < selected->envelope.level())) selected = &voice;
        }
        if (!selected) selected = &*std::min_element(voices_.begin(), voices_.end(),
            [](const Voice& a, const Voice& b) { return a.serial < b.serial; });
        *selected = Voice{};
        selected->note = note; selected->velocity = velocity / 127.0;
        selected->held = true; selected->serial = ++serial_;
        configure(*selected); selected->envelope.start();
    }
    void noteOff(int note) {
        // Pair repeated note-ons FIFO; one note-off releases one matching key.
        Voice* selected = nullptr;
        for (auto& voice : voices_) if (voice.held && voice.note == note &&
            (!selected || voice.serial < selected->serial)) selected = &voice;
        if (selected) {
            selected->held = false;
            if (!sustain_) selected->envelope.stop(patch_.amplitude.release, sampleRate_);
        }
    }
    void sustain(bool down) {
        sustain_ = down;
        if (!down) for (auto& voice : voices_) if (!voice.held)
            voice.envelope.stop(patch_.amplitude.release, sampleRate_);
    }
    void pitchBend(double semitones) {
        bend_ = bounded(semitones, -24.0, 24.0, 0.0);
        for (auto& voice : voices_) tune(voice);
    }
    void allNotesOff() {
        sustain_ = false;
        for (auto& voice : voices_) { voice.held = false; voice.envelope.stop(patch_.amplitude.release, sampleRate_); }
    }
    void panic() { voices_ = {}; sustain_ = false; bend_ = 0.0; serial_ = 0; }
    std::size_t activeVoices() const {
        std::size_t count = 0;
        for (const auto& voice : voices_) if (voice.envelope.active()) ++count;
        return count;
    }
    // Overwrites separate mono-compatible L/R buffers. Split at event offsets.
    // No allocation, locking, file I/O or coefficient trigonometry in this loop.
    void render(float* left, float* right, std::size_t frames) {
        for (std::size_t i = 0; i < frames; ++i) {
            double sum = 0.0;
            for (auto& voice : voices_) {
                if (!voice.envelope.active()) continue;
                const double env = voice.envelope.process(patch_.amplitude, sampleRate_);
                const double a = voice.osc1.process(patch_.oscillator1, voice.dt1, patch_.pulseWidth);
                const double b = voice.osc2.process(patch_.oscillator2, voice.dt2, patch_.pulseWidth);
                sum += voice.filter.process(a + patch_.oscillatorMix * (b - a)) * env * voice.velocity;
            }
            const auto sample = static_cast<float>(std::clamp(sum * patch_.gain, -1.0, 1.0));
            left[i] = sample; right[i] = sample;
        }
    }
private:
    struct Voice {
        Oscillator osc1, osc2;
        Envelope envelope;
        Lowpass filter;
        int note = 0;
        bool held = false;
        double velocity = 0.0, dt1 = 0.0, dt2 = 0.0;
        std::uint64_t serial = 0;
    };
    void tune(Voice& voice) {
        const double frequency = 440.0 * std::exp2((voice.note - 69.0 + bend_) / 12.0);
        voice.dt1 = frequency / sampleRate_;
        voice.dt2 = voice.dt1 * std::exp2(patch_.detuneCents / 1200.0);
    }
    void configure(Voice& voice) {
        tune(voice); voice.filter.configure(patch_.cutoffHz, patch_.resonanceQ, sampleRate_);
    }
    std::array<Voice, voiceCount> voices_{};
    Patch patch_;
    double sampleRate_ = 48000.0, bend_ = 0.0;
    bool sustain_ = false;
    std::uint64_t serial_ = 0;
};
} // namespace virion
