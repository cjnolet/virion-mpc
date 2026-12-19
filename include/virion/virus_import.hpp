#pragma once
#include "patch.hpp"
#include "virus_sysex.hpp"

namespace virion {
struct VirusImport {
    VirusSingle source; // Retain every original parameter for lossless SysEx export.
    Patch patch;
    double tempo = 120.0;
    std::vector<std::string> warnings;
    std::vector<std::size_t> unmappedParameters;
};

// Musical approximations, not recovered Virus DSP transfer functions.
inline VirusImport importVirusSingle(const VirusSingle& source) {
    VirusImport result; result.source = source;
    auto& patch = result.patch;
    std::array<bool, 512> mapped{};
    const auto get = [&](std::size_t offset) -> unsigned {
        if (offset >= source.parameterCount || offset >= source.parameters.size()) return 0;
        mapped[offset] = true; return source.parameters[offset];
    };
    const auto warn = [&](const std::string& message) { result.warnings.push_back(message); };
    warn("Approximate playback: native Virion algorithms and scales do not reproduce the Virus TI DSP.");
    warn("Only the documented subset is mapped; unhandled parameters remain in the retained SysEx source.");
    const auto normal = [](unsigned value) { return value / 127.0; };
    const auto bipolar = [](unsigned value) { return (static_cast<double>(value) - 64.0) / 64.0; };
    const auto seconds = [&](unsigned value) { return (std::exp2(14.0 * normal(value)) - 1.0) * 0.001; };
    const auto cutoff = [&](unsigned value) { return 20.0 * std::exp2(10.0 * normal(value)); };
    const auto envelope = [&](std::size_t offset) {
        return EnvelopeSettings{seconds(get(offset)), seconds(get(offset+1)), normal(get(offset+2)), seconds(get(offset+4))};
    };
    const auto oscillator = [&](std::size_t shapeOffset, std::size_t waveOffset, std::size_t modeOffset) {
        if (source.parameterCount == 512 && get(modeOffset) != 0) {
            warn("Unsupported oscillator mode (HyperSaw/wavetable/grain/formant); using saw fallback."); return Waveform::saw;
        }
        const auto shape = get(shapeOffset);
        if (shape == 0 && get(waveOffset) != 0) warn("Spectral oscillator wave is unavailable; using a basic waveform fallback.");
        if (shape != 0 && shape != 64 && shape != 127) warn("Classic oscillator shape morph is approximated by the nearest basic waveform.");
        return shape < 32 ? Waveform::sine : shape < 96 ? Waveform::saw : Waveform::pulse;
    };
    patch.oscillator1 = oscillator(17, 19, 286); patch.oscillator2 = oscillator(22, 24, 291);
    patch.oscillatorMix = normal(get(33)); patch.pulseWidth = 0.5 + 0.45 * normal(get(18));
    patch.pulseWidth2 = 0.5 + 0.45 * normal(get(23));
    const double transpose = static_cast<double>(get(93)) - 64.0;
    patch.oscillator1Semitones = static_cast<double>(get(20)) - 64.0 + transpose;
    patch.oscillator2Semitones = static_cast<double>(get(25)) - 64.0 + transpose;
    patch.detuneCents = 100.0 * normal(get(26));
    patch.subLevel = normal(get(34)); patch.noiseLevel = normal(get(37));
    if (patch.subLevel > 0.0) warn("Virus square/triangle sub oscillator is approximated by Virion's sine sub oscillator.");
    patch.pan = bipolar(get(10)); patch.gain = 0.25 * normal(get(91));
    patch.amplitude = envelope(59); patch.filterEnvelope = envelope(54);
    if (source.parameters[57] != 64 || source.parameters[62] != 64)
        warn("Envelope sustain-time/slope is not reproduced.");
    patch.cutoffHz = cutoff(get(40));
    const unsigned cutoff2Value = get(41);
    patch.cutoff2Hz = get(160) ? patch.cutoffHz * std::exp2((static_cast<double>(cutoff2Value) - 64.0) / 12.0) : cutoff(cutoff2Value);
    patch.resonanceQ = 0.5 + 9.5 * std::pow(normal(get(42)), 2);
    patch.resonance2Q = 0.5 + 9.5 * std::pow(normal(get(43)), 2);
    const unsigned routing = get(53);
    patch.filterRouting = routing >= 2 ? FilterRouting::parallel : FilterRouting::serial;
    patch.filterBalance = normal(get(48));
    if (routing == 3) warn("Split routing is approximated by parallel filters without oscillator/channel separation.");
    if (routing > 3) warn("Unknown filter routing; using parallel fallback.");
    const auto filter = [&](unsigned mode, bool first) {
        if (mode >= 4) {
            warn("Analog/unknown filter mode is approximated by a native lowpass.");
            return mode >= 6 ? FilterMode::lowpass24 : FilterMode::lowpass12;
        }
        switch (mode) {
        case 1: return first && routing == 1 ? FilterMode::highpass24 : FilterMode::highpass12;
        case 2: return FilterMode::bandpass;
        case 3: return FilterMode::notch;
        default: return first && routing == 1 ? FilterMode::lowpass24 : FilterMode::lowpass12;
        }
    };
    patch.filter1Mode = filter(get(51), true); patch.filter2Mode = filter(get(52), false);
    if (routing < 2) warn("Serial filter balance/crossfeed behavior is not reproduced.");

    std::size_t slots = 0;
    const auto route = [&](ModSource from, ModDestination to, double amount) {
        if (amount == 0.0 || from == ModSource::none) return;
        if (slots == patch.modulation.size()) { warn("Native modulation-slot capacity exceeded; route retained only in source."); return; }
        patch.modulation[slots++] = {from, to, amount};
    };
    route(ModSource::filterEnvelope, ModDestination::cutoff1, 8.0 * normal(get(44)) * (get(158) ? 1 : -1));
    route(ModSource::filterEnvelope, ModDestination::cutoff2, 8.0 * normal(get(45)) * (get(159) ? 1 : -1));
    route(ModSource::key, ModDestination::cutoff1, 10.0 * bipolar(get(46)));
    route(ModSource::key, ModDestination::cutoff2, 10.0 * bipolar(get(47)));

    constexpr std::array<double, 22> beats{{0, 0.0625, 0.125, 0.25, 0.5, 1, 2, 0.1875,
        0.375, 0.75, 1.5, 1.0/6, 1.0/3, 2.0/3, 4.0/3, 8.0/3, 3, 4, 8, 16, 32, 64}};
    result.tempo = 63.0 + get(144);
    for (std::size_t i = 0; i < 2; ++i) {
        const std::size_t offset = i == 0 ? 67 : 79;
        auto& lfo = patch.lfos[i]; lfo.rateHz = 0.01 * std::pow(4000.0, normal(get(offset)));
        const auto shape = get(offset + 1);
        if (shape <= 4) lfo.waveform = static_cast<LfoWave>(shape);
        else warn("Unsupported LFO wave; using sine fallback.");
        const auto clock = get(146 + i);
        if (clock && clock < beats.size()) { lfo.tempoSync = true; lfo.beatsPerCycle = beats[clock]; }
        else if (clock) warn("Unknown LFO clock divider; using free rate.");
        if (source.parameters[offset + 2] || source.parameters[offset + 6]) warn("LFO envelope/key-trigger mode is not reproduced.");
    }
    route(ModSource::lfo1, ModDestination::pulseWidth, 0.45 * bipolar(get(76)));
    route(ModSource::lfo2, ModDestination::cutoff1, 8.0 * bipolar(get(88)));
    route(ModSource::lfo2, ModDestination::cutoff2, 8.0 * bipolar(get(89)));
    route(ModSource::lfo2, ModDestination::pan, bipolar(get(90)));
    if (source.parameters[74] == source.parameters[75]) route(ModSource::lfo1, ModDestination::pitch, 12.0 * bipolar(get(74)));
    else warn("Different per-oscillator LFO pitch depths cannot be represented by the common pitch destination.");

    const auto matrix = [&](std::size_t sourceOffset, std::size_t destinationOffset, std::size_t amountOffset) {
        const auto from = source.parameters[sourceOffset], to = source.parameters[destinationOffset];
        const double amount = bipolar(source.parameters[amountOffset]);
        if (!from || !to || amount == 0.0) return;
        ModSource nativeSource = ModSource::none;
        switch (from) {
        case 2: nativeSource = ModSource::aftertouch; break;
        case 3: nativeSource = ModSource::modWheel; break;
        case 19: nativeSource = ModSource::amplitudeEnvelope; break;
        case 20: nativeSource = ModSource::filterEnvelope; break;
        case 21: nativeSource = ModSource::lfo1; break;
        case 22: nativeSource = ModSource::lfo2; break;
        case 24: nativeSource = ModSource::velocity; break;
        case 26: nativeSource = ModSource::key; break;
        case 38: nativeSource = ModSource::envelope1; break;
        case 39: nativeSource = ModSource::envelope2; break;
        default: break;
        }
        ModDestination nativeDestination = ModDestination::pitch; double scale = 1.0; bool supported = true;
        switch (to) {
        case 1: nativeDestination = ModDestination::amplitude; break;
        case 3: nativeDestination = ModDestination::pan; break;
        case 4: nativeDestination = ModDestination::pitch; scale = 48; break;
        case 20: nativeDestination = ModDestination::oscillatorMix; break;
        case 24: nativeDestination = ModDestination::cutoff1; scale = 8; break;
        case 25: nativeDestination = ModDestination::cutoff2; scale = 8; break;
        default: supported = false; break;
        }
        if (nativeSource == ModSource::none || !supported) {
            warn("Unsupported matrix source/destination " + std::to_string(from) + "/" + std::to_string(to)); return;
        }
        const auto previous = slots; route(nativeSource, nativeDestination, amount * scale);
        if (slots != previous) { mapped[sourceOffset] = mapped[destinationOffset] = mapped[amountOffset] = true; }
    };
    constexpr std::array<std::array<std::size_t, 3>, 9> classicRoutes{{{{192,193,194}}, {{195,196,197}},
        {{195,198,199}}, {{200,201,202}}, {{200,203,204}}, {{200,205,206}}, {{231,232,233}}, {{234,235,236}}, {{237,238,239}}}};
    for (const auto& row : classicRoutes) matrix(row[0], row[1], row[2]);
    if (source.parameterCount == 512) {
        patch.modulationEnvelopes[0] = envelope(336); patch.modulationEnvelopes[1] = envelope(341);
        constexpr std::array<std::array<std::size_t, 3>, 9> extraRoutes{{{{192,346,347}}, {{192,348,349}},
            {{195,350,351}}, {{231,352,353}}, {{231,354,355}}, {{234,356,357}}, {{234,358,359}}, {{237,360,361}}, {{237,362,363}}}};
        for (const auto& row : extraRoutes) matrix(row[0], row[1], row[2]);
    }

    auto& fx = patch.effects;
    fx.chorusMix = normal(get(105)); fx.chorusRateHz = 0.01 * std::pow(1000.0, normal(get(106)));
    fx.chorusDepthMs = 8.0 * normal(get(107));
    if (fx.chorusMix > 0.0 && source.parameters[103] != 0) warn("Non-classic chorus type is approximated by native chorus.");
    const auto delayMode = get(112);
    fx.delayMix = delayMode ? normal(get(113)) : 0.0;
    fx.delaySeconds = std::max(0.001, 0.6936 * normal(get(114))); fx.delayFeedback = 0.95 * normal(get(115));
    const auto delayClock = get(148);
    if (delayClock && delayClock < 17) { fx.delaySync = true; fx.delayBeats = beats[delayClock]; }
    else if (delayClock) warn("Unsupported delay clock divider; using free delay time.");
    if (fx.delayMix > 0.0) warn("Virus delay routing, ratios, color and send law are approximated by native ping-pong delay.");
    if (get(228)) {
        fx.drive = 1.0 + 19.0 * normal(get(229)); fx.distortionMix = source.parameterCount == 512 ? normal(get(328)) : 1.0;
        warn("Virus distortion curve is approximated by tanh waveshaping.");
    }
    if (source.parameterCount == 512) {
        const auto mode = get(257); fx.reverbMix = mode ? normal(get(258)) : 0.0;
        fx.reverbSize = normal(get(260)); fx.reverbDamping = 0.95 * normal(get(261));
        if (fx.reverbMix > 0.0) warn("Virus reverb type, predelay, feedback and send law are approximated by native reverb.");
        if (source.parameters[504]) warn("Unison is retained but not synthesized.");
        if (source.parameters[508] || source.parameters[510]) warn("External input/Atomizer modes are not synthesized.");
    }
    if (source.parameters[27] || source.parameters[28] || source.parameters[50]) warn("FM, hard sync and ring modulation are retained but not synthesized.");
    if (source.parameters[5] || source.parameters[94]) warn("Portamento/mono/hold key modes are retained but not synthesized.");
    if (source.parameters[143]) warn("Arpeggiator is retained but not played.");
    if (source.parameters[49]) warn("Per-filter saturation is retained but not synthesized.");
    for (std::size_t i = 240; i < 250; ++i) mapped[i] = true;
    for (std::size_t i = 0; i < std::min(source.parameterCount, source.parameters.size()); ++i)
        if (!mapped[i]) result.unmappedParameters.push_back(i);
    patch = sanitized(patch, 192000.0); return result;
}
} // namespace virion
