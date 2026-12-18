#include "virion/preset_io.hpp"
#include "virion/presets.hpp"
#include <cstdlib>
#include <iostream>

namespace {
void check(bool ok, const char* message) {
    if (!ok) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
std::string saved(const virion::Patch& patch) {
    std::ostringstream output; check(virion::savePreset(output, patch), "preset saves"); return output.str();
}
void rejected(const std::string& text) {
    auto destination = virion::presets::make("motion"); const auto before = saved(destination);
    std::istringstream input(text); std::string error;
    check(!virion::loadPreset(input, destination, &error) && !error.empty(), "malformed preset rejected");
    check(saved(destination) == before, "failed load leaves destination unchanged");
}
}
int main() {
    for (const auto name : virion::presets::names) {
        auto patch = virion::presets::make(name);
        patch.modulation[7] = {virion::ModSource::amplitudeEnvelope, virion::ModDestination::amplitude, 0.3};
        patch.lfos[1].waveform = virion::LfoWave::sampleHold;
        patch.modulationEnvelopes[1] = {0.123, 0.456, 0.789, 1.234};
        const auto bytes = saved(patch); std::istringstream input(bytes); virion::Patch loaded;
        check(virion::loadPreset(input, loaded), "preset reloads");
        check(saved(loaded) == bytes, "all preset fields round-trip exactly");
        std::string windows;
        for (const char c : bytes) { if (c == '\n') windows += '\r'; windows += c; }
        std::istringstream win(windows); check(virion::loadPreset(win, loaded), "CRLF format supported");
    }
    auto text = saved(virion::Patch{});
    rejected(""); rejected("VirionPatch 2\n"); rejected(text + "gain 1\n");
    rejected(text.substr(0, text.rfind("mod7.amount"))); rejected(text + "unknown 3\n");
    auto changed = text; changed.replace(changed.find("oscillator1 1"), 13, "oscillator1 99"); rejected(changed);
    changed = text; const auto value = changed.find("effects.delaySync 0");
    changed.replace(value, 19, "effects.delaySync 2"); rejected(changed);
    rejected(text + std::string(400, 'x')); rejected(text + "x nan\n");
    rejected(text + "x 1e309\n"); rejected(text + "x 1 extra\n");
    auto patch = virion::Patch{}; patch.filter1Mode = static_cast<virion::FilterMode>(999);
    std::ostringstream output; check(!virion::savePreset(output, patch) && output.str().empty(), "invalid enum cannot save");
    std::cout << "PASS: native preset round-trips, versions, malformed input, atomic load\n";
}
