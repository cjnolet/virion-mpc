#pragma once
#include "patch.hpp"
#include <iomanip>
#include <istream>
#include <locale>
#include <ostream>
#include <set>
#include <sstream>
#include <string>
#include <type_traits>

// Versioned native patch settings only. These functions allocate and perform I/O:
// use them outside the audio callback, then hand a Patch to the audio thread.
namespace virion {
namespace detail {
template<class Visitor> void visitPatch(Patch& patch, Visitor visit) {
#define VIRION_FIELD(field) visit(#field, patch.field)
    VIRION_FIELD(oscillator1); VIRION_FIELD(oscillator2); VIRION_FIELD(oscillatorMix);
    VIRION_FIELD(detuneCents); VIRION_FIELD(pulseWidth); VIRION_FIELD(subLevel); VIRION_FIELD(noiseLevel);
    VIRION_FIELD(oscillator1Semitones); VIRION_FIELD(oscillator2Semitones); VIRION_FIELD(pulseWidth2);
    VIRION_FIELD(cutoffHz); VIRION_FIELD(resonanceQ); VIRION_FIELD(gain);
    VIRION_FIELD(filter1Mode); VIRION_FIELD(filter2Mode); VIRION_FIELD(cutoff2Hz); VIRION_FIELD(resonance2Q);
    VIRION_FIELD(filterRouting); VIRION_FIELD(filterBalance); VIRION_FIELD(filterEnvelopeOctaves);
    VIRION_FIELD(keyTracking); VIRION_FIELD(velocityToCutoff); VIRION_FIELD(pan);
    VIRION_FIELD(effects.drive); VIRION_FIELD(effects.distortionMix);
    VIRION_FIELD(effects.chorusRateHz); VIRION_FIELD(effects.chorusDepthMs); VIRION_FIELD(effects.chorusMix);
    VIRION_FIELD(effects.delaySeconds); VIRION_FIELD(effects.delayFeedback); VIRION_FIELD(effects.delayMix);
    VIRION_FIELD(effects.delaySync); VIRION_FIELD(effects.delayBeats);
    VIRION_FIELD(effects.reverbSize); VIRION_FIELD(effects.reverbDamping); VIRION_FIELD(effects.reverbMix);
#undef VIRION_FIELD
    const auto envelope = [&visit](const std::string& key, EnvelopeSettings& env) {
        visit(key + ".attack", env.attack); visit(key + ".decay", env.decay);
        visit(key + ".sustain", env.sustain); visit(key + ".release", env.release);
    };
    envelope("amplitude", patch.amplitude); envelope("filterEnvelope", patch.filterEnvelope);
    for (std::size_t i = 0; i < 2; ++i) {
        const auto suffix = std::to_string(i);
        envelope("modEnvelope" + suffix, patch.modulationEnvelopes[i]);
        const auto prefix = "lfo" + suffix;
        auto& lfo = patch.lfos[i];
        visit(prefix + ".waveform", lfo.waveform); visit(prefix + ".rateHz", lfo.rateHz);
        visit(prefix + ".tempoSync", lfo.tempoSync); visit(prefix + ".beatsPerCycle", lfo.beatsPerCycle);
    }
    for (std::size_t i = 0; i < patch.modulation.size(); ++i) {
        const auto prefix = "mod" + std::to_string(i);
        auto& slot = patch.modulation[i];
        visit(prefix + ".source", slot.source); visit(prefix + ".destination", slot.destination);
        visit(prefix + ".amount", slot.amount);
    }
}
template<class T> constexpr int enumMaximum() {
    if constexpr (std::is_same_v<T, Waveform>) return static_cast<int>(Waveform::pulse);
    else if constexpr (std::is_same_v<T, FilterMode>) return static_cast<int>(FilterMode::bypass);
    else if constexpr (std::is_same_v<T, FilterRouting>) return static_cast<int>(FilterRouting::parallel);
    else if constexpr (std::is_same_v<T, LfoWave>) return static_cast<int>(LfoWave::sampleHold);
    else if constexpr (std::is_same_v<T, ModSource>) return static_cast<int>(ModSource::amplitudeEnvelope);
    else return static_cast<int>(ModDestination::pan);
}
template<class T> bool assign(T& target, double value) {
    if (!std::isfinite(value)) return false;
    if constexpr (std::is_same_v<T, double>) target = value;
    else if constexpr (std::is_same_v<T, bool>) {
        if (value != 0.0 && value != 1.0) return false;
        target = value != 0.0;
    } else {
        if (value < 0.0 || value > enumMaximum<T>() || std::floor(value) != value) return false;
        target = static_cast<T>(static_cast<int>(value));
    }
    return true;
}
}

inline bool savePreset(std::ostream& output, Patch patch) {
    patch = sanitized(patch, 192000.0);
    bool valid = true;
    detail::visitPatch(patch, [&valid](const auto&, auto& field) {
        auto copy = field; if (!detail::assign(copy, static_cast<double>(field))) valid = false;
    });
    if (!valid) return false;
    std::ostringstream text;
    text.imbue(std::locale::classic()); text << "VirionPatch 1\n" << std::setprecision(17);
    detail::visitPatch(patch, [&text](const auto& name, auto& field) { text << name << ' ' << static_cast<double>(field) << '\n'; });
    output << text.str(); return static_cast<bool>(output);
}

inline bool loadPreset(std::istream& input, Patch& destination, std::string* error = nullptr) {
    const auto fail = [error](const char* reason) { if (error) *error = reason; return false; };
    char line[256]{};
    if (!input.getline(line, sizeof(line))) return fail("Missing preset header");
    std::string header(line); if (!header.empty() && header.back() == '\r') header.pop_back();
    if (header != "VirionPatch 1") return fail("Unsupported preset format or version");
    Patch candidate;
    std::size_t expected = 0;
    detail::visitPatch(candidate, [&expected](const auto&, auto&) { ++expected; });
    std::set<std::string> seen;
    while (input.getline(line, sizeof(line))) {
        std::istringstream row(line); row.imbue(std::locale::classic());
        std::string key, extra; double value = 0;
        if (!(row >> key >> value) || (row >> extra)) return fail("Malformed preset field");
        if (!seen.insert(key).second) return fail("Duplicate preset field");
        bool found = false, valid = true;
        detail::visitPatch(candidate, [&](const auto& name, auto& field) {
            if (name == key) { found = true; valid = detail::assign(field, value); }
        });
        if (!found || !valid) return fail("Unknown field or invalid value");
    }
    if (input.bad() || (!input.eof() && input.fail())) return fail("Preset read failed or line too long");
    if (seen.size() != expected) return fail("Incomplete preset");
    destination = sanitized(candidate, 192000.0);
    if (error) error->clear();
    return true;
}
} // namespace virion
