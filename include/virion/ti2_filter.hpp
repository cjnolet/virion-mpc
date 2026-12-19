#pragma once
#include "ti2_kernels.hpp"
#include <istream>
#include <string>

namespace virion::ti2 {
enum class FilterShape { lowpass, highpass, bandpass, notch };
// Local user-extracted resources; no table contents are distributed here.
struct FilterTables {
    std::array<int32_t,288> feedback{};
    std::array<int32_t,32> frequency{};
    std::array<std::array<int32_t,9>,4> gain{};
    std::array<int32_t,17> analogResonance{};
    std::array<int32_t,18> analogWarp{};
    std::array<int32_t,65> exponential{};
    bool hasAnalog=false;
};
inline bool loadFilterTables(std::istream& input,FilterTables& output,std::string* error=nullptr) {
    const auto fail=[&](){if(error)*error="Invalid TI2 filter resource";return false;};
    std::string magic;unsigned version=0;
    if(!(input>>magic>>version)||magic!="VirionFilterTables"||(version!=1 && version!=2))return fail();
    FilterTables candidate;
    const auto section=[&](const std::string& expected,auto& data) {
        std::string name;if(!(input>>name)||name!=expected)return false;
        for(auto& word:data){int64_t value=0;if(!(input>>value)||value< -8388608||value>8388607)return false;word=int32_t(value);}
        return true;
    };
    if(!section("feedback",candidate.feedback)||!section("frequency",candidate.frequency))return fail();
    for(unsigned i=0;i<4;++i)if(!section("gain"+std::to_string(i),candidate.gain[i]))return fail();
    if(version==2) {
        if(!section("analogResonance",candidate.analogResonance)||!section("analogWarp",candidate.analogWarp)||
           !section("exponential",candidate.exponential))return fail();
        candidate.hasAnalog=true;
    }
    std::string extra;if(input>>extra||input.bad())return fail();
    output=candidate;if(error)error->clear();return true;
}
// Arithmetic shifts are expressed as floor division, including negatives.
inline int64_t filterFloor(int64_t value,int64_t divisor) {
    const auto q=value/divisor;return q-(value%divisor<0);
}
inline int32_t filterWord(int64_t accumulator) {
    return int32_t(std::clamp(filterFloor(accumulator,int64_t{1}<<24),int64_t{-8388608},int64_t{8388607}));
}
inline int32_t filterGain(const FilterTables& tables,FilterShape shape,int32_t resonance,bool cascade) {
    const unsigned which=shape==FilterShape::bandpass?(cascade?3:1):shape==FilterShape::notch?2:0;
    const auto coordinate=uint32_t(std::clamp(resonance,0,0x7fffff));
    const auto index=coordinate>>20;const int64_t fraction=coordinate&0xfffff;
    const auto& data=tables.gain[which];
    const auto interpolated=filterFloor(int64_t(data[index])*1048576+int64_t(data[index+1]-data[index])*fraction,1048576);
    return filterWord(2*interpolated*0x7fffff);
}
// Original native port of P:$A05-$A90 / $50238-$50248. Inputs are the live
// generator coordinates, not Hz/Q. Ordinary SR mode, cutoff <= 7935, nonnegative
// signed-word resonance/gain. Accumulator fractions persist until transfers.
inline std::array<int32_t,5> filterSection(const FilterTables& tables,unsigned cutoff,
    int32_t resonance,int32_t gain,FilterShape shape) {
    cutoff=std::min(cutoff,7935u);resonance=std::clamp(resonance,0,0x7fffff);gain=std::clamp(gain,0,0x7fffff);
    const unsigned column=cutoff>>8,r=unsigned(resonance)>>12,row=(r>>3)&0xfe0;
    const int64_t fraction=(cutoff&255u)<<15,resFraction=(r&255u)<<15;
    const unsigned base=row+column;
    int64_t a=int64_t(tables.feedback[base])*(int64_t{1}<<24)+2*fraction*(tables.feedback[base+1]-tables.feedback[base]);
    const int64_t next=int64_t(tables.feedback[base+32])*(int64_t{1}<<24)+2*fraction*(tables.feedback[base+33]-tables.feedback[base+32]);
    a+=2*resFraction*filterWord(next-a);a=-a;
    std::array<int32_t,5> c{};c[4]=filterWord(a);
    const auto curve=filterWord(int64_t(tables.frequency[column])*(int64_t{1}<<24)+
        2*fraction*(tables.frequency[column+1]-tables.frequency[column]));
    int64_t b=(int64_t{0x400000}<<24)-a;
    if(shape==FilterShape::notch) {
        const int32_t wide=filterWord(b);b=filterFloor(b,2);
        a=2*int64_t(curve)*wide;c[3]=filterWord(a);a=-a;
        c[1]=filterWord(2*int64_t(gain)*filterWord(a));
        c[0]=c[2]=filterWord(2*int64_t(gain)*filterWord(b));
    } else if(shape==FilterShape::bandpass) {
        c[3]=filterWord(2*int64_t(curve)*filterWord(b));
        a=a*2+(int64_t{0x800000}<<24);
        a=2*int64_t(gain)*filterWord(a)*16;
        c[0]=filterWord(a);c[1]=0;c[2]=filterWord(-a);
    } else {
        const int32_t wide=filterWord(b);a=filterFloor(a,2);
        b=2*int64_t(curve)*wide;c[3]=filterWord(b);b=filterFloor(b,2);
        if(shape==FilterShape::lowpass){a+=b;b=(int64_t{0x200000}<<24)-a;}
        else {a-=b;b=-(int64_t{0x200000}<<24)+a;}
        b=2*int64_t(gain)*filterWord(b);c[1]=filterWord(b);b=filterFloor(b,2);
        if(shape==FilterShape::highpass)b=-b;
        c[0]=c[2]=filterWord(b);
    }
    return c;
}
inline unsigned filterCutoff(int32_t rawQ23,int32_t rateOffset) {
    const auto input=std::clamp(int64_t(rawQ23)+filterFloor(4*int64_t(0x44a000)*rateOffset,int64_t{1}<<24),int64_t{0},int64_t{0x7fffff});
    return unsigned(256+filterFloor(input*0x1e00,8388608));
}
inline std::array<int32_t,10> filterCoefficients(const FilterTables& tables,unsigned cutoff,
    int32_t resonance,FilterShape shape,bool cascade) {
    const auto gain=filterGain(tables,shape,resonance,cascade);
    const auto effective=cascade?filterWord(2*int64_t(resonance)*0x500000):resonance;
    const auto c=filterSection(tables,cutoff,effective,cascade?(shape==FilterShape::bandpass?0x080000:0x7fffff):gain,shape);
    std::array<int32_t,10> result{};
    for(unsigned i=0;i<5;++i)result[i]=c[i];
    if(cascade){
        for(unsigned i=0;i<3;++i)result[i]=filterWord(2*int64_t(c[i])*gain);
        for(unsigned i=0;i<5;++i)result[i+5]=c[i];
    } else result[5]=4194304; // exact identity second section
    return result;
}
} // namespace virion::ti2
