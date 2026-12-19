#pragma once
#include <complex>

namespace virion_visual {
constexpr int editableCount=306,visualStart=307,wavePoints=96,filterPoints=96;
constexpr int visualCount=3*wavePoints+2*filterPoints+2*wavePoints;

// Magnitude response of the engine's trapezoidal state-variable filter. This is
// the static patch response, excluding envelopes, MIDI and audio-rate modulation.
inline double response(virion::FilterMode mode,double cutoff,double q,double frequency,double rate) {
    using namespace virion;
    if(mode==FilterMode::bypass)return 1;
    const double g=std::tan(pi*std::clamp(cutoff,20.0,rate*.45)/rate);
    const std::complex<double> s(0,std::tan(pi*std::clamp(frequency,1.0,rate*.499)/rate)/g);
    const double k=1/std::clamp(q,.5,10.0);
    const auto denominator=s*s+k*s+1.0;
    std::complex<double> h;
    if(mode==FilterMode::highpass12 || mode==FilterMode::highpass24)h=s*s/denominator;
    else if(mode==FilterMode::bandpass)h=k*s/denominator;
    else if(mode==FilterMode::notch)h=(s*s+1.0)/denominator;
    else h=1.0/denominator;
    if(mode==FilterMode::lowpass24 || mode==FilterMode::highpass24)h*=h;
    return std::abs(h);
}
inline double wave(const virion::Patch& patch,int oscillator,double phase,
                   const virion::WavetableLibrary& tables,const virion::ClassicWaveLibrary& classics) {
    using namespace virion;
    const Waveform kind=oscillator==0?patch.oscillator1:oscillator==1?patch.oscillator2:patch.oscillator3;
    const double width=oscillator==1?patch.pulseWidth2:patch.pulseWidth;
    constexpr double increment=1e-6; // one-cycle shape, without pitch-dependent band limiting
    if(kind==Waveform::wavetable) {
        const auto& table=tables.tables[patch.wavetableIds[size_t(oscillator)]];
        return table.ready()?table.sample(phase,increment,patch.wavetablePositions[size_t(oscillator)],patch.wavetableInterpolation[size_t(oscillator)]):0;
    }
    if(kind==Waveform::classic) {
        const auto id=patch.classicWaveIds[size_t(oscillator)];
        const auto& table=classics.tables[id];
        if(id>=2 && !table.ready())return 0;
        const double spectral=id==0?Oscillator::raw(Waveform::sine,phase,width):id==1?
            Oscillator::raw(Waveform::triangle,phase+.75,width):table.sample(phase,increment,0);
        const double shape=patch.classicShapes[size_t(oscillator)]*127;
        const double saw=Oscillator::raw(Waveform::saw,phase,width);
        return shape<=64?spectral+shape/64*(saw-spectral):saw+(shape-64)/63*(Oscillator::raw(Waveform::pulse,phase,width)-saw);
    }
    return Oscillator::raw(kind,phase,width);
}
}
