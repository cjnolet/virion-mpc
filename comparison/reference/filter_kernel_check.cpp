#include "virion/ti2_kernels.hpp"
#include "dsp56kEmu/dsp.h"
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
using namespace dsp56k;
static uint32_t word(int32_t x){return uint32_t(x)&0xffffff;}
static int32_t signedWord(uint32_t x){return x&0x800000?int32_t(x)-0x1000000:int32_t(x);}
int main(int argc,char**argv){
 if(argc!=2){std::cerr<<"Usage: ti2-filter-kernel-check internal.words\n";return 2;}
 DefaultMemoryValidator validator; Peripherals56362 px; Peripherals56367 py;
 Memory memory(validator,0x1000,0x1000,0x20000); DSP dsp(memory,&px,&py);
 std::ifstream f(argv[1]); uint32_t w; size_t address=0;
 while(f>>std::hex>>w){if(address>=0xad9 && address<=0xae6)memory.set(MemArea_P,uint32_t(address),w);++address;}
 if(address<=0xae6)throw std::runtime_error("Missing program words");
 memory.set(MemArea_P,0xae7,0x0c0ae8); // synthetic terminating branch, outside tested kernel
 auto wr=[&](EReg reg,uint32_t value){if(!dsp.writeReg(reg,TReg24(value)))throw std::runtime_error("register write failed");};
 std::mt19937 random(15); auto r24=[&](){return signedWord(random()&0xffffff);};
 size_t samples=0;
 for(int test=0;test<1012;++test){
  virion::ti2::Cascade native;
  if(test<12){
   // Exact signed ties (odd and even), adjacent values, and +/- saturation.
   native.c[0]=test<10?2097152:8388607;
   native.c[5]=4194304;
  }else{
   for(auto&v:native.c)v=r24();
   for(auto* h:{&native.hx,&native.hz,&native.hy})for(auto&v:*h)v=r24();
  }
  wr(Reg_SR,0x800); // S1 only; S0=RM=SA=0, interrupts disabled by no sources
  for(int i=0;i<8;++i)wr(EReg(Reg_M0+i),0xffffff);
  wr(Reg_M0,9);wr(Reg_M4,1);wr(Reg_M5,1);wr(Reg_M6,1);
  wr(Reg_R0,0x101);wr(Reg_R1,0x500);wr(Reg_R2,0x401);
  wr(Reg_R4,0x200);wr(Reg_R5,0x202);wr(Reg_R6,0x204);
  for(int i=0;i<10;++i)memory.set(MemArea_X,0x100+i,word(native.c[i]));
  for(int i=0;i<2;++i){memory.set(MemArea_Y,0x200+i,word(native.hx[i]));memory.set(MemArea_Y,0x202+i,word(native.hz[i]));memory.set(MemArea_Y,0x204+i,word(native.hy[i]));}
  std::array<int32_t,8> input{};
  for(auto&v:input)v=test<10?(test-5):test==10?8388607:test==11?-8388608:r24();
  for(int i=0;i<8;++i)memory.set(MemArea_Y,0x400+i,word(input[i]));
  memory.set(MemArea_Y,0x408,0);
  wr(Reg_X0,word(native.c[0]));wr(Reg_Y1,word(input[0]));
  for(int i=0;i<8;++i){
   const int32_t expected=native.step(input[i]);
   dsp.setPC(0xad9);
   for(int instruction=0;instruction<14;++instruction)dsp.execInterpreter();
   auto actual=signedWord(memory.get(MemArea_X,0x500+i));
   if(actual!=expected){std::cerr<<"output mismatch test="<<test<<" sample="<<i<<" expected="<<expected<<" actual="<<actual<<" PC="<<std::hex<<dsp.getPC().var<<"\n";return 1;}
   auto state=dsp.readRegs();
   const std::array<std::array<int32_t,2>,3> histories{native.hx,native.hz,native.hy};
   for(int ring=0;ring<3;++ring){auto pointer=state.r[4+ring].var;auto other=pointer^1;
    if(signedWord(memory.get(MemArea_Y,pointer))!=histories[ring][0] || signedWord(memory.get(MemArea_Y,other))!=histories[ring][1])throw std::runtime_error("parallel history order mismatch");
   }
   ++samples;
  }
 }
 std::cout<<"PASS actual pinned-core "<<"interpreter"<<": "<<samples<<" samples, 1012 coefficient/state cases; positive/negative ties and saturation, all outputs and all ring cells matched. S1=1 S0=0 RM=0 SA=0.\n";
}
