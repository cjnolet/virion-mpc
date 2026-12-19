#include "virion/engine.hpp"
#include "virion/preset_io.hpp"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>

namespace {
void check(bool valid, const char* message) {
    if (!valid) { std::cerr << message << '\n'; std::exit(1); }
}
double harmonic(const std::vector<double>& audio, int bin) {
    double real = 0, imaginary = 0;
    for (std::size_t i = 0; i < audio.size(); ++i) {
        const double phase = 2 * virion::pi * bin * static_cast<double>(i) / audio.size();
        real += audio[i] * std::cos(phase); imaginary += audio[i] * std::sin(phase);
    }
    return 2 * std::hypot(real, imaginary) / audio.size();
}
}
int main() {
    virion::Oscillator oscillator;
    std::vector<double> samples(48000);
    double dc = 0;
    for (auto& sample : samples) {
        sample = oscillator.process(virion::Waveform::triangle, 100.0/48000, .5);
        dc += sample;
        check(std::isfinite(sample) && std::abs(sample) <= 1, "Triangle range");
    }
    check(std::abs(dc / samples.size()) < 1e-10, "Triangle DC");
    const double fundamental = harmonic(samples, 100);
    check(std::abs(fundamental - 8 / (virion::pi * virion::pi)) < .001, "Triangle amplitude");
    check(harmonic(samples, 200) < 1e-8, "Triangle even harmonics");
    check(std::abs(harmonic(samples, 300) / fundamental - 1.0/9) < .001, "Triangle odd harmonics");
    for (double dt : {.001, .1, .3, .45}) {
        virion::Oscillator high;
        for (int i = 0; i < 10000; ++i) {
            const double value = high.process(virion::Waveform::triangle, dt, .5);
            check(std::isfinite(value) && std::abs(value) <= 1.000001, "High-frequency triangle unstable");
        }
    }
    virion::Patch patch; patch.oscillator1 = virion::Waveform::triangle;
    std::stringstream serialized;
    check(virion::savePreset(serialized, patch), "Save triangle patch");
    virion::Patch loaded;
    check(virion::loadPreset(serialized, loaded) && loaded.oscillator1 == patch.oscillator1, "Triangle preset round trip");
    // Existing numeric oscillator values remain unchanged in version 1 presets.
    check(static_cast<int>(virion::Waveform::pulse) == 2, "Existing enum ABI");
    std::cout << "PASS: triangle tuning/harmonics, DC, high frequencies and preset storage\n";
}
