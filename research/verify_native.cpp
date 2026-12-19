#include "native_reference.hpp"
#include <iostream>
#include <stdexcept>

void expect_close(double actual,double expected) {
    if(std::abs(actual-expected)>1e-12)throw std::runtime_error("reference check failed");
}

int main() {
    using namespace virion::reference;
    expect_close(interpolate(-1.0,1.0,0.25),-0.5);
    const std::array<std::int32_t,3> ramp{0,2097152,4194304};
    expect_close(lookup_clamped(ramp,0.5),0.125);
    expect_close(lookup_clamped(ramp,-2.0),0.0);
    expect_close(lookup_clamped(ramp,9.0),0.5);
    // Independent analytic impulse: H(z)=1/(1-0.5*z^-1).
    Biquad recursive;
    recursive.coefficients.feedback1=0.5;
    for(int n=0;n<24;++n)expect_close(recursive.process(n==0?1.0:0.0),std::ldexp(1.0,-n));
    recursive.reset();expect_close(recursive.process(0.0),0.0);
    // Two FIR stages H(z)=(1+0.5*z^-1)^2=1+z^-1+0.25*z^-2.
    TwoStageFilter cascade;
    for(auto& stage:cascade.stages)stage.coefficients.b1=0.5;
    for(double expected:{1.0,1.0,0.25,0.0}) {
        static bool first=true;
        expect_close(cascade.process(first?1.0:0.0),expected);first=false;
    }
    // Emitted tables are checked independently against the supplied firmware.
    for(const auto& table:{make_exp2_table(),make_sqrt_table()}) {
        for(auto value:table)std::cout<<value<<' ';
        std::cout<<'\n';
    }
}
