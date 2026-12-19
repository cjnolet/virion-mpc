#include "virion/ti2_envelope_tables.hpp"
#include <fstream>
#include <iostream>

int main(int argc,char** argv) {
    if(argc!=3 && argc!=4){std::cerr<<"Usage: verify-envelope-controls private-tables runtime-vectors.tsv [rate-scale-word]\n";return 2;}
    std::ifstream resource(argv[1]);virion::ti2::EnvelopeTables tables;std::string error;
    if(!virion::ti2::loadEnvelopeTables(resource,tables,&error)){std::cerr<<error<<'\n';return 1;}
    std::ifstream vectors(argv[2]);
    if(!vectors){std::cerr<<"Missing runtime vectors\n";return 1;}
    unsigned raw=0,count=0;int expectedAttack=0,expectedFall=0,expectedSustain=0;
    const auto rateScale=argc==4?static_cast<int>(std::stoul(argv[3],nullptr,0)):0x3e8000;
    if(rateScale<0||rateScale>0x7fffff){std::cerr<<"Invalid rate-scale word\n";return 2;}
    while(vectors>>raw>>expectedAttack>>expectedFall>>expectedSustain) {
        if(raw!=count||raw>127){std::cerr<<"Out-of-order runtime vectors\n";return 1;}
        // Captured directly from the running firmware's X:$0484B5.
        const int attack=virion::ti2::attackCoefficient(tables,raw,rateScale);
        const int fall=virion::ti2::fallingCoefficient(tables,raw,rateScale);
        const int sustain=virion::ti2::sustainTarget(tables,raw);
        if(attack!=expectedAttack||fall!=expectedFall||sustain!=expectedSustain) {
            std::cerr<<"Mismatch raw="<<raw<<" attack "<<attack<<'/'<<expectedAttack
                     <<" falling "<<fall<<'/'<<expectedFall<<" sustain "<<sustain<<'/'<<expectedSustain<<'\n';return 1;
        }
        ++count;
    }
    if(!vectors.eof()||count!=128){std::cerr<<"Expected 128 complete runtime vectors\n";return 1;}
    std::cout<<"PASS: 384 native control conversions exactly match 128-setting TI2 runtime sweeps, rate scale "<<rateScale<<'\n';
}
