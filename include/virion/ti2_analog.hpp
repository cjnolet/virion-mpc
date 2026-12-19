#pragma once
#include "ti2_filter.hpp"
namespace virion::ti2 {
// Firmware's two-word audio dither recurrence. This is synth noise, not a
// cryptographic generator. The native initial phase is deterministic.
struct AnalogDither {
 int32_t first=0x12345,second=0x23456;
 static int32_t wrap(int64_t value){const auto bits=uint32_t(value)&0xffffffu;return bits&0x800000u?int32_t(bits)-0x1000000:int32_t(bits);}
 int32_t next(){const int64_t sum=int64_t(first)+second;const auto following=sum+filterFloor(second,2);
  first=wrap(sum);second=wrap(following);return int32_t(filterFloor(sum,16384));}
};
struct AnalogCoefficients {
 int32_t g=0,retain=0x7fffff,input=0,feedback=0,coupling=0,drive=256,onePoleGain=0x7fffff;
};
// Keep fractions until the same transfers as the identified setters.
inline int64_t analogExpLookup(const FilterTables& t,int64_t value,int bias) {
 const auto exponent=filterFloor(value,int64_t{1}<<24);
 const auto fraction=uint32_t(value)&0xffffffu,index=fraction>>18;
 const int64_t blend=int64_t(fraction&0x3ffffu)*64;
 int64_t result=int64_t(t.exponential[index])*(int64_t{1}<<24)+blend*(t.exponential[index+1]-t.exponential[index]);
 const int shift=bias-int(exponent);
 // Verified inputs keep shifts within 0..63; outlying controls saturate safely.
 if(shift>=63)return 0;
 if(shift<0)return int64_t{0x7fffff}<<24;
 return filterFloor(result,int64_t{1}<<shift);
}
inline int64_t analogExp(const FilterTables& t,int64_t value) {
 return analogExpLookup(t,filterFloor((int64_t{0x2aaaab}<<24)+2*int64_t(0x555555)*filterWord(value),262144),31);
}
inline AnalogCoefficients analogCoefficients(const FilterTables& t,unsigned cutoff,int32_t resonance,unsigned drive) {
 constexpr int64_t unit=int64_t{1}<<24;constexpr int32_t one=0x7fffff;
 cutoff=std::clamp(cutoff,256u,7935u);resonance=std::clamp(resonance,0,one);drive=std::min(drive,127u);
 const auto level=std::max(int64_t{0},int64_t(drive)*131072-0x800000);
 const auto amount=filterWord(int64_t{0x120000}*unit+2*level*0x60000);
 const auto shapingDrive=filterWord(analogExp(t,int64_t(one+amount-0x60000-0x3c0000)*unit));
 const auto coupling=filterWord(analogExp(t,int64_t(one-amount)*unit));
 const auto input=filterWord(analogExp(t,int64_t(one-0x3c0000+2*amount)*unit));
 const int32_t coordinate=(int32_t(cutoff)-256)*1024-0x28000;
 const auto limited=filterWord(std::min(int64_t(resonance)*unit,int64_t(one)*unit+2*int64_t(0x34b4b5)*(0x3c0000-coordinate)));
 const auto resIndex=unsigned(limited)>>19;const int64_t resBlend=int64_t(unsigned(limited)&0x7ffffu)*32;
 const auto feedback=filterWord(int64_t(t.analogResonance[resIndex])*unit+
   resBlend*(t.analogResonance[resIndex+1]-t.analogResonance[resIndex]));
 const int warpIndex=int(filterFloor(coordinate,524288));
 const int64_t warpBlend=int64_t(coordinate-warpIndex*524288)*32;
 const auto warped=filterWord(int64_t(coordinate+t.analogWarp[warpIndex+1])*unit+
   warpBlend*(t.analogWarp[warpIndex+2]-t.analogWarp[warpIndex+1]));
 int64_t value=int64_t{0x2aaaab}*unit+2*int64_t(0x555555)*warped;
 if(value>=int64_t{0x800000}*unit || value< -int64_t{0x800000}*unit)value=int64_t(one)*unit;
 const auto g=filterWord(analogExpLookup(t,filterFloor(value,524288),15));
 return {g,one-g,filterWord(2*int64_t(g)*input),filterWord(2*int64_t(g)*feedback),
   filterWord(2*int64_t(g)*coupling),shapingDrive,filterWord(2*int64_t(coupling)*0x5a7efa)};
}
// Original native port of the two substeps at P:$50088-$500BF. Controls and
// ingress scaling are separate from this checked signed-word recurrence.
struct AnalogState {
 std::array<int32_t,5> value{}; // previous input, pre-shaper stage 1, stages 2/3/4
 int32_t substep(int32_t input,int32_t feedback,const AnalogCoefficients& c,unsigned poles){
  value[1]=filterWord(2*(int64_t(c.input)*input-int64_t(c.feedback)*feedback+int64_t(c.retain)*value[1]));
  const auto x=filterWord(2*int64_t(c.drive)*value[1]*32768);
  const auto magnitude=x<0?-int64_t(x):int64_t(x);
  const auto shaped=filterWord(2*int64_t(x)*(int64_t{1}<<24)-2*int64_t(x)*magnitude);
  value[2]=filterWord(2*(int64_t(c.retain)*value[2]+int64_t(c.coupling)*shaped));
  value[3]=filterWord(2*(int64_t(c.retain)*value[3]+int64_t(c.g)*value[2]));
  value[4]=filterWord(2*(int64_t(c.retain)*feedback+int64_t(c.g)*value[3]));
  return poles==1?shaped:value[std::clamp(poles,2u,4u)];
 }
 int32_t step(int32_t input,const AnalogCoefficients& c,unsigned poles,int32_t initialFeedback){
  const auto midpoint=int32_t(filterFloor(int64_t(input)+value[0],2));
  substep(midpoint,initialFeedback,c,poles);
  const auto result=substep(input,value[4],c,poles);value[0]=input;return result;
 }
 int32_t step(int32_t input,const AnalogCoefficients& c,unsigned poles){return step(input,c,poles,value[4]);}
};
}
