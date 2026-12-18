#pragma once
#include "effects.hpp"

namespace virion {
enum class EventType { noteOn, noteOff, sustain, pitchBend, modWheel, aftertouch, allNotesOff, panic };
struct Event {
    std::size_t offset = 0;
    EventType type = EventType::noteOn;
    int note = 60;
    double value = 100.0; // Velocity 0..127, bend in semitones, controllers 0..1.
};

// Original portable synthesis engine; no firmware emulation or Virus preset decoder.
class Engine {
public:
    static constexpr std::size_t voiceCount = 16;
    explicit Engine(double sampleRate = 48000.0) { prepare(sampleRate); }
    // Allocates effect storage. The host must stop rendering before calling.
    void prepare(double sampleRate) {
        sampleRate_ = bounded(sampleRate, 8000.0, 192000.0, 48000.0);
        effects_.prepare(sampleRate_);
        for (auto& control : controls_) control.prepare(sampleRate_);
        tailDecay_ = std::exp(-1.0 / (0.003 * sampleRate_));
        patch_ = sanitized(patch_, sampleRate_);
        panic(); setTargets(true);
    }
    void setPatch(Patch patch) {
        const bool modesChanged = patch.filter1Mode != patch_.filter1Mode ||
            patch.filter2Mode != patch_.filter2Mode || patch.filterRouting != patch_.filterRouting;
        patch_ = sanitized(patch, sampleRate_);
        if (modesChanged) for (auto& voice : voices_) { voice.filter1 = {}; voice.filter2 = {}; voice.tick = 0; }
        setTargets(false);
    }
    const Patch& patch() const { return patch_; }
    double sampleRate() const { return sampleRate_; }
    void setTempo(double bpm) {
        tempo_ = bounded(bpm, 20.0, 300.0, 120.0); setTargets(false);
    }
    void modWheel(double value) { controls_[wheel].target(bounded(value, 0.0, 1.0, 0.0)); }
    void aftertouch(double value) { controls_[pressure].target(bounded(value, 0.0, 1.0, 0.0)); }
    void pitchBend(double semitones) { controls_[bend].target(bounded(semitones, -24.0, 24.0, 0.0)); }
    void noteOn(int note, int velocity) {
        if (note < 0 || note > 127 || velocity < 0 || velocity > 127) return;
        if (velocity == 0) { noteOff(note); return; }
        Voice* selected = nullptr;
        for (auto& voice : voices_) if (!voice.envelope.active()) { selected = &voice; break; }
        if (!selected) for (auto& voice : voices_) if (voice.envelope.releasing() &&
            (!selected || voice.envelope.level() < selected->envelope.level())) selected = &voice;
        if (!selected) selected = &*std::min_element(voices_.begin(), voices_.end(),
            [](const Voice& a, const Voice& b) { return a.serial < b.serial; });
        const double tail = selected->last;
        *selected = Voice{};
        selected->tail = tail; selected->fade = std::abs(tail) > 1e-12 ? 1.0 : 0.0;
        selected->note = note; selected->velocity = velocity / 127.0;
        selected->held = true; selected->serial = ++serial_;
        selected->frequency = 440.0 * std::exp2((note - 69.0) / 12.0);
        selected->noise = Noise(static_cast<std::uint32_t>(serial_));
        selected->envelope.start(); selected->filterEnvelope.start();
        for (auto& env : selected->modEnvelopes) env.start();
    }
    void noteOff(int note) {
        Voice* selected = nullptr;
        for (auto& voice : voices_) if (voice.held && voice.note == note &&
            (!selected || voice.serial < selected->serial)) selected = &voice;
        if (selected) { selected->held = false; if (!sustain_) release(*selected); }
    }
    void sustain(bool down) {
        sustain_ = down;
        if (!down) for (auto& voice : voices_) if (!voice.held) release(voice);
    }
    void allNotesOff() {
        sustain_ = false;
        for (auto& voice : voices_) { voice.held = false; release(voice); }
    }
    void panic() {
        voices_ = {}; lfos_ = {}; effects_.reset(); sustain_ = false; serial_ = 0;
        controls_[bend].reset(0.0); controls_[wheel].reset(0.0); controls_[pressure].reset(0.0);
    }
    std::size_t activeVoices() const {
        std::size_t count = 0;
        for (const auto& voice : voices_) if (voice.envelope.active()) ++count;
        return count;
    }
    // Overwrite separate L/R float buffers. No allocation, locks or file I/O.
    void render(float* left, float* right, std::size_t frames) {
        for (std::size_t i = 0; i < frames; ++i) {
            std::array<double, controlCount> c{};
            for (std::size_t j = 0; j < c.size(); ++j) c[j] = controls_[j].next();
            const std::array<double, 2> lfo{{lfos_[0].process(patch_.lfos[0].waveform, c[lfoRate1], sampleRate_),
                lfos_[1].process(patch_.lfos[1].waveform, c[lfoRate2], sampleRate_)}};
            Stereo sum{};
            for (auto& voice : voices_) {
                if (!voice.envelope.active() && voice.fade == 0.0) continue;
                double sample = 0.0;
                if (voice.envelope.active()) {
                    const double amp = voice.envelope.process(patch_.amplitude, sampleRate_);
                    const double filterEnv = voice.filterEnvelope.process(patch_.filterEnvelope, sampleRate_);
                    const std::array<double, 2> modEnv{{voice.modEnvelopes[0].process(patch_.modulationEnvelopes[0], sampleRate_),
                        voice.modEnvelopes[1].process(patch_.modulationEnvelopes[1], sampleRate_)}};
                    const Modulation mod = modulation(voice, lfo, modEnv, amp, filterEnv, c[wheel], c[pressure]);
                    if (voice.tick == 0) updateVoice(voice, c, mod, filterEnv);
                    voice.tick = (voice.tick + 1) % 16;
                    const double width = std::clamp(c[pulse] + mod.pulseWidth, 0.05, 0.95);
                    const double a = voice.osc1.process(patch_.oscillator1, voice.dt1, width);
                    const double b = voice.osc2.process(patch_.oscillator2, voice.dt2, std::clamp(c[pulse2] + mod.pulseWidth, 0.05, 0.95));
                    const double sub = voice.sub.process(Waveform::sine, voice.dt1 * 0.5, 0.5);
                    const double mix = std::clamp(c[oscMix] + mod.oscillatorMix, 0.0, 1.0);
                    const double input = (a + mix * (b - a) + c[subLevel] * sub + c[noiseLevel] * voice.noise.next()) /
                        (1.0 + c[subLevel] + c[noiseLevel]);
                    const double first = voice.filter1.process(input, patch_.filter1Mode);
                    if (patch_.filterRouting == FilterRouting::parallel) {
                        const double second = voice.filter2.process(input, patch_.filter2Mode);
                        sample = first + c[balance] * (second - first);
                    } else sample = voice.filter2.process(first, patch_.filter2Mode);
                    sample *= amp * voice.velocity * std::clamp(1.0 + mod.amplitude, 0.0, 2.0);
                }
                sample += voice.tail * voice.fade;
                voice.fade *= tailDecay_; if (voice.fade < 1e-9) voice.fade = 0.0;
                voice.last = sample;
                sum.left += sample * voice.panLeft; sum.right += sample * voice.panRight;
            }
            const Stereo output = effects_.process({sum.left * c[gain], sum.right * c[gain]});
            left[i] = static_cast<float>(std::clamp(output.left, -1.0, 1.0));
            right[i] = static_cast<float>(std::clamp(output.right, -1.0, 1.0));
        }
    }
    // Validate the entire sorted event list before changing state or output.
    // Events at offset == frames apply after audio. Equal offsets retain input order.
    bool renderEvents(float* left, float* right, std::size_t frames, const Event* events, std::size_t count) {
        if (count && !events) return false;
        for (std::size_t i = 0; i < count; ++i)
            if (events[i].offset > frames || (i && events[i].offset < events[i-1].offset)) return false;
        std::size_t position = 0;
        for (std::size_t i = 0; i < count; ++i) {
            const auto offset = events[i].offset;
            if (offset > position) render(left + position, right + position, offset - position);
            position = offset; apply(events[i]);
        }
        if (frames > position) render(left + position, right + position, frames - position);
        return true;
    }
private:
    enum Control : std::size_t { oscMix, detune, pulse, pulse2, pitch1, pitch2, subLevel, noiseLevel, cutoff1, cutoff2, q1, q2,
        gain, envAmount, keyTrack, velocityCutoff, balance, pan, lfoRate1, lfoRate2, bend, wheel, pressure, controlCount };
    struct Voice {
        Oscillator osc1, osc2, sub;
        Envelope envelope, filterEnvelope;
        std::array<Envelope, 2> modEnvelopes;
        Filter filter1, filter2;
        Noise noise;
        int note = 0;
        bool held = false;
        double frequency = 0.0, velocity = 0.0, dt1 = 0.0, dt2 = 0.0;
        double panLeft = 1.0, panRight = 1.0, tail = 0.0, fade = 0.0, last = 0.0;
        unsigned tick = 0;
        std::uint64_t serial = 0;
    };
    struct Modulation { double pitch = 0.0, cutoff1 = 0.0, cutoff2 = 0.0, pulseWidth = 0.0,
        oscillatorMix = 0.0, amplitude = 0.0, pan = 0.0; };
    void release(Voice& voice) {
        voice.envelope.stop(patch_.amplitude.release, sampleRate_);
        voice.filterEnvelope.stop(patch_.filterEnvelope.release, sampleRate_);
        for (std::size_t i = 0; i < 2; ++i) voice.modEnvelopes[i].stop(patch_.modulationEnvelopes[i].release, sampleRate_);
    }
    void setTargets(bool immediate) {
        const auto rate = [this](std::size_t index) {
            const auto& lfo = patch_.lfos[index];
            return lfo.tempoSync ? std::clamp(tempo_ / (60.0 * lfo.beatsPerCycle), 0.01, 40.0) : lfo.rateHz;
        };
        const std::array<double, bend> values{{patch_.oscillatorMix, patch_.detuneCents, patch_.pulseWidth,
            patch_.pulseWidth2, patch_.oscillator1Semitones, patch_.oscillator2Semitones,
            patch_.subLevel, patch_.noiseLevel, patch_.cutoffHz, patch_.cutoff2Hz, patch_.resonanceQ,
            patch_.resonance2Q, patch_.gain, patch_.filterEnvelopeOctaves, patch_.keyTracking,
            patch_.velocityToCutoff, patch_.filterBalance, patch_.pan, rate(0), rate(1)}};
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (immediate) controls_[i].reset(values[i]); else controls_[i].target(values[i]);
        }
        effects_.setSettings(patch_.effects, tempo_, immediate);
    }
    Modulation modulation(const Voice& voice, const std::array<double, 2>& lfo,
        const std::array<double, 2>& env, double amp, double filterEnv, double wheelValue, double pressureValue) const {
        Modulation result;
        for (const auto& slot : patch_.modulation) {
            if (slot.source == ModSource::none || slot.amount == 0.0) continue;
            double source = 0.0;
            switch (slot.source) {
            case ModSource::lfo1: source = lfo[0]; break;
            case ModSource::lfo2: source = lfo[1]; break;
            case ModSource::filterEnvelope: source = filterEnv; break;
            case ModSource::envelope1: source = env[0]; break;
            case ModSource::envelope2: source = env[1]; break;
            case ModSource::amplitudeEnvelope: source = amp; break;
            case ModSource::velocity: source = voice.velocity; break;
            case ModSource::key: source = std::clamp((voice.note - 60.0) / 60.0, -1.0, 1.0); break;
            case ModSource::modWheel: source = wheelValue; break;
            case ModSource::aftertouch: source = pressureValue; break;
            default: break;
            }
            const double value = source * slot.amount;
            switch (slot.destination) {
            case ModDestination::pitch: result.pitch += value; break;
            case ModDestination::cutoff1: result.cutoff1 += value; break;
            case ModDestination::cutoff2: result.cutoff2 += value; break;
            case ModDestination::pulseWidth: result.pulseWidth += value; break;
            case ModDestination::oscillatorMix: result.oscillatorMix += value; break;
            case ModDestination::amplitude: result.amplitude += value; break;
            case ModDestination::pan: result.pan += value; break;
            default: break;
            }
        }
        return result;
    }
    void updateVoice(Voice& voice, const std::array<double, controlCount>& c, const Modulation& mod, double filterEnv) {
        const double base = voice.frequency * std::exp2((c[bend] + std::clamp(mod.pitch, -48.0, 48.0)) / 12.0) / sampleRate_;
        voice.dt1 = base * std::exp2(c[pitch1] / 12.0);
        voice.dt2 = base * std::exp2(c[pitch2] / 12.0 + c[detune] / 1200.0);
        const double common = c[envAmount] * filterEnv + c[keyTrack] * (voice.note - 60.0) / 12.0 +
            c[velocityCutoff] * voice.velocity;
        const double hz1 = std::clamp(c[cutoff1] * std::exp2(std::clamp(common + mod.cutoff1, -16.0, 16.0)), 20.0, sampleRate_ * 0.45);
        const double hz2 = std::clamp(c[cutoff2] * std::exp2(std::clamp(common + mod.cutoff2, -16.0, 16.0)), 20.0, sampleRate_ * 0.45);
        voice.filter1.configure(hz1, c[q1], sampleRate_); voice.filter2.configure(hz2, c[q2], sampleRate_);
        const double position = std::clamp(c[pan] + mod.pan, -1.0, 1.0);
        voice.panLeft = std::sqrt(1.0 - position); voice.panRight = std::sqrt(1.0 + position);
    }
    void apply(const Event& event) {
        switch (event.type) {
        case EventType::noteOn: noteOn(event.note, static_cast<int>(bounded(event.value, 0.0, 127.0, 0.0))); break;
        case EventType::noteOff: noteOff(event.note); break;
        case EventType::sustain: sustain(std::isfinite(event.value) && event.value >= 0.5); break;
        case EventType::pitchBend: pitchBend(event.value); break;
        case EventType::modWheel: modWheel(event.value); break;
        case EventType::aftertouch: aftertouch(event.value); break;
        case EventType::allNotesOff: allNotesOff(); break;
        case EventType::panic: panic(); break;
        default: break;
        }
    }
    std::array<Voice, voiceCount> voices_{};
    std::array<Lfo, 2> lfos_{};
    std::array<Smoother, controlCount> controls_{};
    Effects effects_;
    Patch patch_;
    double sampleRate_ = 48000.0, tempo_ = 120.0, tailDecay_ = 0.99;
    bool sustain_ = false;
    std::uint64_t serial_ = 0;
};
} // namespace virion
