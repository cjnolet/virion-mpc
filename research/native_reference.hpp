#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

// Native mathematical reference components, not a complete Virus engine.
// Floating-point processing below does not reproduce DSP56300 accumulator,
// scaling-mode, saturation or rounding behavior. Coefficient generation and
// assignment to particular Virus modes have not been recovered.
namespace virion::reference {
constexpr std::int32_t q23_max = 0x7fffff;
constexpr double q23_scale = 8388608.0;

inline std::int32_t positive_q23(double x) {
    return static_cast<std::int32_t>(std::clamp(
        std::llround(x*q23_scale), 0LL, static_cast<long long>(q23_max)));
}

inline std::array<std::int32_t,65> make_exp2_table() {
    std::array<std::int32_t,65> result{};
    for(std::size_t i=0;i<result.size();++i)
        result[i]=positive_q23(std::exp2(static_cast<double>(i)/64.0-1.0));
    return result;
}

inline std::array<std::int32_t,65> make_sqrt_table() {
    std::array<std::int32_t,65> result{};
    for(std::size_t i=0;i<result.size();++i)
        result[i]=positive_q23(std::sqrt(static_cast<double>(i)/64.0));
    return result;
}

inline double interpolate(double a, double b, double fraction) {
    return a + fraction*(b-a);
}

template<std::size_t N>
inline double lookup_clamped(const std::array<std::int32_t,N>& table, double position) {
    static_assert(N>=2);
    position=std::clamp(position,0.0,static_cast<double>(N-1));
    const auto index=std::min(static_cast<std::size_t>(position),N-2);
    return interpolate(table[index]/q23_scale,table[index+1]/q23_scale,position-index);
}

struct BiquadCoefficients {
    double b0=1.0,b1=0.0,b2=0.0;
    // Signed feedback coefficients: plus sign in the recurrence.
    double feedback1=0.0,feedback2=0.0;
};

struct Biquad {
    BiquadCoefficients coefficients;
    double x1=0.0,x2=0.0,y1=0.0,y2=0.0;
    double process(double input) {
        const auto& c=coefficients;
        const double output=c.b0*input+c.b1*x1+c.b2*x2+c.feedback1*y1+c.feedback2*y2;
        x2=x1;x1=input;y2=y1;y1=output;
        return output;
    }
    void reset() {x1=x2=y1=y2=0.0;}
};

struct TwoStageFilter {
    std::array<Biquad,2> stages;
    double process(double input) {return stages[1].process(stages[0].process(input));}
    void reset() {for(auto& stage:stages)stage.reset();}
};
}
