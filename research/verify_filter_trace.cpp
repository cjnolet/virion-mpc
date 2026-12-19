#include "virion/ti2_filter.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
static int32_t signedWord(unsigned word){return word&0x800000?int(word)-0x1000000:int(word);}
int main(int argc,char** argv) {
    if(argc!=2 && argc!=6 && argc!=7)return 2;
    std::array<int32_t,10> coefficients{};
    if(argc>=6) {
        std::ifstream resource(argv[2]);virion::ti2::FilterTables tables;
        if(!virion::ti2::loadFilterTables(resource,tables))return 2;
        const auto cut=std::stoi(argv[3]),res=std::stoi(argv[4]),mode=std::stoi(argv[5]);
        if(cut<0||cut>127||res<0||res>127||mode<0||mode>3)return 2;
        coefficients=virion::ti2::filterCoefficients(tables,virion::ti2::filterCutoff(cut*65536,argc==7?std::stoi(argv[6]):-26908),res*65536,
            virion::ti2::FilterShape(mode),true);
    }
    std::ifstream rows(argv[1]);std::string header;std::getline(rows,header);
    unsigned sr=0,blocks=0,samples=0,word=0;
    while(rows>>std::hex>>sr) {
        if((sr&0x324c00)!=0x800)return 1;
        virion::ti2::Cascade native;
        for(auto& c:native.c){if(!(rows>>word))return 2;c=signedWord(word);}
        if(argc>=6 && native.c!=coefficients){
            std::cerr<<"Live coefficient assignment mismatch at block "<<blocks<<'\n';
            for(unsigned i=0;i<10;++i)std::cerr<<i<<' '<<native.c[i]<<' '<<coefficients[i]<<'\n';
            return 1;
        }
        for(auto* history:{&native.hx,&native.hz,&native.hy})for(auto& h:*history){if(!(rows>>word))return 2;h=signedWord(word);}
        unsigned count=0;if(!(rows>>count)||count<1||count>512)return 2;
        std::vector<int32_t> expected(count);for(auto& value:expected){if(!(rows>>word))return 2;value=native.step(signedWord(word));}
        for(auto value:expected){if(!(rows>>word)||value!=signedWord(word)){std::cerr<<"Live sample mismatch\n";return 1;}}
        for(auto* history:{&native.hx,&native.hz,&native.hy})for(auto value:*history)
            if(!(rows>>word)||value!=signedWord(word)){std::cerr<<"Live history mismatch\n";return 1;}
        ++blocks;samples+=count;
    }
    if(!rows.eof()||blocks!=128)return 2;
    std::cout<<"PASS: "<<samples<<" live cascade samples and all six histories across "<<blocks<<" firmware blocks\n";
}
