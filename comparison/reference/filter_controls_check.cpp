#include "virion/ti2_filter.hpp"
#include "dsp56kEmu/dsp.h"
#include <fstream>
#include <iostream>
#include <random>
using namespace dsp56k;
int main(int argc,char** argv) {
    if(argc!=3){std::cerr<<"Usage: ti2-filter-controls-check private-tables private-program.words\n";return 2;}
    std::ifstream resource(argv[1]),program(argv[2]);virion::ti2::FilterTables tables;
    if(!virion::ti2::loadFilterTables(resource,tables)||!program)return 2;
    DefaultMemoryValidator validator;Peripherals56362 px;Peripherals56367 py;
    Memory memory(validator,0x100000,0x100000,0x20000);DSP dsp(memory,&px,&py);
    unsigned address,word;
    while(program>>std::hex>>address>>word)memory.set(MemArea_P,address,word);
    for(unsigned i=0;i<288;++i)memory.set(MemArea_Y,0x46b58+i,unsigned(tables.feedback[i])&0xffffff);
    for(unsigned i=0;i<32;++i)memory.set(MemArea_Y,0x46c78+i,unsigned(tables.frequency[i])&0xffffff);
    const auto wr=[&](EReg reg,unsigned value){dsp.writeReg(reg,TReg24(value));};
    constexpr unsigned modes[]{0xa58,0xa6b,0xa7f,0x50238};
    std::mt19937 random(411);unsigned checked=0;
    for(unsigned shape=0;shape<4;++shape)for(unsigned test=0;test<8192;++test) {
        unsigned cutoff=random()%7936,resonance=random()&0x7fffff,gain=random()&0x7fffff;
        if(test<128){cutoff=(test*63)%7936;resonance=test<<16;gain=0x7fffff;}
        wr(Reg_SR,0);for(unsigned i=0;i<8;++i)wr(EReg(Reg_M0+i),0xffffff);
        wr(Reg_R4,0x74000);wr(Reg_Y0,resonance);wr(Reg_Y1,cutoff);
        memory.set(MemArea_X,0x74000,modes[shape]);memory.set(MemArea_X,0x74001,0x800);
        memory.set(MemArea_Y,0x46acd,gain);dsp.setPC(0xa05);
        unsigned steps=0;while(dsp.getPC().var!=0x800&&++steps<300)dsp.execInterpreter();
        if(dsp.getPC().var!=0x800){std::cerr<<"Unexpected generator path\n";return 1;}
        const auto expected=virion::ti2::filterSection(tables,cutoff,int(resonance),int(gain),virion::ti2::FilterShape(shape));
        for(unsigned i=0;i<5;++i)if((unsigned(expected[i])&0xffffff)!=memory.get(MemArea_X,0xb30+i)) {
            std::cerr<<"Mismatch shape="<<shape<<" case="<<test<<" cutoff="<<cutoff<<" res="<<resonance<<" gain="<<gain<<" coefficient="<<i
                     <<" native="<<std::hex<<(unsigned(expected[i])&0xffffff)<<" firmware="<<memory.get(MemArea_X,0xb30+i)<<'\n';return 1;
        }
        ++checked;
    }
    std::cout<<"PASS: "<<checked<<" firmware/native coefficient cases, "<<checked*5<<" exact words across all four classic modes\n";
}
