#pragma once
#include "dsp.hpp"

namespace virion {
enum class FilterRouting { serial, parallel };
enum class ModSource { none, lfo1, lfo2, filterEnvelope, envelope1, envelope2,
                       velocity, key, modWheel, aftertouch, amplitudeEnvelope };
enum class ModDestination { pitch, cutoff1, cutoff2, pulseWidth, oscillatorMix, amplitude, pan };
struct ModSlot {
    ModSource source = ModSource::none;
    ModDestination destination = ModDestination::cutoff1;
    double amount = 0.0;
};
struct EffectsSettings {
    double drive = 1.0, distortionMix = 0.0;
    double chorusRateHz = 0.3, chorusDepthMs = 3.0, chorusMix = 0.0;
    double delaySeconds = 0.375, delayFeedback = 0.35, delayMix = 0.0;
    bool delaySync = false;
    double delayBeats = 0.75;
    double reverbSize = 0.7, reverbDamping = 0.4, reverbMix = 0.0;
};
struct Patch {
    Waveform oscillator1 = Waveform::saw, oscillator2 = Waveform::saw;
    double oscillatorMix = 0.5, detuneCents = 7.0, pulseWidth = 0.5;
    double oscillator1Semitones = 0.0, oscillator2Semitones = 0.0, pulseWidth2 = 0.5;
    double subLevel = 0.0, noiseLevel = 0.0;
    double cutoffHz = 5000.0, resonanceQ = 0.707, gain = 0.18;
    FilterMode filter1Mode = FilterMode::lowpass12;
    FilterMode filter2Mode = FilterMode::bypass;
    double cutoff2Hz = 1200.0, resonance2Q = 0.707;
    FilterRouting filterRouting = FilterRouting::serial;
    double filterBalance = 0.5;
    // Cutoff modulation units are octaves; key tracking 1 follows semitones 1:1.
    double filterEnvelopeOctaves = 0.0, keyTracking = 0.0, velocityToCutoff = 0.0;
    double pan = 0.0;
    EnvelopeSettings amplitude;
    EnvelopeSettings filterEnvelope{0.005, 0.25, 0.0, 0.2};
    std::array<EnvelopeSettings, 2> modulationEnvelopes{};
    std::array<LfoSettings, 2> lfos{};
    std::array<ModSlot, 8> modulation{};
    EffectsSettings effects;
};

inline void sanitize(EnvelopeSettings& env) {
    env.attack = bounded(env.attack, 0.0, 30.0, 0.01);
    env.decay = bounded(env.decay, 0.0, 30.0, 0.15);
    env.sustain = bounded(env.sustain, 0.0, 1.0, 0.65);
    env.release = bounded(env.release, 0.0, 30.0, 0.25);
}
inline EffectsSettings sanitized(EffectsSettings fx) {
    fx.drive = bounded(fx.drive, 1.0, 20.0, 1.0);
    fx.distortionMix = bounded(fx.distortionMix, 0.0, 1.0, 0.0);
    fx.chorusRateHz = bounded(fx.chorusRateHz, 0.01, 10.0, 0.3);
    fx.chorusDepthMs = bounded(fx.chorusDepthMs, 0.0, 8.0, 3.0);
    fx.chorusMix = bounded(fx.chorusMix, 0.0, 1.0, 0.0);
    fx.delaySeconds = bounded(fx.delaySeconds, 0.001, 2.0, 0.375);
    fx.delayFeedback = bounded(fx.delayFeedback, 0.0, 0.95, 0.35);
    fx.delayMix = bounded(fx.delayMix, 0.0, 1.0, 0.0);
    fx.delayBeats = bounded(fx.delayBeats, 0.03125, 16.0, 0.75);
    fx.reverbSize = bounded(fx.reverbSize, 0.0, 1.0, 0.7);
    fx.reverbDamping = bounded(fx.reverbDamping, 0.0, 0.95, 0.4);
    fx.reverbMix = bounded(fx.reverbMix, 0.0, 1.0, 0.0);
    return fx;
}
inline Patch sanitized(Patch patch, double sampleRate) {
    patch.oscillatorMix = bounded(patch.oscillatorMix, 0.0, 1.0, 0.5);
    patch.detuneCents = bounded(patch.detuneCents, -100.0, 100.0, 0.0);
    patch.pulseWidth = bounded(patch.pulseWidth, 0.05, 0.95, 0.5);
    patch.pulseWidth2 = bounded(patch.pulseWidth2, 0.05, 0.95, 0.5);
    patch.oscillator1Semitones = bounded(patch.oscillator1Semitones, -96.0, 96.0, 0.0);
    patch.oscillator2Semitones = bounded(patch.oscillator2Semitones, -96.0, 96.0, 0.0);
    patch.subLevel = bounded(patch.subLevel, 0.0, 1.0, 0.0);
    patch.noiseLevel = bounded(patch.noiseLevel, 0.0, 1.0, 0.0);
    patch.cutoffHz = bounded(patch.cutoffHz, 20.0, sampleRate * 0.45, 1000.0);
    patch.cutoff2Hz = bounded(patch.cutoff2Hz, 20.0, sampleRate * 0.45, 1200.0);
    patch.resonanceQ = bounded(patch.resonanceQ, 0.5, 10.0, 0.707);
    patch.resonance2Q = bounded(patch.resonance2Q, 0.5, 10.0, 0.707);
    patch.gain = bounded(patch.gain, 0.0, 1.0, 0.18);
    patch.filterEnvelopeOctaves = bounded(patch.filterEnvelopeOctaves, -8.0, 8.0, 0.0);
    patch.keyTracking = bounded(patch.keyTracking, -2.0, 2.0, 0.0);
    patch.velocityToCutoff = bounded(patch.velocityToCutoff, -8.0, 8.0, 0.0);
    patch.filterBalance = bounded(patch.filterBalance, 0.0, 1.0, 0.5);
    patch.pan = bounded(patch.pan, -1.0, 1.0, 0.0);
    sanitize(patch.amplitude); sanitize(patch.filterEnvelope);
    for (auto& env : patch.modulationEnvelopes) sanitize(env);
    for (auto& lfo : patch.lfos) {
        lfo.rateHz = bounded(lfo.rateHz, 0.01, 40.0, 1.0);
        lfo.beatsPerCycle = bounded(lfo.beatsPerCycle, 0.0625, 64.0, 1.0);
    }
    for (auto& slot : patch.modulation) slot.amount = bounded(slot.amount, -48.0, 48.0, 0.0);
    patch.effects = sanitized(patch.effects);
    return patch;
}
} // namespace virion
