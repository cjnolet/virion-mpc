#define VIRION_ADAPTER_TEST
#include "../mpc/Virion/src/Virion.cpp"
#include "../include/virion/preset_io.hpp"
#include "allocation_probe.hpp"
#include <cstdlib>
#include <iostream>
#include <memory>

void check(bool ok,const char* message) {
    if(!ok){std::cerr<<"FAIL: "<<message<<'\n';std::exit(1);}
}
int indexOf(const Virion& plugin,const char* id) {
    for(int i=0;i<plugin.numParams();++i)if(plugin.param(i).id==id)return i;
    std::exit(2);
}
double energy(const float* input,size_t count){double sum=0;for(size_t i=0;i<count;++i)sum+=input[i]*input[i];return sum;}

int main() {
    auto plugin=std::make_unique<Virion>();
    check(plugin->numParams()==kParamCount && plugin->numPrograms()==256,"stable parameters and all 256 EDM programs");
    const auto init=[](Virion& p){for(const int i:kEditableParameters)p.set(i,p.param(i).def);p.reset();};
    check(plugin->param(0).id=="gain","parameter 0 is safe master gain");
    // All native fields survive direct bindings; float host storage has float precision.
    auto native=virion::presets::make("motion");native.arpeggiator.pattern=0;
    native.arpeggiator.steps[31]={17,81,false};
    native.modulation[31]={virion::ModSource::aftertouch,virion::ModDestination::classicShape3,2.125};
    const auto values=valuesForPatch(native);
    virion::Patch copy;applyNative(copy,[&](int index){return double(values[size_t(index)]);});
    std::vector<double> original;
    virion::detail::visitPatch(native,[&](const auto&,auto& value){original.push_back(double(value));});
    size_t offset=0;
    virion::detail::visitPatch(copy,[&](const auto&,auto& value) {
        const double expected=original[offset++];
        check(std::abs(double(value)-expected)<1e-5*std::max(1.0,std::abs(expected)),"every native field has a correct direct binding");
    });
    check(offset==kEditableParameters.size()-8,"all native fields inspected");
    std::array<float,kParamCount> macroValues{};std::copy(values.begin(),values.end(),macroValues.begin());macroValues[3]=100;
    const auto macroPatch=Virion::makePatch(macroValues);
    check(macroPatch.modulation[31].source==native.modulation[31].source && macroPatch.modulation[31].amount==native.modulation[31].amount,"macros do not steal the final modulation slot");
    // Zero-ms stages and full FM amount are reachable through the adapter.
    check(plugin->param(indexOf(*plugin,"amplitude.attack")).min==0,"instant attack remains reachable");
    check(plugin->param(indexOf(*plugin,"fmAmount")).max==48,"full native FM range exposed");
    auto split=std::make_unique<Virion>();init(*plugin);init(*split);
    plugin->prepare(48000,256);split->prepare(48000,256);
    std::array<float,256> left{},right{},sl{},sr{};float* outputs[]{left.data(),right.data()};
    const auto note=mpc::MidiEvent::noteOn(0,60,100,100);
    mpc::ProcessContext ctx;ctx.outputs=outputs;ctx.numOutputs=2;ctx.numFrames=256;ctx.midi=&note;ctx.numMidiEvents=1;ctx.sampleRate=48000;
    plugin->process(ctx);
    check(energy(left.data(),100)==0 && energy(left.data()+100,156)>0,"MIDI note begins at its exact sample offset");
    for(int block=0;block<8;++block) {
        float* smallOutputs[]{sl.data()+block*32,sr.data()+block*32};
        auto smallNote=note;smallNote.sampleOffset=4;
        auto small=ctx;small.outputs=smallOutputs;small.numFrames=32;small.numMidiEvents=block==3?1:0;small.midi=&smallNote;
        split->process(small);
    }
    check(left==sl && right==sr,"adapter rendering is independent of host block splits");
    // Missing optional resources produce silence, never an undisclosed saw fallback.
    const int osc=indexOf(*plugin,"oscillator1");plugin->set(osc,4);
    plugin->process(ctx);
    check(!plugin->ready() && energy(left.data(),left.size())==0,"unavailable wavetable mode is silent");
    std::string message;check(plugin->formatValue(osc,4,message)&&message.find("load library")!=std::string::npos,"missing resource is identified in value text");
    plugin->set(osc,1);plugin->process(ctx);
    check(plugin->ready() && energy(left.data(),left.size())>0,"analytic mode recovers after missing resources");
    // Exercise every parameter change and native patch rebuild under an allocation probe.
    ctx.midi=nullptr;ctx.numMidiEvents=0;ctx.numFrames=128;
    for(int i=0;i<kParamCount;++i) {
        init(*plugin);
        plugin->setNormalised(i,.73f);
        allocation_probe::allocations=0;allocation_probe::trackAllocations=true;
        plugin->process(ctx);
        allocation_probe::trackAllocations=false;
        check(allocation_probe::allocations==0,"parameter edits and rendering allocate no memory");
        for(int n=0;n<128;++n)check(std::isfinite(left[size_t(n)]) && std::isfinite(right[size_t(n)]),"parameter edits produce finite audio");
    }
    std::cout<<"PASS: all "<<offset<<" bindings, "<<kEditableParameters.size()<<" editable parameters, full ranges, macros, sample offsets, host blocks and resource failure/recovery\n";
}
