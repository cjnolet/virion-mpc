#include "virion/ti2_kernels.hpp"
#include "dsp56kEmu/dsp.h"
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
using namespace dsp56k;
static uint32_t word(int64_t x){return uint32_t(x)&0xffffff;}
static int32_t signedWord(uint32_t x){return x&0x800000?int32_t(x)-0x1000000:int32_t(x);}
int main(int argc,char**argv){
 if(argc!=2){std::cerr<<"Usage: ti2-envelope-kernel-check internal.words\n";return 2;}
 DefaultMemoryValidator validator; Peripherals56362 px; Peripherals56367 py;
 Memory memory(validator,0x100000,0x100000,0x20000); DSP dsp(memory,&px,&py);
 std::ifstream f(argv[1]);uint32_t w;size_t address=0;
 while(f>>std::hex>>w){if((address>=0x1df&&address<=0x1e6)||(address>=0x29b&&address<=0x2e6))memory.set(MemArea_P,uint32_t(address),w);++address;}
 if(address<=0x2e6)throw std::runtime_error("Missing program words");
 memory.set(MemArea_P,0x2e6,0x0c02e7); // replace return with synthetic stopping branch; arithmetic unchanged
 auto wr=[&](EReg reg,uint32_t v){if(!dsp.writeReg(reg,TReg24(v)))throw std::runtime_error("register write failed");};
 std::mt19937 random(20);size_t samples=0,advances=0;
 for(int test=0;test<10032;++test){
  virion::ti2::EnvelopeState native; native.stage=0x74000;native.level48=(int64_t(random()&0x7fffff)<<24)|(random()&0xffffff);
  int32_t coefficient=signedWord(random()&0xffffff);int32_t target=random()&0x7fffff;unsigned shift=random()%8;
  if(test>=32 && test%2)coefficient=int32_t(random()%20001)-10000;
  if(test<32){const int32_t cs[]={0,1,19,8191999,-78,-500,-9190,-512000};coefficient=cs[test%8];target=(test/8)%2?0:0x7fffff;native.level48=(test/16)?((int64_t{0x7fffff}<<24)|0xffffff):0;shift=7;}
  wr(Reg_SR,0);for(int i=0;i<8;++i)wr(EReg(Reg_M0+i),0xffffff);
  memory.set(MemArea_X,0x50,word(native.level48>>24));memory.set(MemArea_Y,0x50,word(native.level48));
  memory.set(MemArea_X,0x51,native.stage);memory.set(MemArea_Y,0x4856b,shift);
  for(int i=0;i<24;++i){memory.set(MemArea_X,0x74000+i,word(coefficient));memory.set(MemArea_Y,0x74169+i,target);}
  for(int tick=0;tick<16;++tick){
   const auto oldStage=native.stage;const int32_t expected=virion::ti2::stepEnvelope(native,coefficient,target,shift);
   wr(Reg_R0,0x50);wr(Reg_N0,0);dsp.setPC(0x29b);
   unsigned count=0;
   while(dsp.getPC().var!=0x2e7&&count++<100){dsp.execInterpreter();}
   if(dsp.getPC().var!=0x2e7)throw std::runtime_error("Did not reach stop");
   const int64_t actual=(int64_t(memory.get(MemArea_X,0x50))<<24)|memory.get(MemArea_Y,0x50);
   const auto stage=memory.get(MemArea_X,0x51);TReg24 outputWord;dsp.readReg(Reg_A1,outputWord);const auto output=signedWord(outputWord.var);
   if(actual!=native.level48||stage!=native.stage||output!=expected){std::cerr<<"Mismatch test="<<test<<" tick="<<tick<<" coefficient="<<coefficient<<" target="<<target<<" shift="<<shift<<" expected level="<<native.level48<<" actual="<<actual<<" expected stage="<<native.stage<<" actual="<<stage<<" expected output="<<expected<<" actual="<<output<<"\n";return 1;}
   ++samples;if(native.stage!=oldStage)++advances;
  }
 }
 std::cout<<"PASS "<<"interpreter"<<" envelope: "<<samples<<" updates, "<<advances<<" stage advances. SR S0=S1=SA=SM=DM=0, ordinary external stages, shifts 0..7.\n";
}
