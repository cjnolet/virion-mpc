// Optional black-box comparison of native scheduling with the upstream TI2
// reference scheduler using the user's local pattern data and bank.
#include "virusLib/device.h"
#include "virion/arpeggiator.hpp"
#include "virion/virus_bank.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <tuple>

namespace {
using Note=std::tuple<unsigned,bool,int,int>;
virion::ArpSettings settings(const virion::VirusPreset& p) {
    virion::ArpSettings s;
    s.mode=static_cast<virion::ArpMode>(p.parameters[129]);s.pattern=p.parameters[130];s.octaves=static_cast<std::uint8_t>((p.parameters[131]&3)+1);
    s.hold=p.parameters[132]!=0;s.noteLength=p.parameters[133];s.swing=p.parameters[134];s.clock=p.parameters[145];
    s.tempo=p.parameters[144]+63;s.tempoSync=false;s.userLength=static_cast<std::uint8_t>(std::min<unsigned>(p.parameters[383],31)+1);
    for(unsigned i=0;i<32;++i)s.steps[i]={p.parameters[384+3*i],p.parameters[385+3*i],(p.parameters[386+3*i]&1)!=0};
    return s;
}
bool scenario(const virusLib::Arpeggiator& source,const virion::ArpPatternLibrary& library,const virion::VirusPreset& patch,unsigned seconds,std::string label,bool dynamic=false) {
    auto reference=source;virion::Arpeggiator native;
    const auto config=settings(patch);
    if(!native.configure(config,&library)){std::cerr<<label<<": native config rejected\n";return false;}
    virusLib::ROMFile::TPreset raw{};std::copy(patch.parameters.begin(),patch.parameters.end(),raw.begin());
    std::array<const virusLib::ROMFile::TPreset*,16> singles{};singles[0]=&raw;
    std::vector<Note> expected,observed;
    std::vector<synthLib::SMidiEvent> input,output;
    struct Key{unsigned frame;bool on;int note;};
    const std::vector<Key> changes=dynamic?std::vector<Key>{{0,true,60},{1800,true,64},{8000,true,67},{17500,false,64},{21000,true,62},{27000,false,60},{31200,false,67},{34000,false,62},{39000,true,72},{41500,true,76},{58000,false,72},{59500,false,76}}:std::vector<Key>{{0,true,60},{0,true,64},{0,true,67}};
    std::size_t next=0;
    constexpr unsigned block=64,rate=48000;
    for(unsigned frame=0;frame<rate*seconds;frame+=block){
        const auto count=std::min(block,rate*seconds-frame);
        const auto firstChange=next;
        while(next<changes.size()&&changes[next].frame<frame+count){
            const auto& key=changes[next++];input.emplace_back(synthLib::MidiEventSource::Host,key.on?0x90:0x80,static_cast<std::uint8_t>(key.note),key.on?100:0,key.frame-frame);
        }
        output.clear();reference.process(singles,input,output,count,rate);input.clear();
        for(const auto& e:output)if((e.a&0xf0)==0x90||(e.a&0xf0)==0x80){
            const bool on=(e.a&0xf0)==0x90&&e.c>0;
            const unsigned due=frame+e.offset+e.lead;
            if(due<rate*seconds)expected.emplace_back(due,on,e.b,on?e.c:0);
        }
        auto change=firstChange;
        for(unsigned i=0;i<count;++i){
            while(change<next&&changes[change].frame==frame+i){const auto& key=changes[change++];if(key.on)native.noteOn(key.note,100);else native.noteOff(key.note);}
            native.tick(rate,120,[&](bool on,int note,int velocity){observed.emplace_back(frame+i,on,note,on?velocity:0);});
        }
    }
    std::sort(expected.begin(),expected.end());std::sort(observed.begin(),observed.end());
    if(expected.size()!=observed.size()){std::cerr<<label<<": event count "<<observed.size()<<" vs "<<expected.size()<<'\n';return false;}
    using Kind=std::tuple<bool,int,int>;
    std::map<Kind,std::vector<unsigned>> referenceTimes,nativeTimes;
    for(const auto& e:expected)referenceTimes[{std::get<1>(e),std::get<2>(e),std::get<3>(e)}].push_back(std::get<0>(e));
    for(const auto& e:observed)nativeTimes[{std::get<1>(e),std::get<2>(e),std::get<3>(e)}].push_back(std::get<0>(e));
    if(referenceTimes.size()!=nativeTimes.size()){std::cerr<<label<<": note/velocity kinds differ\n";return false;}
    for(const auto& entry:referenceTimes){
        const auto found=nativeTimes.find(entry.first);
        if(found==nativeTimes.end()||found->second.size()!=entry.second.size()){std::cerr<<label<<": note/velocity count differs kind="<<std::get<0>(entry.first)<<','<<std::get<1>(entry.first)<<','<<std::get<2>(entry.first)<<" native=";
            if(found!=nativeTimes.end())for(auto t:found->second)std::cerr<<t<<',';
            std::cerr<<" reference=";for(auto t:entry.second)std::cerr<<t<<',';std::cerr<<'\n';return false;}
        for(std::size_t i=0;i<entry.second.size();++i)if(std::abs(static_cast<long long>(entry.second[i])-found->second[i])>1){
            std::cerr<<label<<": note event timing native="<<found->second[i]<<" reference="<<entry.second[i]<<'\n';return false;
        }
    }
    return true;
}
}
int main(int argc,char** argv){
    if(argc!=4){std::cerr<<"Usage: ti2-arp-check firmware.bin patterns bank.mid\n";return 1;}
    std::ifstream patternFile(argv[2]);virion::ArpPatternLibrary library;std::string error;
    if(!virion::loadArpPatterns(patternFile,library,&error)){std::cerr<<error<<'\n';return 1;}
    std::ifstream bankFile(argv[3],std::ios::binary);std::vector<virion::VirusPreset> presets;
    if(!virion::loadVirusBank(bankFile,presets,&error)){std::cerr<<error<<'\n';return 1;}
    std::ifstream firmware(argv[1],std::ios::binary);synthLib::DeviceCreateParams params;
    params.romName=argv[1];params.romData.assign(std::istreambuf_iterator<char>(firmware),{});
    params.preferredSamplerate=params.hostSamplerate=48000;params.customData=static_cast<uint32_t>(virusLib::DeviceModel::TI2);
    virusLib::Device device(params,false);const auto& source=device.getArpeggiator();
    if(!source.isValid()){std::cerr<<"Reference patterns unavailable\n";return 1;}
    unsigned passed=0,failed=0;
    auto base=presets.front();base.parameters[129]=1;base.parameters[130]=1;base.parameters[131]=0;base.parameters[132]=0;base.parameters[133]=64;base.parameters[134]=0;base.parameters[144]=57;base.parameters[145]=4;
    const auto check=[&](const virion::VirusPreset& p,std::string label){if(scenario(source,library,p,8,label))++passed;else ++failed;};
    for(unsigned pattern=1;pattern<64;++pattern){auto p=base;p.parameters[130]=static_cast<std::uint8_t>(pattern);check(p,"pattern "+std::to_string(pattern));}
    for(unsigned mode:{1U,2U,3U,4U,5U,6U}){auto p=base;p.parameters[129]=static_cast<std::uint8_t>(mode);check(p,"mode "+std::to_string(mode));}
    for(unsigned clock=0;clock<18;++clock){auto p=base;p.parameters[145]=static_cast<std::uint8_t>(clock);check(p,"clock "+std::to_string(clock));}
    for(unsigned mode=1;mode<=6;++mode)for(unsigned hold=0;hold<2;++hold){
        auto p=base;p.parameters[129]=static_cast<std::uint8_t>(mode);p.parameters[132]=static_cast<std::uint8_t>(hold);
        const auto label="dynamic mode "+std::to_string(mode)+" hold "+std::to_string(hold);
        if(scenario(source,library,p,4,label,true))++passed;else ++failed;
    }
    for(const auto& p:presets)if(p.parameters[129]>0&&p.parameters[129]<=6)check(p,p.name);
    std::cout<<"ARP_COMPARISON passed="<<passed<<" failed="<<failed<<'\n';return failed?2:0;
}
