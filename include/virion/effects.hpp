#pragma once
#include "patch.hpp"
#include <vector>

namespace virion {
struct Stereo { double left = 0.0, right = 0.0; };

class DelayLine {
public:
    void prepare(std::size_t capacity) { samples_.assign(std::max<std::size_t>(capacity, 4), 0.0); position_ = 0; }
    void reset() { std::fill(samples_.begin(), samples_.end(), 0.0); position_ = 0; }
    double read(double delaySamples) const {
        if (samples_.empty()) return 0.0;
        const double delay = bounded(delaySamples, 1.0, static_cast<double>(samples_.size() - 2), 1.0);
        double position = static_cast<double>(position_) - delay;
        if (position < 0.0) position += static_cast<double>(samples_.size());
        const auto first = static_cast<std::size_t>(position);
        const auto second = (first + 1) % samples_.size();
        return samples_[first] + (position - static_cast<double>(first)) * (samples_[second] - samples_[first]);
    }
    void write(double sample) {
        if (samples_.empty()) return;
        samples_[position_] = std::abs(sample) < 1e-20 ? 0.0 : sample;
        if (++position_ == samples_.size()) position_ = 0;
    }
private:
    std::vector<double> samples_;
    std::size_t position_ = 0;
};

// Original stereo algorithmic effects, not a model of Virus effects.
class Effects {
public:
    void prepare(double rate) {
        rate_ = bounded(rate, 8000.0, 192000.0, 48000.0);
        for (auto& line : chorus_) line.prepare(static_cast<std::size_t>(rate_ * 0.04) + 4);
        for (auto& line : delay_) line.prepare(static_cast<std::size_t>(rate_ * 2.0) + 4);
        for (std::size_t channel = 0; channel < 2; ++channel) {
            for (std::size_t i = 0; i < 4; ++i) {
                combLength_[channel][i] = std::round(rate_ * (combSeconds_[i] + channel * 0.00079));
                comb_[channel][i].prepare(static_cast<std::size_t>(combLength_[channel][i]) + 4);
            }
            for (std::size_t i = 0; i < 2; ++i) {
                allpassLength_[channel][i] = std::round(rate_ * (allpassSeconds_[i] + channel * 0.00031));
                allpass_[channel][i].prepare(static_cast<std::size_t>(allpassLength_[channel][i]) + 4);
            }
        }
        for (auto& value : controls_) value.prepare(rate_);
        setSettings(EffectsSettings{}, 120.0, true); reset();
    }
    void setSettings(EffectsSettings settings, double tempo = 120.0, bool immediate = false) {
        settings = sanitized(settings);
        const double delayTime = settings.delaySync ? bounded(60.0 * settings.delayBeats /
            bounded(tempo, 20.0, 300.0, 120.0), 0.001, 2.0, 0.375) : settings.delaySeconds;
        const std::array<double, controlCount> values{{settings.drive, settings.distortionMix,
            settings.chorusRateHz, settings.chorusDepthMs, settings.chorusMix, delayTime,
            settings.delayFeedback, settings.delayMix, settings.reverbSize,
            settings.reverbDamping, settings.reverbMix}};
        for (std::size_t i = 0; i < values.size(); ++i) {
            if (immediate) controls_[i].reset(values[i]); else controls_[i].target(values[i]);
        }
    }
    void reset() {
        for (auto& line : chorus_) line.reset();
        for (auto& line : delay_) line.reset();
        for (auto& channel : comb_) for (auto& line : channel) line.reset();
        for (auto& channel : allpass_) for (auto& line : channel) line.reset();
        damping_ = {}; phase_ = 0.0;
    }
    Stereo process(Stereo input) {
        std::array<double, controlCount> c{};
        for (std::size_t i = 0; i < c.size(); ++i) c[i] = controls_[i].next();
        Stereo result = input;
        if (c[distortionMix] > 0.0) {
            const double normal = std::tanh(c[drive]);
            result.left = blend(result.left, std::tanh(c[drive] * result.left) / normal, c[distortionMix]);
            result.right = blend(result.right, std::tanh(c[drive] * result.right) / normal, c[distortionMix]);
        }
        const double modLeft = std::sin(2.0 * pi * phase_);
        const double modRight = std::sin(2.0 * pi * (phase_ + 0.25));
        const double chorusLeft = chorus_[0].read(rate_ * (0.012 + 0.001 * c[chorusDepth] * modLeft));
        const double chorusRight = chorus_[1].read(rate_ * (0.012 + 0.001 * c[chorusDepth] * modRight));
        chorus_[0].write(result.left); chorus_[1].write(result.right);
        result.left = blend(result.left, chorusLeft, c[chorusMix]);
        result.right = blend(result.right, chorusRight, c[chorusMix]);
        phase_ += c[chorusRate] / rate_; if (phase_ >= 1.0) phase_ -= 1.0;

        const double delayedLeft = delay_[0].read(rate_ * c[delayTime]);
        const double delayedRight = delay_[1].read(rate_ * c[delayTime]);
        delay_[0].write(result.left + delayedRight * c[delayFeedback]);
        delay_[1].write(result.right + delayedLeft * c[delayFeedback]);
        result.left = blend(result.left, delayedLeft, c[delayMix]);
        result.right = blend(result.right, delayedRight, c[delayMix]);

        const double feedback = 0.55 + 0.4 * c[reverbSize];
        std::array<double, 2> wet{};
        for (std::size_t channel = 0; channel < 2; ++channel) {
            const double signal = channel == 0 ? result.left : result.right;
            for (std::size_t i = 0; i < 4; ++i) {
                const double delayed = comb_[channel][i].read(combLength_[channel][i]);
                double& damp = damping_[channel][i];
                damp = delayed * (1.0 - c[reverbDamping]) + damp * c[reverbDamping];
                if (std::abs(damp) < 1e-20) damp = 0.0;
                comb_[channel][i].write(signal * 0.2 + damp * feedback);
                wet[channel] += delayed * 0.25;
            }
            for (std::size_t i = 0; i < 2; ++i) {
                const double delayed = allpass_[channel][i].read(allpassLength_[channel][i]);
                const double output = delayed - 0.5 * wet[channel];
                allpass_[channel][i].write(wet[channel] + 0.5 * output);
                wet[channel] = output;
            }
        }
        return {blend(result.left, wet[0], c[reverbMix]), blend(result.right, wet[1], c[reverbMix])};
    }
private:
    enum Control : std::size_t { drive, distortionMix, chorusRate, chorusDepth, chorusMix,
        delayTime, delayFeedback, delayMix, reverbSize, reverbDamping, reverbMix, controlCount };
    static double blend(double dry, double wet, double mix) { return dry + mix * (wet - dry); }
    static constexpr std::array<double, 4> combSeconds_{{0.0297, 0.0371, 0.0411, 0.0437}};
    static constexpr std::array<double, 2> allpassSeconds_{{0.005, 0.0017}};
    std::array<Smoother, controlCount> controls_{};
    std::array<DelayLine, 2> chorus_, delay_;
    std::array<std::array<DelayLine, 4>, 2> comb_;
    std::array<std::array<DelayLine, 2>, 2> allpass_;
    std::array<std::array<double, 4>, 2> damping_{}, combLength_{};
    std::array<std::array<double, 2>, 2> allpassLength_{};
    double rate_ = 48000.0, phase_ = 0.0;
};
} // namespace virion
