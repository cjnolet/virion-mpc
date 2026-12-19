#include "virion/ti2_kernels.hpp"
#include <fstream>
#include <iostream>
#include <string>
static int signedWord(unsigned value){return value&0x800000?int(value)-0x1000000:int(value);}
int main(int argc,char** argv) {
    if(argc!=2){std::cerr<<"Usage: verify-envelope-trace private-entries.tsv\n";return 2;}
    std::ifstream rows(argv[1]);std::string header;std::getline(rows,header);
    if(header!="sr pointer coefficient target shift high low post_high post_low post_pointer batch_frames")return 2;
    unsigned sr,pointer,coefficient,target,shift,high,low,postHigh,postLow,postPointer,batch,count=0;
    while(rows>>std::hex>>sr>>pointer>>coefficient>>target>>shift>>high>>low>>postHigh>>postLow>>postPointer>>batch) {
        if((sr&0x124c00)||target>0x7fffff||high>0x7fffff||low>0xffffff||shift>7||batch!=(4u<<shift)){
            std::cerr<<"Unsupported live mode or batch\n";return 1;
        }
        virion::ti2::EnvelopeState state{(std::int64_t(high)<<24)|low,pointer};
        virion::ti2::stepEnvelope(state,signedWord(coefficient),int(target),shift);
        if(state.level48!=((std::int64_t(postHigh)<<24)|postLow)||state.stage!=postPointer){
            std::cerr<<"Live envelope mismatch at row "<<count<<'\n';return 1;
        }
        ++count;
    }
    if(!rows.eof()||count!=128){std::cerr<<"Expected 128 complete live entries\n";return 1;}
    std::cout<<"PASS: 128 live interpreter envelope entries match native state and stage; batch = 4 << shift\n";
}
