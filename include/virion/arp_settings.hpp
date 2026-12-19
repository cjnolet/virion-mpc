#pragma once
#include "dsp.hpp"

namespace virion {
enum class ArpMode { off, up, down, upDown, asPlayed, random, chord, matrix };
struct ArpUserStep {
    std::uint8_t length = 64, velocity = 100;
    bool enabled = true;
};
struct ArpSettings {
    ArpMode mode = ArpMode::off;
    std::uint8_t pattern = 1, octaves = 1, clock = 4, noteLength = 64, swing = 0, userLength = 32;
    bool hold = false, tempoSync = true;
    double tempo = 120;
    std::array<ArpUserStep, 32> steps{};
};
inline ArpSettings sanitized(ArpSettings settings) {
    if (static_cast<int>(settings.mode) < 0 || static_cast<int>(settings.mode) > 7) settings.mode = ArpMode::off;
    settings.pattern = std::min<std::uint8_t>(settings.pattern, 63);
    settings.octaves = std::clamp<std::uint8_t>(settings.octaves, 1, 4);
    settings.clock = std::min<std::uint8_t>(settings.clock, 17);
    settings.noteLength = std::min<std::uint8_t>(settings.noteLength, 127);
    settings.swing = std::min<std::uint8_t>(settings.swing, 127);
    settings.userLength = std::clamp<std::uint8_t>(settings.userLength, 1, 32);
    settings.tempo = bounded(settings.tempo, 63, 190, 120);
    for (auto& step : settings.steps) {
        step.length = std::min<std::uint8_t>(step.length, 127);
        step.velocity = std::min<std::uint8_t>(step.velocity, 127);
    }
    return settings;
}
} // namespace virion
