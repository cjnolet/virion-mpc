// Native synth -> official MPC / Open MPC VST2 host adapter.
// Voice oscillators -> filters -> envelopes -> effects -> stereo width.
// All serializable native fields are directly bound by Parameters.hpp.
#include "mpc_plugin.h"
#include "../../../include/virion/engine.hpp"
#include "../../../include/virion/presets.hpp"
#include "Parameters.hpp"
#include <array>
#include <atomic>
#include <fstream>
#include <limits>

class Virion final : public mpc::Plugin {
public:
    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name="Virion";i.vendor="FreqHeads";
        i.uniqueId=MPC_FOURCC('F','h','V','r');i.version=100;
        i.isInstrument=true;i.numInputs=0;i.numOutputs=2;
        return i;
    }
    Virion():mpc::Plugin(makeInfo()) {
        declareParameters(*this);
        for(const auto name:virion::presets::names) {
            auto patch=virion::presets::make(name);patch.arpeggiator.pattern=0;
            addProgram(std::string(name).c_str(),valuesForPatch(patch));
        }
        // File I/O and wavetable preparation happen only at construction.
        loadResources();
        reset();
    }
    void prepare(double rate,int) override {
        engine_.prepare(rate);
        widthDecay_=std::exp(-1.0/(.01*rate));
        reset();
    }
    void reset() override {
        engine_.panic();
        last_.fill(std::numeric_limits<float>::quiet_NaN());
        lastTempo_=-1;width_=get(8)*.01;ready_=false;
    }
    void process(mpc::ProcessContext& ctx) override {
        if(ctx.numOutputs<2)return;
        bool changed=false;
        for(int i=0;i<kParamCount;++i) {
            normalized_[size_t(i)]=getNormalised(i);
            changed=changed || normalized_[size_t(i)]!=last_[size_t(i)];
        }
        if(changed) {
            for(int i=0;i<kParamCount;++i)snapshot_[size_t(i)]=param(i).toPlain(normalized_[size_t(i)]);
            const auto patch=makePatch(snapshot_);
            int status=0;
            const auto uses=[&](virion::Waveform wave){return patch.oscillator1==wave || patch.oscillator2==wave || (patch.oscillator3Level>0 && patch.oscillator3==wave);};
            if(patch.ti2Amplitude && !envelopeReady_)status=1;
            else if(uses(virion::Waveform::wavetable) && !wavesReady_)status=2;
            else if(uses(virion::Waveform::classic) && !classicReady_)status=3;
            else if(patch.arpeggiator.mode!=virion::ArpMode::off && patch.arpeggiator.pattern && !arpReady_)status=4;
            const bool nextReady=status==0 && engine_.setPatch(patch);
            if(!nextReady && status==0)status=5;
            resourceStatus_.store(status,std::memory_order_relaxed);
            if(!nextReady || !ready_)engine_.panic();
            ready_=nextReady;last_=normalized_;
        }
        const double bpm=ctx.transport.tempoValid?ctx.transport.bpm:120;
        if(bpm!=lastTempo_){engine_.setTempo(bpm);lastTempo_=bpm;}
        if(wasPlaying_ && !ctx.transport.playing)engine_.allNotesOff();
        wasPlaying_=ctx.transport.playing;
        int pos=0;
        for(int n=0;n<ctx.numMidiEvents;++n) {
            const auto& e=ctx.midi[n];
            const int end=std::clamp(e.sampleOffset,pos,ctx.numFrames);
            render(ctx,pos,end);pos=end;
            if(e.isNoteOn()){if(ready_)engine_.noteOn(e.note(),e.velocity());}
            else if(e.isNoteOff())engine_.noteOff(e.note());
            else if(e.isPitchBend())engine_.pitchBend(e.pitchBend()/8192.0*2);
            else if(e.isAftertouch())engine_.aftertouch(e.data[1]/127.0);
            else if(e.isAllNotesOff()) {
                if(e.controller()==120)engine_.panic();else engine_.allNotesOff();
            } else if(e.isController()) {
                if(e.controller()==1)engine_.modWheel(e.controllerValue()/127.0);
                if(e.controller()==64)engine_.sustain(e.controllerValue()>=64);
            }
        }
        render(ctx,pos,ctx.numFrames);
    }
    bool formatValue(int index,float plain,std::string& out) override {
        const auto& id=param(index).id;
        if(id=="resource.status") {
            static constexpr const char* names[]{"READY","MISSING ENVELOPE TABLES","MISSING WAVETABLE LIBRARY","MISSING CLASSIC WAVE LIBRARY","MISSING ARP PATTERN LIBRARY","PATCH RESOURCE ERROR"};
            out=names[resourceStatus_.load(std::memory_order_relaxed)];return true;
        }
        if((id=="oscillator1" || id=="oscillator2" || id=="oscillator3") &&
           ((std::lround(plain)==4 && !wavesReady_) || (std::lround(plain)==5 && !classicReady_))) {
            out=std::lround(plain)==4?"WT: load library":"Classic: load library";return true;
        }
        if(id=="arpeggiator.pattern" && plain>=.5f && !arpReady_) {
            out="Load pattern library";return true;
        }
        if(id=="ti2Amplitude" && plain>=.5f && !envelopeReady_) {
            out="Load envelope tables";return true;
        }
        return false;
    }
    static virion::Patch makePatch(const std::array<float,kParamCount>& values) {
        const auto read=[&](int i){return double(values[size_t(i)]);};
        virion::Patch patch;applyNative(patch,read);
        patch.cutoffHz*=std::exp2((read(1)-50)*.08);
        patch.cutoff2Hz*=std::exp2((read(1)-50)*.08);
        patch.resonanceQ+=(read(2)-50)*.10;
        patch.resonance2Q+=(read(2)-50)*.10;
        const double movement=std::exp2((read(3)-50)*.04);
        for(auto& lfo:patch.lfos){lfo.rateHz*=movement;lfo.beatsPerCycle/=movement;}
        patch.effects.drive+=read(4)*.12;
        patch.effects.distortionMix=std::max(patch.effects.distortionMix,read(4)*.007);
        patch.amplitude.attack*=std::exp2((read(5)-50)*.10);
        patch.amplitude.release*=std::exp2((read(6)-50)*.10);
        patch.effects.delayMix=std::max(patch.effects.delayMix,read(7)*.0035);
        patch.effects.reverbMix=std::max(patch.effects.reverbMix,read(7)*.005);
        return patch;
    }
    bool ready()const{return ready_;}
private:
    void loadResources() {
        {
            std::ifstream input(mpc::contentPath("ti-wavetables.vwt"),std::ios::binary);
            wavesReady_=input && virion::loadWavetables(input,waves_) && engine_.setWavetables(&waves_);
        }
        {
            std::ifstream input(mpc::contentPath("classic-waveforms.vcw"),std::ios::binary);
            classicReady_=input && virion::loadClassicWaveforms(input,classic_) && engine_.setClassicWaveforms(&classic_);
        }
        {
            std::ifstream input(mpc::contentPath("ti2-arpeggiator.patterns"));
            arpReady_=input && virion::loadArpPatterns(input,arp_) && engine_.setArpPatterns(&arp_);
        }
        {
            std::ifstream input(mpc::contentPath("ti2-envelope.tables"));
            virion::ti2::EnvelopeTables tables;
            envelopeReady_=input && virion::ti2::loadEnvelopeTables(input,tables) && engine_.setTI2EnvelopeTables(tables);
        }
    }
    void render(mpc::ProcessContext& ctx,int begin,int end) {
        if(end<=begin)return;
        float* l=ctx.outputs[0];float* r=ctx.outputs[1];
        if(!ready_){std::fill(l+begin,l+end,0);std::fill(r+begin,r+end,0);return;}
        engine_.render(l+begin,r+begin,size_t(end-begin));
        const double target=snapshot_[8]*.01;
        for(int i=begin;i<end;++i) {
            width_=target+(width_-target)*widthDecay_;
            const double mid=(l[i]+r[i])*.5,side=(l[i]-r[i])*.5*width_;
            l[i]=float(mid+side);r[i]=float(mid-side);
        }
    }
    // Resource libraries outlive the engine pointers installed above.
    virion::WavetableLibrary waves_;
    virion::ClassicWaveLibrary classic_;
    virion::ArpPatternLibrary arp_;
    virion::Engine engine_;
    std::array<float,kParamCount> last_{},snapshot_{},normalized_{};
    double lastTempo_=-1,width_=1,widthDecay_=0;
    bool ready_=false,wasPlaying_=false;
    bool wavesReady_=false,classicReady_=false,arpReady_=false,envelopeReady_=false;
    std::atomic<int> resourceStatus_{0};
};

#ifndef VIRION_ADAPTER_TEST
MPC_PLUGIN_ENTRY(Virion)
#endif
