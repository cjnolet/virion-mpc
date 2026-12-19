#include "virion/preset_io.hpp"
#include "virion/presets.hpp"
#include "virion/virus_bank.hpp"
#include <fstream>
#include <iostream>

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "list") {
        for (const auto name : virion::presets::names) std::cout << name << '\n';
        return 0;
    }
    if (argc == 4 && std::string(argv[1]) == "save") {
        const std::string name = argv[2];
        if (std::find(virion::presets::names.begin(), virion::presets::names.end(), name) == virion::presets::names.end()) {
            std::cerr << "Unknown factory patch\n"; return 1;
        }
        std::ofstream output(argv[3]);
        const bool saved = virion::savePreset(output, virion::presets::make(name)); output.close();
        if (!saved || !output) { std::cerr << "Preset write failed\n"; return 1; }
        return 0;
    }
    if (argc == 3 && std::string(argv[1]) == "bank-info") {
        std::ifstream input(argv[2], std::ios::binary); std::vector<virion::VirusPreset> presets; std::string error;
        if (!virion::loadVirusBank(input, presets, &error)) { std::cerr << error << '\n'; return 1; }
        for (const auto& preset : presets) std::cout << static_cast<int>(preset.program) << '\t' << preset.name << '\n';
        std::cout << presets.size() << " validated TI presets; native sound mapping pending\n"; return 0;
    }
    if (argc == 3 && std::string(argv[1]) == "validate") {
        std::ifstream input(argv[2]); virion::Patch patch; std::string error;
        if (!virion::loadPreset(input, patch, &error)) { std::cerr << error << '\n'; return 1; }
        std::cout << "Valid Virion native preset\n"; return 0;
    }
    std::cerr << "Usage: preset-tool list | save NAME FILE | validate FILE | bank-info MIDI_OR_SYSEX\n"; return 1;
}
