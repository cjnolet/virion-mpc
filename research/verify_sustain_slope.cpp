#include "virion/ti2_envelope_tables.hpp"
#include <fstream>
#include <iostream>
int main(int argc,char** argv){
    if(argc!=4){std::cerr<<"Usage: verify-sustain-slope private-tables runtime.tsv rate-scale\n";return 2;}
    std::ifstream resource(argv[1]),rows(argv[2]);virion::ti2::EnvelopeTables tables;std::string error;
    if(!virion::ti2::loadEnvelopeTables(resource,tables,&error)||!tables.hasSustainSlope||!rows)return 2;
    const auto scale=static_cast<int>(std::stoul(argv[3],nullptr,0));
    if(scale<0||scale>0x7fffff)return 2;
    unsigned raw,count=0;int coefficient,target;
    while(rows>>raw>>coefficient>>target){
        if(raw!=count||raw>127||virion::ti2::sustainSlopeCoefficient(tables,raw,scale)!=coefficient||
           (raw>64?0x7f0000:0x100)!=target){std::cerr<<"Mismatch raw="<<raw<<'\n';return 1;}
        ++count;
    }
    if(!rows.eof()||count!=128)return 1;
    std::cout<<"PASS: 128 sustain slope coefficients and targets match TI2 runtime\n";
}
