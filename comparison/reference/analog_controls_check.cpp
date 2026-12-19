#include "virion/ti2_analog.hpp"
#include "dsp56kEmu/dsp.h"
#include <fstream>
#include <iostream>
#include <random>
using namespace dsp56k;
int main(int argc,char** argv){
 if(argc!=3)return 2;std::ifstream resource(argv[1]),program(argv[2]);virion::ti2::FilterTables t;
 if(!virion::ti2::loadFilterTables(resource,t)||!t.hasAnalog||!program)return 2;
 DefaultMemoryValidator validator;Peripherals56362 px;Peripherals56367 py;Memory memory(validator,0x100000,0x100000,0x20000);DSP dsp(memory,&px,&py);
 unsigned addr,word;while(program>>std::hex>>addr>>word)memory.set(MemArea_P,addr,word);
 const auto table=[&](unsigned address,const auto& values){for(unsigned i=0;i<values.size();++i)memory.set(MemArea_Y,address+i,unsigned(values[i])&0xffffff);};
 table(0x5a7e2,t.analogResonance);table(0x5a7fa,t.analogWarp);table(0x5ba8a,t.exponential);
 const auto wr=[&](EReg reg,unsigned value){dsp.writeReg(reg,TReg24(value));};
 std::mt19937 random(529);unsigned count=0;
 for(unsigned test=0;test<32768;++test){
  unsigned cutoff=256+random()%7680,resonance=random()&0x7fffff,drive=random()%128;
  if(test<128){cutoff=4069;resonance=test<<16;drive=64;}
  if(test>=128&&test<256){cutoff=4069;resonance=0x400000;drive=test-128;}
  wr(Reg_SR,0);for(unsigned i=0;i<8;++i)wr(EReg(Reg_M0+i),0xffffff);
  wr(Reg_R4,0x74000);wr(Reg_R6,0x60000);
  memory.set(MemArea_Y,0x74026,drive<<16);memory.set(MemArea_Y,0x17,0x7fffff);
  memory.set(MemArea_Y,0x46ac9,cutoff);memory.set(MemArea_Y,0x46acb,resonance);dsp.setPC(0x50001);
  unsigned steps=0;while(dsp.getPC().var!=0x50073&&++steps<1000)dsp.execInterpreter();
  if(dsp.getPC().var!=0x50073){std::cerr<<"Unexpected analog generator path\n";return 1;}
  const auto c=virion::ti2::analogCoefficients(t,cutoff,int(resonance),drive);
  const int32_t values[]{c.g,c.retain,c.input,c.feedback,c.coupling,c.drive,c.onePoleGain};
  TReg24 g,retain;dsp.readReg(Reg_Y0,g);dsp.readReg(Reg_Y1,retain);
  dsp.setPC(0x5018c);unsigned gainSteps=0;while(dsp.getPC().var!=0x50192&&++gainSteps<10)dsp.execInterpreter();
  TReg24 postGain;dsp.readReg(Reg_A1,postGain);
  unsigned actual[]{unsigned(g.var),unsigned(retain.var),memory.get(MemArea_Y,0x3a),memory.get(MemArea_Y,0x3b),memory.get(MemArea_Y,0x3c),memory.get(MemArea_Y,0x3d),unsigned(postGain.var)};
  for(unsigned i=0;i<7;++i)if((unsigned(values[i])&0xffffff)!=actual[i]){
   std::cerr<<"Analog coefficient mismatch test="<<test<<" coefficient="<<i<<" cutoff="<<cutoff<<" resonance="<<resonance<<" drive="<<drive
    <<" native="<<std::hex<<(unsigned(values[i])&0xffffff)<<" firmware="<<actual[i]<<'\n';return 1;}
  ++count;
 }
 for(unsigned test=0;test<32768;++test){
  virion::ti2::AnalogDither native;
  native.first=virion::ti2::AnalogDither::wrap(random());native.second=virion::ti2::AnalogDither::wrap(random());
  memory.set(MemArea_Y,0x4a,unsigned(native.first)&0xffffff);memory.set(MemArea_Y,0x4b,unsigned(native.second)&0xffffff);
  memory.set(MemArea_Y,0x14,0);wr(Reg_R6,0x60000);wr(Reg_SR,0);dsp.setPC(0x50073);
  unsigned steps=0;while(dsp.getPC().var!=0x5007f && ++steps<40)dsp.execInterpreter();
  const auto noise=native.next();TReg24 actualNoise;dsp.readReg(Reg_A1,actualNoise);
  if(dsp.getPC().var!=0x5007f || (unsigned(noise)&0xffffff)!=unsigned(actualNoise.var) ||
   (unsigned(native.first)&0xffffff)!=memory.get(MemArea_Y,0x4a) || (unsigned(native.second)&0xffffff)!=memory.get(MemArea_Y,0x4b)){
   std::cerr<<"Analog dither mismatch\n";return 1;}
 }
 std::cout<<"PASS: 32768 audio dither cases and both persistent words\n";
 std::cout<<"PASS: "<<count<<" analog coefficient cases, "<<count*7<<" exact firmware/native words\n";
}
