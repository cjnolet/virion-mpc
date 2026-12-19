// Optional research-only memory snapshots. Never linked to the native engine.
// Requires the documented temporary accessor in the pinned private reference.
#include "virusLib/device.h"
#include "dsp56kEmu/dsp.h"
#include "virion/virus_sysex.hpp"
#include <atomic>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>

#ifndef VIRION_TRACE_RATE
#define VIRION_TRACE_RATE 48000
#endif

int main(int argc,char** argv) {
    try {
        if(argc!=4 && argc<6) throw std::runtime_error("Usage: ti2-memory-trace firmware.bin patch.syx output-prefix [offset value|sweep [addresses...]]");
        synthLib::DeviceCreateParams params;params.romName=argv[1];
        std::ifstream firmware(argv[1],std::ios::binary);
        if(!firmware)throw std::runtime_error("Cannot read firmware");
        params.romData.assign(std::istreambuf_iterator<char>(firmware),{});
        constexpr unsigned traceRate=VIRION_TRACE_RATE;
        params.hostSamplerate=params.preferredSamplerate=traceRate;
        params.customData=static_cast<uint32_t>(virusLib::DeviceModel::TI2);
        std::ifstream input(argv[2],std::ios::binary);std::vector<uint8_t> sysex{std::istreambuf_iterator<char>(input),{}};
        virion::VirusSingle patch;std::string error;
        if(!virion::decodeVirusSingle(sysex,patch,&error))throw std::runtime_error(error);
        std::vector<uint8_t> staged;patch.bank=0;patch.program=0x40;
        if(!virion::encodeVirusSingle(patch,staged,&error))throw std::runtime_error(error);
        virusLib::Device device(params,false);device.setNonRealtime(true);
        if(!device.setSamplerate(traceRate))throw std::runtime_error("Sample-rate initialization failed");
        std::array<float,256> left{},right{},zero{};
        synthLib::TAudioInputs in{};in.fill(zero.data());synthLib::TAudioOutputs out{};out[0]=left.data();out[1]=right.data();
        std::vector<synthLib::SMidiEvent> events,response;
        const auto render=[&](unsigned frames) {
            for(unsigned f=0;f<frames;) {
                const auto count=std::min(256U,frames-f);response.clear();device.process(in,out,count,events,response);events.clear();f+=count;
            }
        };
        const auto prefix=std::filesystem::path(argv[3]);
        if(!prefix.parent_path().empty())std::filesystem::create_directories(prefix.parent_path());
        const auto snapshot=[&](const std::string& label) {
            auto& dsp=device.virionResearchDsp();auto& memory=dsp.getMemory();
            const auto size=memory.size(dsp56k::MemArea_X);
            std::vector<uint32_t> x(size),y(size),program(memory.size(dsp56k::MemArea_P));
            uint64_t instruction=0;uint32_t pc=0,sr=0;std::atomic<bool> done{false};
            dsp.runOnDspThread([&] {
                instruction=dsp.getDSP().getInstructionCounter();pc=dsp.getDSP().getPC().var;sr=dsp.getDSP().getSR().var;
                for(uint32_t i=0;i<size;++i) {x[i]=memory.get(dsp56k::MemArea_X,i);y[i]=memory.get(dsp56k::MemArea_Y,i);}
                for(uint32_t i=0;i<program.size();++i)program[i]=memory.get(dsp56k::MemArea_P,i);
                done.store(true,std::memory_order_release);
            });
            unsigned pump=0;
            while(!done.load(std::memory_order_acquire) && pump<1024) {render(256);++pump;}
            if(!done.load())throw std::runtime_error("DSP snapshot callback timed out");
            for(unsigned area=0;area<3;++area) {
                const auto& words=area==0?x:area==1?y:program;
                std::ofstream output(prefix.string()+"-"+label+(area==0?"-x.bin":area==1?"-y.bin":"-p.bin"),std::ios::binary);
                // Explicit LE u32 storage of 24-bit DSP words.
                for(auto word:words)for(unsigned byte=0;byte<4;++byte)output.put(static_cast<char>((word>>(byte*8))&255));
                output.close();if(!output)throw std::runtime_error("Snapshot write failed");
            }
            std::ofstream metadata(prefix.string()+"-"+label+".json");
            metadata<<"{\"model\":\"TI2\",\"rate\":"<<traceRate<<",\"pc\":"<<pc<<",\"sr_at_callback_boundary\":"<<sr<<",\"instructions\":"<<instruction
                    <<",\"words_per_area\":"<<size<<",\"callback_pump_blocks\":"<<pump
                    <<",\"timing_scope\":\"DSP-thread-safe snapshot; sample-exact cross-run alignment not established\"}\n";
            std::cout<<"SNAPSHOT "<<label<<" words="<<size<<" PC="<<std::hex<<pc<<std::dec<<" instructions="<<instruction<<'\n';
        };
        render(48000);synthLib::SMidiEvent load(synthLib::MidiEventSource::Host);load.sysex.assign(staged.begin(),staged.end());events.push_back(load);render(48000);
        if(argc>=6) {
            const int offset=std::stoi(argv[4]);
            if(offset<0||offset>511)throw std::runtime_error("Invalid parameter offset");
            constexpr uint8_t pages[]{0x70,0x71,0x6e,0x6f};
            const auto change=[&](unsigned value) {
                synthLib::SMidiEvent event(synthLib::MidiEventSource::Host);
                event.sysex={0xf0,0,0x20,0x33,1,0x10,pages[offset/128],0x40,static_cast<uint8_t>(offset%128),static_cast<uint8_t>(value),0xf7};
                events.push_back(event);
            };
            if(std::string(argv[5])=="sweep") {
                std::vector<uint32_t> addresses;
                for(int i=6;i<argc;++i)addresses.push_back(static_cast<uint32_t>(std::stoul(argv[i],nullptr,0)));
                if(addresses.empty()||addresses.size()>64)throw std::runtime_error("Supply 1-64 watched word addresses");
                auto& dsp=device.virionResearchDsp();auto& memory=dsp.getMemory();
                for(auto address:addresses)if(address>=memory.size(dsp56k::MemArea_X))throw std::runtime_error("Watched word outside memory");
                std::ofstream output(prefix.string()+"-sweep.json");
                output<<"{\"model\":\"TI2\",\"rate\":"<<traceRate<<",\"parameter_offset\":"<<offset<<",\"observations\":[";
                for(unsigned value=0;value<128;++value) {
                    change(value);render(4096);
                    std::vector<uint32_t> words(addresses.size());std::atomic<bool> done{false};
                    dsp.runOnDspThread([&] {
                        for(size_t i=0;i<words.size();++i)words[i]=memory.get(dsp56k::MemArea_X,addresses[i]);
                        done.store(true,std::memory_order_release);
                    });
                    unsigned pump=0;while(!done.load(std::memory_order_acquire)&&pump<1024){render(256);++pump;}
                    if(!done.load())throw std::runtime_error("Sweep snapshot timed out");
                    if(value)output<<',';output<<"{\"raw\":"<<value<<",\"words\":{";
                    for(size_t i=0;i<words.size();++i){if(i)output<<',';output<<'\"'<<addresses[i]<<"\":"<<words[i];}
                    output<<"}}";
                }
                output<<"]}\n";output.close();if(!output)throw std::runtime_error("Sweep write failed");
                std::cout<<"SWEPT 128 settings parameter="<<offset<<'\n';return 0;
            }
            const int value=std::stoi(argv[5]);
            if(value<0||value>127)throw std::runtime_error("Invalid parameter value");
            change(static_cast<unsigned>(value));render(48000);
        }
        snapshot("idle");events.emplace_back(synthLib::MidiEventSource::Host,0x90,69,100);render(4800);snapshot("held");
        return 0;
    } catch(const std::exception& error) {std::cerr<<error.what()<<'\n';return 1;}
}
