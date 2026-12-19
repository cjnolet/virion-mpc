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
        if(argc!=4 && argc!=5 && argc<6) throw std::runtime_error("Usage: ti2-memory-trace firmware.bin patch.syx output-prefix [filter-controls|filter-samples|filter-single-samples|envelope-entries|envelope-release-entries|offset value|sweep [addresses...]]");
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
        if(argc==5 && std::string(argv[4])=="analog-samples") {
            if(dsp56k::g_useJIT)throw std::runtime_error("Analog trace requires full interpreter build");
            events.emplace_back(synthLib::MidiEventSource::Host,0x90,69,100);render(4800);
            auto& wrapper=device.virionResearchDsp();auto& core=wrapper.getDSP();auto& memory=wrapper.getMemory();
            std::ofstream rows(prefix.string()+"-analog.tsv");rows<<"sr poles coefficients[6] state[5] feedback frames input[frames] output[frames] post_state[5]\n";
            unsigned captures=0;
            for(unsigned batch=0;batch<128 && captures<128;++batch){
                std::atomic<bool> done{false};bool unexpected=false;
                wrapper.runOnDspThread([&]{
                    for(unsigned i=0;i<50000 && captures<128;++i){
                        if(core.getPC().var==0x50086){
                            const auto state=core.readRegs();dsp56k::TReg24 g,retain,feedback;
                            core.readReg(dsp56k::Reg_Y0,g);core.readReg(dsp56k::Reg_Y1,retain);core.readReg(dsp56k::Reg_A1,feedback);
                            unsigned poles=0;constexpr unsigned stores[]{0x500b0,0x500b4,0x500b8,0x500bd};
                            for(unsigned j=0;j<4;++j)if(memory.get(dsp56k::MemArea_P,stores[j])==0x565a00)poles=j+1;
                            const unsigned frames=state.n[0].var;
                            if(!poles||!frames||frames>512){unexpected=true;break;}
                            rows<<std::hex<<state.sr.var<<' '<<poles<<' '<<g.var<<' '<<retain.var;
                            for(unsigned a:{0x3a,0x3b,0x3c,0x3d})rows<<' '<<memory.get(dsp56k::MemArea_Y,a);
                            for(unsigned a=0x10;a<=0x14;++a)rows<<' '<<memory.get(dsp56k::MemArea_Y,a);
                            rows<<' '<<feedback.var<<' '<<frames;
                            for(unsigned j=0;j<frames;++j)rows<<' '<<memory.get(dsp56k::MemArea_Y,state.r[6].var+j);
                            unsigned steps=0;do{core.execInterpreter();}while(core.getPC().var!=0x500c1 && ++steps<50000);
                            if(core.getPC().var!=0x500c1){unexpected=true;break;}
                            for(unsigned j=0;j<frames;++j)rows<<' '<<memory.get(dsp56k::MemArea_X,state.r[2].var+j);
                            for(unsigned a=0x10;a<=0x14;++a)rows<<' '<<memory.get(dsp56k::MemArea_Y,a);
                            rows<<'\n';++captures;
                        }
                        core.execInterpreter();
                    }
                    done.store(true,std::memory_order_release);
                });
                unsigned pump=0;while(!done.load(std::memory_order_acquire)&&pump++<1024)render(256);
                if(!done.load()||unexpected)throw std::runtime_error("Unexpected analog trace path");
            }
            rows.close();if(!rows||captures!=128)throw std::runtime_error("Incomplete analog trace");return 0;
        }
        if(argc==5 && (std::string(argv[4])=="filter-controls" || std::string(argv[4])=="filter-samples" || std::string(argv[4])=="filter-single-samples")) {
            if(dsp56k::g_useJIT)throw std::runtime_error("Filter entry capture requires full interpreter build");
            events.emplace_back(synthLib::MidiEventSource::Host,0x90,69,100);render(4800);
            auto& wrapper=device.virionResearchDsp();auto& core=wrapper.getDSP();auto& memory=wrapper.getMemory();
            std::ofstream rows(prefix.string()+"-filter-controls.tsv");
            const bool single=std::string(argv[4])=="filter-single-samples";
            const bool samples=std::string(argv[4])=="filter-samples" || single;
            rows<<(single?"entry_sr coeff[5] history[4] frames input[frames] output[frames] post_history[4]\n":samples?"sr coeff[10] history[6] frames input[frames] output[frames] post_history[6]\n":"sr cutoff resonance gain mode coeff0 coeff1 coeff2 coeff3 coeff4 rate_offset\n");
            unsigned captures=0;
            for(unsigned batch=0;batch<128 && captures<128;++batch) {
                std::atomic<bool> done{false};bool unexpected=false;
                wrapper.runOnDspThread([&] {
                    for(unsigned i=0;i<50000 && captures<128;++i) {
                        if(single && core.getPC().var==0xaa1) {
                            const auto state=core.readRegs();rows<<std::hex<<state.sr.var;
                            for(unsigned j=0;j<5;++j)rows<<' '<<memory.get(dsp56k::MemArea_X,0xb30+j);
                            for(unsigned r=4;r<6;++r)for(unsigned j=0;j<2;++j)rows<<' '<<memory.get(dsp56k::MemArea_Y,state.r[r].var+j);
                            const unsigned frames=memory.get(dsp56k::MemArea_Y,0x4856c);if(!frames||frames>512){unexpected=true;break;}rows<<' '<<frames;
                            for(unsigned j=0;j<frames;++j)rows<<' '<<memory.get(dsp56k::MemArea_Y,state.r[6].var+j);
                            unsigned steps=0;
                            do{core.execInterpreter();}while(core.getPC().var!=0xac1&&++steps<10000);
                            if(core.getPC().var!=0xac1){unexpected=true;break;}
                            for(unsigned j=0;j<frames;++j)rows<<' '<<memory.get(dsp56k::MemArea_X,state.r[1].var+j);
                            for(unsigned r=4;r<6;++r)for(unsigned j=0;j<2;++j)rows<<' '<<memory.get(dsp56k::MemArea_Y,state.r[r].var+j);
                            rows<<'\n';++captures;
                        }
                        if(samples && !single && core.getPC().var==0xad7) {
                            auto state=core.readRegs();rows<<std::hex<<state.sr.var;
                            for(unsigned j=0;j<10;++j)rows<<' '<<memory.get(dsp56k::MemArea_X,0xb30+(5+j)%10);
                            for(unsigned j=4;j<7;++j)for(unsigned k=0;k<2;++k)
                                rows<<' '<<memory.get(dsp56k::MemArea_Y,state.r[j].var^k);
                            const unsigned frames=memory.get(dsp56k::MemArea_Y,0x4856c);if(!frames||frames>512){unexpected=true;break;}rows<<' '<<frames;
                            for(unsigned j=0;j<frames;++j)rows<<' '<<(j?memory.get(dsp56k::MemArea_Y,state.r[2].var+j-1):((state.y.var>>24)&0xffffff));
                            unsigned steps=0;
                            do{core.execInterpreter();}while(core.getPC().var!=0xae7&&++steps<10000);
                            if(core.getPC().var!=0xae7){unexpected=true;break;}
                            for(unsigned j=0;j<frames;++j)rows<<' '<<memory.get(dsp56k::MemArea_X,state.r[1].var+j);
                            state=core.readRegs();
                            for(unsigned j=4;j<7;++j)for(unsigned k=0;k<2;++k)
                                rows<<' '<<memory.get(dsp56k::MemArea_Y,state.r[j].var^k);
                            rows<<'\n';++captures;
                        }
                        if(!samples && core.getPC().var==0xa05) {
                            dsp56k::TReg24 cutoff,resonance;
                            core.readReg(dsp56k::Reg_Y1,cutoff);core.readReg(dsp56k::Reg_Y0,resonance);
                            const auto status=core.getSR().var;const auto gain=memory.get(dsp56k::MemArea_Y,0x46acd);
                            // r4 points to generator/continuation dispatch data.
                            dsp56k::TReg24 pointer;core.readReg(dsp56k::Reg_R4,pointer);
                            const auto mode=memory.get(dsp56k::MemArea_X,pointer.var);
                            unsigned steps=0;
                            do{core.execInterpreter();}while(core.getPC().var!=0xa2d&&++steps<200);
                            if(core.getPC().var!=0xa2d){unexpected=true;break;}
                            rows<<std::hex<<status<<' '<<cutoff.var<<' '<<resonance.var<<' '<<gain<<' '<<mode;
                            for(unsigned j=0;j<5;++j)rows<<' '<<memory.get(dsp56k::MemArea_X,0xb30+j);
                            rows<<' '<<memory.get(dsp56k::MemArea_X,0x484b7)<<'\n';++captures;
                        }
                        core.execInterpreter();
                    }
                    done.store(true,std::memory_order_release);
                });
                unsigned pump=0;while(!done.load(std::memory_order_acquire)&&pump++<1024)render(256);
                if(!done.load()||unexpected)throw std::runtime_error("Unexpected filter trace path");
            }
            rows.close();if(!rows || captures!=128)throw std::runtime_error("Incomplete filter entry trace");
            return 0;
        }
        if(argc==5) {
            if(std::string(argv[4])!="envelope-entries" && std::string(argv[4])!="envelope-release-entries")throw std::runtime_error("Unknown trace mode");
            if(dsp56k::g_useJIT)throw std::runtime_error("Envelope entry capture requires a separate full DSP56K_FORCE_INTERPRETER build; never mix execution modes");
            events.emplace_back(synthLib::MidiEventSource::Host,0x90,69,100);render(4800);
            if(std::string(argv[4])=="envelope-release-entries") {events.emplace_back(synthLib::MidiEventSource::Host,0x80,69,0);render(512);}
            auto& wrapper=device.virionResearchDsp();auto& core=wrapper.getDSP();auto& memory=wrapper.getMemory();
            std::ofstream rows(prefix.string()+"-envelope-entries.tsv");
            rows<<"sr pointer coefficient target shift high low post_high post_low post_pointer batch_frames\n";
            unsigned captures=0;
            for(unsigned batch=0;batch<64 && captures<128;++batch) {
                std::atomic<bool> done{false};bool unexpectedPath=false;
                wrapper.runOnDspThread([&] {
                    for(unsigned i=0;i<50000 && captures<128;++i) {
                        if(core.getPC().var==0x29b) {
                            dsp56k::TReg24 address;core.readReg(dsp56k::Reg_R0,address);
                            const auto pointer=memory.get(dsp56k::MemArea_X,address.var+1);
                            if(address.var==0x50 && pointer>=0x4000 && pointer+0x169<memory.size(dsp56k::MemArea_Y)) {
                                rows<<std::hex<<core.getSR().var<<' '<<pointer<<' '
                                    <<memory.get(dsp56k::MemArea_X,pointer)<<' '<<memory.get(dsp56k::MemArea_Y,pointer+0x169)<<' '
                                    <<memory.get(dsp56k::MemArea_Y,0x4856b)<<' '<<memory.get(dsp56k::MemArea_X,0x50)<<' '<<memory.get(dsp56k::MemArea_Y,0x50)<<' ';
                                unsigned steps=0;
                                do{core.execInterpreter();}while(core.getPC().var!=0x2e6&&++steps<100);
                                if(core.getPC().var!=0x2e6){unexpectedPath=true;break;}
                                rows<<memory.get(dsp56k::MemArea_X,0x50)<<' '<<memory.get(dsp56k::MemArea_Y,0x50)<<' '
                                    <<memory.get(dsp56k::MemArea_X,0x51)<<' '<<memory.get(dsp56k::MemArea_Y,0x4856c)<<'\n';
                                ++captures;
                            }
                        }
                        core.execInterpreter();
                    }
                    done.store(true,std::memory_order_release);
                });
                unsigned pump=0;while(!done.load(std::memory_order_acquire)&&pump++<1024)render(256);
                if(!done.load())throw std::runtime_error("Entry capture timed out");
                if(unexpectedPath)throw std::runtime_error("Unexpected envelope path");
            }
            rows.close();if(!rows || captures!=128)throw std::runtime_error("Incomplete envelope entry trace");
            std::cout<<"CAPTURED 128 interpreter amplitude entries; full-device interpreter/audio parity not established\n";
            return 0;
        }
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
