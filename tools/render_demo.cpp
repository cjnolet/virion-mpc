#include "virion/engine.hpp"
#include "virion/preset_io.hpp"
#include "virion/presets.hpp"
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>

namespace {
void little(std::ostream& out, std::uint32_t value, int bytes) {
    for (int i = 0; i < bytes; ++i) out.put(static_cast<char>((value >> (i * 8)) & 255U));
}
}
int main(int argc, char** argv) {
    if (argc < 2 || argc > 3) { std::cerr << "Usage: render-demo output.wav [factory-name|native-preset-file]\n"; return 1; }
    const std::string name = argc == 3 ? argv[2] : "pad";
    virion::Patch patch;
    if (std::find(virion::presets::names.begin(), virion::presets::names.end(), name) != virion::presets::names.end()) {
        patch = virion::presets::make(name);
    } else {
        std::ifstream input(name); std::string error;
        if (!virion::loadPreset(input, patch, &error)) { std::cerr << "Cannot load preset: " << error << '\n'; return 1; }
    }
    constexpr std::uint32_t rate = 48000, frames = rate * 11, dataBytes = frames * 4;
    std::ofstream out(argv[1], std::ios::binary | std::ios::trunc);
    if (!out) { std::cerr << "Cannot create output\n"; return 1; }
    out.write("RIFF", 4); little(out, 36 + dataBytes, 4); out.write("WAVEfmt ", 8);
    little(out, 16, 4); little(out, 1, 2); little(out, 2, 2); little(out, rate, 4);
    little(out, rate * 4, 4); little(out, 4, 2); little(out, 16, 2);
    out.write("data", 4); little(out, dataBytes, 4);
    virion::Engine engine(rate);
    patch.gain = 0.12;
    if (!engine.setPatch(patch)) { std::cerr << "Patch requires external resources; use render-sequence with its libraries\n"; return 1; }
    engine.setTempo(120.0);
    const std::array<std::array<int, 3>, 4> chords{{{{48, 55, 63}}, {{44, 51, 60}}, {{51, 58, 65}}, {{46, 53, 62}}}};
    std::array<float, 256> left{}, right{};
    for (std::uint32_t frame = 0; frame < frames;) {
        // Segments end exactly at chord gates, independent of render block size.
        const auto segment = frame / rate;
        if (frame % rate == 0 && segment < 8) {
            if (segment % 2 == 0) for (const int note : chords[segment / 2]) engine.noteOn(note, 105);
            else engine.allNotesOff();
        }
        const auto count = std::min<std::uint32_t>(256, rate - frame % rate);
        engine.render(left.data(), right.data(), count);
        for (std::uint32_t i = 0; i < count; ++i) {
            // Export-only final 250 ms fade: the engine's effect tails continue.
            const double fade = std::min(1.0, static_cast<double>(frames - 1 - frame - i) / (rate * 0.25));
            little(out, static_cast<std::uint16_t>(static_cast<std::int16_t>(std::lrint(left[i] * fade * 32767.0))), 2);
            little(out, static_cast<std::uint16_t>(static_cast<std::int16_t>(std::lrint(right[i] * fade * 32767.0))), 2);
        }
        frame += count;
    }
    out.close();
    if (!out) { std::cerr << "Failed writing output\n"; return 1; }
    std::cout << "Rendered eleven seconds of Virion " << name << " chords and effect tails to " << argv[1] << '\n';
}
