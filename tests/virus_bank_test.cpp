#include "virion/virus_bank.hpp"
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

namespace {
void check(bool valid,const char* message){if(!valid){std::cerr<<message<<'\n';std::exit(1);}}
std::vector<std::uint8_t> dump(const virion::VirusPreset& preset){
    std::vector<std::uint8_t> data{0xf0,0,0x20,0x33,1,0x10,0x10,1,0};
    const auto checksum=[&]{unsigned sum=0;for(std::size_t i=5;i<data.size();++i)sum+=data[i];return static_cast<std::uint8_t>(sum&127);};
    data.insert(data.end(),preset.parameters.begin(),preset.parameters.begin()+256);data.push_back(checksum());
    data.insert(data.end(),preset.parameters.begin()+256,preset.parameters.end());data.push_back(checksum());data.push_back(0xf7);return data;
}
void vlq(std::string& out,std::size_t value){std::array<unsigned char,4> bytes{};std::size_t count=1;bytes[3]=static_cast<unsigned char>(value&127);while((value>>=7)!=0){bytes[3-count++]=static_cast<unsigned char>((value&127)|128);}for(std::size_t i=4-count;i<4;++i)out.push_back(static_cast<char>(bytes[i]));}
void big(std::string& out,std::size_t value,unsigned bytes){while(bytes--)out.push_back(static_cast<char>((value>>(bytes*8))&255));}
std::string midi(const std::vector<std::uint8_t>& sysex,bool split){
    std::string track;
    const auto packet=[&](unsigned status,std::size_t begin,std::size_t end){track.push_back(0);track.push_back(static_cast<char>(status));vlq(track,end-begin);track.append(reinterpret_cast<const char*>(sysex.data()+begin),end-begin);};
    if(split){packet(0xf0,1,266);packet(0xf7,266,sysex.size());}else packet(0xf0,1,sysex.size());
    track.append("\0\x90\x3c\x64\0\x40\x64\0\xff\x2f\0",11);
    std::string file="MThd";big(file,6,4);big(file,0,2);big(file,1,2);big(file,96,2);file+="MTrk";big(file,track.size(),4);file+=track;return file;
}
}
int main(){
    std::vector<virion::VirusPreset> result;
    for(unsigned bank=1;bank<=2;++bank){std::ifstream input("presets/ti-edm/EDM-Soundbank-"+std::to_string(bank)+".mid",std::ios::binary);std::string error;
        check(virion::loadVirusBank(input,result,&error),error.c_str());check(result.size()==128,"All factory patches parsed");
        for(unsigned i=0;i<128;++i)check(result[i].program==i&&!result[i].name.empty(),"Factory program numbers/names preserved");
    }
    const auto bytes=dump(result[0]);
    for(bool split:{false,true}){std::istringstream input(midi(bytes,split));check(virion::loadVirusBank(input,result)&&result.size()==1,"SMF SysEx split/complete and running status");}
    const auto before=result[0].parameters;
    for(std::size_t size=0;size<bytes.size();++size){std::istringstream input(std::string(reinterpret_cast<const char*>(bytes.data()),size));check(!virion::loadVirusBank(input,result)&&result[0].parameters==before,"Truncated dumps fail atomically");}
    for(auto index:{0U,6U,20U,265U,300U,522U,523U}){auto changed=bytes;changed[index]^=1;std::istringstream input(std::string(reinterpret_cast<const char*>(changed.data()),changed.size()));check(!virion::loadVirusBank(input,result),"Malformed framing/checksums rejected");}
    check(result[0].parameter(0x6e,30)==result[0].parameters[286],"Extended parameter addressing");
    std::cout<<"PASS: all 256 factory presets, MIDI running status/split SysEx, both checksums and atomic malformed-input rejection\n";
}
