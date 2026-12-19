// Native synth -> official MPC / Open MPC VST2 host adapter.
// Voice oscillators -> filters -> envelopes -> effects -> stereo width.
// All serializable native fields are directly bound by Parameters.hpp.
#include "mpc_plugin.h"
#include "../../../include/virion/engine.hpp"
#include "../../../include/virion/presets.hpp"
#include "../../../include/virion/virus_import.hpp"
#include "Parameters.hpp"
#include "Visuals.hpp"
#include <array>
#include <atomic>
#include <fstream>
#include <limits>
#include <thread>
#include <chrono>
#include "PresetLibrary.hpp"

class Virion final : public mpc::Plugin {
public:
    static mpc::PluginInfo makeInfo() {
        mpc::PluginInfo i;
        i.name="Virion";i.vendor="FreqHeads";
        i.uniqueId=MPC_FOURCC('F','h','V','r');i.version=101;
        i.isInstrument=true;i.numInputs=0;i.numOutputs=2;
        return i;
    }
    Virion():mpc::Plugin(makeInfo()) {
        declareParameters(*this);
        // File I/O and wavetable preparation happen only at construction.
        loadResources();
        presetLibrary_.load();
        for(size_t i=0;i<presetLibrary_.entries.size();++i) {
            const auto& entry=presetLibrary_.entries[i];auto values=valuesForPatch(entry.patch);
            values[kBrowserCurrentIndex]=float(i);addProgram(entry.name.c_str(),std::move(values));
        }
        loadingBrowser_=true;setProgram(0);loadingBrowser_=false;
        reset();
        visualThread_=std::thread([this]{visualWorker();});
    }
    ~Virion() override {stopVisuals_.store(true);if(visualThread_.joinable())visualThread_.join();}
    void parameterChanged(int index,float) override {
        if(!loadingBrowser_) {
            for(size_t row=0;row<kBrowserLoads.size();++row)if(index==kBrowserLoads[row])pendingBrowserRow_.store(int(row));
            if(index==kBrowserNextIndex)pendingBrowserDelta_.fetch_add(1);
            if(index==kBrowserPreviousIndex)pendingBrowserDelta_.fetch_sub(1);
        }
        if(param(index).automatable)visualDirty_.store(true,std::memory_order_release);
    }
    void prepare(double rate,int) override {
        engine_.prepare(rate);
        visualRate_.store(rate);visualDirty_.store(true);
        widthDecay_=std::exp(-1.0/(.01*rate));
        reset();
    }
    void reset() override {
        engine_.panic();
        last_.fill(std::numeric_limits<float>::quiet_NaN());
        lastTempo_=-1;width_=get(8)*.01;ready_=false;
        pendingBrowserRow_.store(-1);pendingBrowserDelta_.store(0);
        currentProgram_=std::clamp(getInt(kBrowserCurrentIndex),0,numPrograms()-1);
        browserCategory_=getInt(kBrowserCategoryIndex);browserPage_=getInt(kBrowserPageIndex);
        refreshBrowser();
    }
    void process(mpc::ProcessContext& ctx) override {
        if(ctx.numOutputs<2)return;
        processBrowser();
        // The worker computes displays off the audio thread. Publishing its fixed
        // buffer here is allocation/lock free and cannot race host state saving.
        const int visual=pendingVisual_.exchange(-1,std::memory_order_acq_rel);
        if(visual>=0)for(int i=0;i<virion_visual::visualCount;++i)set(virion_visual::visualStart+i,visualBuffers_[size_t(visual)][size_t(i)]);
        bool changed=false;
        for(const int i:kEditableParameters) {
            normalized_[size_t(i)]=getNormalised(i);
            changed=changed || normalized_[size_t(i)]!=last_[size_t(i)];
        }
        if(changed) {
            for(const int i:kEditableParameters)snapshot_[size_t(i)]=param(i).toPlain(normalized_[size_t(i)]);
            for(const int i:kArpStepParameters)if(std::isfinite(last_[size_t(i)]) && normalized_[size_t(i)]!=last_[size_t(i)]) {
                set(kArpPatternIndex,0);snapshot_[kArpPatternIndex]=0;normalized_[kArpPatternIndex]=getNormalised(kArpPatternIndex);break;
            }
            // Keep the ordinary AMP editor linked to imported TI2 raw controls.
            // Display times use the importer's approximate scale; audible TI2
            // stages continue to use their retained raw control bytes.
            if(snapshot_[kTI2AmplitudeIndex]>=.5f)for(size_t stage=0;stage<4;++stage) {
                const int normal=kAmpParameters[stage],raw=kRawAmpParameters[stage];
                const bool n=std::isfinite(last_[size_t(normal)]) && normalized_[size_t(normal)]!=last_[size_t(normal)];
                const bool r=std::isfinite(last_[size_t(raw)]) && normalized_[size_t(raw)]!=last_[size_t(raw)];
                if(n!=r) {
                    const double v=n?(stage==2?snapshot_[size_t(normal)]*1.27:std::log2(std::max(0.0,double(snapshot_[size_t(normal)]))+1)*127/14):snapshot_[size_t(raw)];
                    const double byte=std::clamp(std::round(v),0.0,127.0);
                    const double displayed=stage==2?byte/1.27:std::exp2(14*byte/127)-1;
                    set(raw,float(byte));set(normal,float(displayed));
                    normalized_[size_t(raw)]=getNormalised(raw);normalized_[size_t(normal)]=getNormalised(normal);
                    snapshot_[size_t(raw)]=get(raw);snapshot_[size_t(normal)]=get(normal);
                }
            }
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
        if(index==kBrowserCurrentIndex){out=programName(std::clamp(int(std::lround(plain)),0,numPrograms()-1));return true;}
        if(index==kBrowserCountIndex){out=std::to_string(int(std::lround(plain)))+" matches / page "+std::to_string(getInt(kBrowserPageIndex)+1);return true;}
        if(index==kBrowserStatusIndex){out="256 EDM / "+std::to_string(presetLibrary_.userCount)+" user / drive: Virion/";if(presetLibrary_.rejectedFiles)out+=" / rejected files: "+std::to_string(presetLibrary_.rejectedFiles);return true;}
        for(const int row:kBrowserRows)if(index==row){const int program=int(std::lround(plain))-1;out=program>=0 && program<numPrograms()?programName(program):"";return true;}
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
        if(patch.ti2Amplitude) {
            patch.ti2AmplitudeControls[0]=uint8_t(std::clamp(std::round(patch.ti2AmplitudeControls[0]+(read(5)-50)*1.27),0.0,127.0));
            patch.ti2AmplitudeControls[4]=uint8_t(std::clamp(std::round(patch.ti2AmplitudeControls[4]+(read(6)-50)*1.27),0.0,127.0));
        }
        patch.effects.delayMix=std::max(patch.effects.delayMix,read(7)*.0035);
        patch.effects.reverbMix=std::max(patch.effects.reverbMix,read(7)*.005);
        return patch;
    }
    bool ready()const{return ready_;}
private:
    const std::vector<int>& filteredPrograms()const{return presetLibrary_.categories[size_t(std::clamp(getInt(kBrowserCategoryIndex),0,24))];}
    void refreshBrowser() {
        const auto& entries=filteredPrograms();
        const int page=std::clamp(getInt(kBrowserPageIndex),0,int(entries.empty()?0:(entries.size()-1)/7));
        set(kBrowserPageIndex,float(page));set(kBrowserCountIndex,float(entries.size()));
        set(kBrowserStatusIndex,float(presetLibrary_.userCount));
        for(size_t row=0;row<7;++row){const size_t index=size_t(page)*7+row;set(kBrowserRows[row],index<entries.size()?float(entries[index]+1):0);}
        browserCategory_=getInt(kBrowserCategoryIndex);browserPage_=page;
    }
    void processBrowser() {
        if(getInt(kBrowserCategoryIndex)!=browserCategory_){set(kBrowserPageIndex,0);refreshBrowser();}
        const int delta=pendingBrowserDelta_.exchange(0);
        if(delta){set(kBrowserPageIndex,float(getInt(kBrowserPageIndex)+delta));refreshBrowser();}
        if(getInt(kBrowserPageIndex)!=browserPage_)refreshBrowser();
        const int row=pendingBrowserRow_.exchange(-1);
        const auto& entries=filteredPrograms();const int offset=browserPage_*7+row;
        if(row>=0 && row<7 && offset>=0 && size_t(offset)<entries.size()) {
            const int category=browserCategory_,page=browserPage_,target=entries[size_t(offset)];
            loadingBrowser_=true;setProgram(target);stateLoadPending_.store(false);
            set(kBrowserCategoryIndex,float(category));set(kBrowserPageIndex,float(page));loadingBrowser_=false;
            reset();browserDisplayDirty_.store(true);
        }
    }
    void visualWorker() {
        int slot=0;
        while(!stopVisuals_.load(std::memory_order_relaxed)) {
            if(browserDisplayDirty_.exchange(false))requestDisplayUpdate();
            if(pendingVisual_.load(std::memory_order_acquire)<0 && visualDirty_.exchange(false,std::memory_order_acquire)) {
                std::array<float,kParamCount> values{};
                for(const int i:kEditableParameters)values[size_t(i)]=get(i);
                const auto patch=virion::sanitized(makePatch(values),visualRate_.load());
                auto& buffer=visualBuffers_[size_t(slot)];size_t index=0;
                for(int osc=0;osc<3;++osc) {
                    std::array<double,virion_visual::wavePoints> samples{};double peak=1e-6;
                    for(int point=0;point<virion_visual::wavePoints;++point){samples[size_t(point)]=virion_visual::wave(patch,osc,double(point)/virion_visual::wavePoints,waves_,classic_);peak=std::max(peak,std::abs(samples[size_t(point)]));}
                    for(const double sample:samples)buffer[index++]=float(std::clamp(.5+.44*sample/peak,0.0,1.0));
                }
                for(int filter=0;filter<2;++filter)for(int point=0;point<virion_visual::filterPoints;++point) {
                    const double frequency=20*std::pow(900.0,double(point)/(virion_visual::filterPoints-1));
                    const double magnitude=virion_visual::response(filter?patch.filter2Mode:patch.filter1Mode,
                        filter?patch.cutoff2Hz:patch.cutoffHz,filter?patch.resonance2Q:patch.resonanceQ,frequency,visualRate_.load());
                    buffer[index++]=float(std::clamp((20*std::log10(std::max(1e-6,magnitude))+60)/78,0.0,1.0));
                }
                for(int lfo=0;lfo<2;++lfo) {
                    virion::Lfo generator;const auto kind=patch.lfos[size_t(lfo)].waveform;
                    const double rate=kind==virion::LfoWave::sampleHold?6.0:1.0;
                    for(int point=0;point<virion_visual::wavePoints;++point)buffer[index++]=float(std::clamp(.5+.44*generator.process(kind,rate,virion_visual::wavePoints),0.0,1.0));
                }
                pendingVisual_.store(slot,std::memory_order_release);slot=1-slot;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(24));
        }
    }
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
    VirionPresetLibrary presetLibrary_;
    std::atomic<int> pendingBrowserRow_{-1},pendingBrowserDelta_{0};
    std::atomic<bool> loadingBrowser_{false},browserDisplayDirty_{false};
    int browserCategory_=0,browserPage_=0;
    virion::WavetableLibrary waves_;
    virion::ClassicWaveLibrary classic_;
    virion::ArpPatternLibrary arp_;
    virion::Engine engine_;
    std::array<float,kParamCount> last_{},snapshot_{},normalized_{};
    double lastTempo_=-1,width_=1,widthDecay_=0;
    bool ready_=false,wasPlaying_=false;
    bool wavesReady_=false,classicReady_=false,arpReady_=false,envelopeReady_=false;
    std::atomic<int> resourceStatus_{0};
    std::array<std::array<float,virion_visual::visualCount>,2> visualBuffers_{};
    std::atomic<int> pendingVisual_{-1};
    std::atomic<bool> stopVisuals_{false},visualDirty_{true};
    std::atomic<double> visualRate_{48000};
    std::thread visualThread_;
};

#ifndef VIRION_ADAPTER_TEST
MPC_PLUGIN_ENTRY(Virion)
#endif
