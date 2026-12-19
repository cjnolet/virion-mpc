#include "virion/engine.hpp"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

namespace {
void check(bool ok, const char* message) {
    if (!ok) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
std::vector<float> render(virion::Engine& engine, std::size_t count) {
    std::vector<float> left(count, 99.0f), right(count, 99.0f);
    engine.render(left.data(), right.data(), count);
    for (std::size_t i = 0; i < count; ++i) {
        check(std::isfinite(left[i]) && std::abs(left[i]) <= 1.0f, "finite, bounded output");
        check(left[i] == right[i], "stereo buffers match mono prototype");
    }
    return left;
}
double power(const std::vector<float>& samples, std::size_t start = 0) {
    double sum = 0.0;
    for (std::size_t i = start; i < samples.size(); ++i) sum += samples[i] * samples[i];
    return sum / static_cast<double>(samples.size() - start);
}
double magnitude(const std::vector<float>& samples, double hz, double rate) {
    double real = 0.0, imag = 0.0;
    for (std::size_t i = 0; i < samples.size(); ++i) {
        const double phase = 2.0 * virion::pi * hz * static_cast<double>(i) / rate;
        real += samples[i] * std::cos(phase); imag += samples[i] * std::sin(phase);
    }
    return std::hypot(real, imag) / static_cast<double>(samples.size());
}
}

int main() {
    virion::Engine engine;
    check(power(render(engine, 512)) == 0.0, "startup silence overwrites output");
    engine.render(nullptr, nullptr, 0);
    engine.noteOn(-1, 100); engine.noteOn(128, 100); engine.noteOn(60, 128);
    check(engine.activeVoices() == 0, "invalid notes ignored");

    virion::Patch patch;
    patch.oscillator1 = patch.oscillator2 = virion::Waveform::sine;
    patch.detuneCents = 0.0; patch.amplitude = {0.0, 0.0, 1.0, 0.02};
    patch.cutoffHz = 15000.0;
    engine.setPatch(patch); engine.noteOn(69, 127);
    render(engine, 2048);
    auto tone = render(engine, 48000);
    check(power(tone) > 0.01, "audible sustained tone");
    check(magnitude(tone, 440.0, 48000.0) > 30.0 * magnitude(tone, 441.0, 48000.0), "A4 tuning");
    engine.pitchBend(12.0); render(engine, 2048); tone = render(engine, 48000);
    check(magnitude(tone, 880.0, 48000.0) > 30.0 * magnitude(tone, 440.0, 48000.0), "octave pitch bend");
    engine.noteOn(69, 0); render(engine, 1000);
    check(engine.activeVoices() == 0 && power(render(engine, 100)) == 0.0, "velocity-zero release reaches silence");

    engine.noteOn(60, 100); engine.noteOn(60, 100); render(engine, 100);
    engine.noteOff(60); render(engine, 1000);
    check(engine.activeVoices() == 1, "overlapping same-key FIFO release");
    engine.sustain(true); engine.noteOff(60); render(engine, 2000);
    check(engine.activeVoices() == 1, "pedal holds released key");
    engine.sustain(false); render(engine, 1000);
    check(engine.activeVoices() == 0, "pedal up releases voice");
    for (int note = 40; note < 70; ++note) engine.noteOn(note, 127);
    check(engine.activeVoices() == 16, "bounded voice stealing");
    engine.sustain(true); engine.allNotesOff(); render(engine, 1000);
    check(engine.activeVoices() == 0, "all-notes-off clears sustain and releases voices");

    virion::Engine whole, split;
    whole.noteOn(60, 100); split.noteOn(60, 100);
    const auto expected = render(whole, 4096);
    std::vector<float> actual;
    for (const std::size_t count : {1U, 63U, 511U, 7U, 1024U, 2490U}) {
        const auto block = render(split, count); actual.insert(actual.end(), block.begin(), block.end());
    }
    check(expected == actual, "sample sequence independent of host block size");
    split.panic(); check(power(render(split, 128)) == 0.0, "panic immediately silences");

    virion::Envelope env;
    env.start(); const virion::EnvelopeSettings adsr{0.01, 0.02, 0.25, 0.01};
    for (int i = 0; i < 10; ++i) env.process(adsr, 1000.0);
    check(std::abs(env.level() - 1.0) < 1e-12, "attack timing");
    for (int i = 0; i < 22; ++i) env.process(adsr, 1000.0);
    check(std::abs(env.level() - 0.25) < 1e-12, "decay and sustain timing");
    env.stop(0.01, 1000.0);
    for (int i = 0; i < 10; ++i) env.process(adsr, 1000.0);
    check(!env.active(), "release timing");

    virion::Lowpass filter;
    filter.configure(500.0, 0.707, 48000.0);
    double pass = 0.0, stop = 0.0;
    for (int i = 0; i < 48000; ++i) {
        const double y = filter.process(std::sin(2.0 * virion::pi * 100.0 * i / 48000.0));
        if (i > 24000) pass += y * y;
    }
    for (int i = 0; i < 48000; ++i) {
        const double y = filter.process(std::sin(2.0 * virion::pi * 5000.0 * i / 48000.0));
        if (i > 24000) stop += y * y;
    }
    check(pass > 1000.0 * stop, "lowpass suppresses out-of-band energy");

    for (const double rate : {8000.0, 44100.0, 48000.0, 96000.0, 192000.0}) {
        for (const auto wave : {virion::Waveform::sine, virion::Waveform::saw, virion::Waveform::pulse}) {
            engine.prepare(rate); patch.oscillator1 = patch.oscillator2 = wave;
            patch.cutoffHz = rate; patch.resonanceQ = 10.0; patch.pulseWidth = 0.05;
            engine.setPatch(patch);
            for (int note = 112; note < 128; ++note) engine.noteOn(note, 127);
            render(engine, 4096); engine.pitchBend(24); render(engine, 4096);
        }
    }
    const double nan = std::numeric_limits<double>::quiet_NaN();
    patch.gain = patch.cutoffHz = patch.resonanceQ = patch.oscillatorMix = nan;
    patch.detuneCents = patch.pulseWidth = nan; patch.amplitude = {nan, nan, nan, nan};
    engine.prepare(nan); engine.setPatch(patch); engine.pitchBend(nan);
    engine.noteOn(69, 100); render(engine, 10000);
    check(engine.sampleRate() == 48000.0, "invalid sample rate defaults safely");
    engine.prepare(44100.0); check(engine.activeVoices() == 0, "prepare resets voices");
    std::cout << "PASS: tuning, envelopes, sustain, voices, blocks, filter, rates, invalid inputs\n";
}
