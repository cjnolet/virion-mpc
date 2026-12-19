// Generated from parameters.json; IDs/order are permanent.
#pragma once
#include <array>
constexpr int kParamCount=1003;
inline constexpr std::array<int,309> kEditableParameters{0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,1000,1001,1002};
inline constexpr std::array<int,4> kAmpParameters{186,187,188,189};
inline constexpr std::array<int,4> kRawAmpParameters{10,11,12,14};
constexpr int kTI2AmplitudeIndex=9;
constexpr int kMacroStart=1;
inline void declareParameters(mpc::Plugin& plugin) {
    plugin.addParam(mpc::floatParam("gain","Master",0,100,18.0,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.brightness","Brightness",0,100,50,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.resonance","Resonance",0,100,50,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.movement","Movement",0,100,50,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.character","Character",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.attack","Attack",0,100,50,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.release","Release",0,100,50,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.space","Space",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("macro.width","Width",0,100,100,"%",0,1));
    plugin.addParam(mpc::boolParam("ti2Amplitude","TI2 Amp Mode",false));
    plugin.addParam(mpc::intParam("ti2Amplitude0","TI2 Amp Attack",0,127,0,""));
    plugin.addParam(mpc::intParam("ti2Amplitude1","TI2 Amp Decay",0,127,0,""));
    plugin.addParam(mpc::intParam("ti2Amplitude2","TI2 Amp Sustain",0,127,127,""));
    plugin.addParam(mpc::intParam("ti2Amplitude3","TI2 Amp Slope",0,127,64,""));
    plugin.addParam(mpc::intParam("ti2Amplitude4","TI2 Amp Release",0,127,0,""));
    plugin.addParam(mpc::choiceParam("subWaveform","Sub Waveform",{"Sine","Square","Triangle"},0));
    plugin.addParam(mpc::floatParam("amplitudeVelocityAmount","Amplitude Velocity Amount",-100,100,100,"%",0,1));
    plugin.addParam(mpc::intParam("wavetable0.id","Wavetable 1 id",0,99,0,""));
    plugin.addParam(mpc::floatParam("wavetable0.position","Wavetable 1 position",0,100,0,"%",0,1));
    plugin.addParam(mpc::boolParam("wavetable0.interpolate","Wavetable 1 interpolate",true));
    plugin.addParam(mpc::intParam("classic0.id","Classic 1 id",0,63,0,""));
    plugin.addParam(mpc::floatParam("classic0.shape","Classic 1 shape",0,100,0,"%",0,1));
    plugin.addParam(mpc::intParam("wavetable1.id","Wavetable 2 id",0,99,0,""));
    plugin.addParam(mpc::floatParam("wavetable1.position","Wavetable 2 position",0,100,0,"%",0,1));
    plugin.addParam(mpc::boolParam("wavetable1.interpolate","Wavetable 2 interpolate",true));
    plugin.addParam(mpc::intParam("classic1.id","Classic 2 id",0,63,0,""));
    plugin.addParam(mpc::floatParam("classic1.shape","Classic 2 shape",0,100,0,"%",0,1));
    plugin.addParam(mpc::intParam("wavetable2.id","Wavetable 3 id",0,99,0,""));
    plugin.addParam(mpc::floatParam("wavetable2.position","Wavetable 3 position",0,100,0,"%",0,1));
    plugin.addParam(mpc::boolParam("wavetable2.interpolate","Wavetable 3 interpolate",true));
    plugin.addParam(mpc::intParam("classic2.id","Classic 3 id",0,63,0,""));
    plugin.addParam(mpc::floatParam("classic2.shape","Classic 3 shape",0,100,0,"%",0,1));
    plugin.addParam(mpc::choiceParam("oscillator3","Osc 3 Wave",{"Sine","Saw","Pulse","Triangle","Wavetable","Classic"},1));
    plugin.addParam(mpc::floatParam("oscillator3Level","Osc 3Level",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("oscillator3Semitones","Osc 3Semitones",-96,96,0,"st",0,1));
    plugin.addParam(mpc::floatParam("oscillator3DetuneCents","Osc 3Detune Cents",-100,100,0,"ct",0,1));
    plugin.addParam(mpc::floatParam("ringModLevel","Ring Mod Level",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("oscillator12Level","Osc 12Level",0,100,100,"%",0,1));
    plugin.addParam(mpc::choiceParam("fmMode","Fm Mode",{"Off","Linear","Exponential"},0));
    plugin.addParam(mpc::floatParam("fmAmount","Fm Amount",0,48,0,"depth",2,1));
    plugin.addParam(mpc::boolParam("oscillatorSync","Oscillator Sync",false));
    plugin.addParam(mpc::choiceParam("arpeggiator.mode","Arp mode",{"Off","Up","Down","Up Down","As Played","Random","Chord","Matrix"},0));
    plugin.addParam(mpc::intParam("arpeggiator.pattern","Arp pattern",0,63,0,""));
    plugin.addParam(mpc::intParam("arpeggiator.octaves","Arp octaves",1,4,1,""));
    plugin.addParam(mpc::intParam("arpeggiator.clock","Arp clock",0,17,4,""));
    plugin.addParam(mpc::intParam("arpeggiator.noteLength","Arp note Length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpeggiator.swing","Arp swing",0,127,0,""));
    plugin.addParam(mpc::intParam("arpeggiator.userLength","Arp user Length",1,32,32,""));
    plugin.addParam(mpc::boolParam("arpeggiator.hold","Arp hold",false));
    plugin.addParam(mpc::boolParam("arpeggiator.tempoSync","Arp tempo Sync",true));
    plugin.addParam(mpc::floatParam("arpeggiator.tempo","Arp tempo",63,190,120,"BPM",0,1));
    plugin.addParam(mpc::intParam("arpStep0.length","Step 01 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep0.velocity","Step 01 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep0.enabled","Step 01 enabled",true));
    plugin.addParam(mpc::intParam("arpStep1.length","Step 02 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep1.velocity","Step 02 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep1.enabled","Step 02 enabled",true));
    plugin.addParam(mpc::intParam("arpStep2.length","Step 03 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep2.velocity","Step 03 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep2.enabled","Step 03 enabled",true));
    plugin.addParam(mpc::intParam("arpStep3.length","Step 04 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep3.velocity","Step 04 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep3.enabled","Step 04 enabled",true));
    plugin.addParam(mpc::intParam("arpStep4.length","Step 05 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep4.velocity","Step 05 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep4.enabled","Step 05 enabled",true));
    plugin.addParam(mpc::intParam("arpStep5.length","Step 06 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep5.velocity","Step 06 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep5.enabled","Step 06 enabled",true));
    plugin.addParam(mpc::intParam("arpStep6.length","Step 07 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep6.velocity","Step 07 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep6.enabled","Step 07 enabled",true));
    plugin.addParam(mpc::intParam("arpStep7.length","Step 08 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep7.velocity","Step 08 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep7.enabled","Step 08 enabled",true));
    plugin.addParam(mpc::intParam("arpStep8.length","Step 09 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep8.velocity","Step 09 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep8.enabled","Step 09 enabled",true));
    plugin.addParam(mpc::intParam("arpStep9.length","Step 10 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep9.velocity","Step 10 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep9.enabled","Step 10 enabled",true));
    plugin.addParam(mpc::intParam("arpStep10.length","Step 11 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep10.velocity","Step 11 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep10.enabled","Step 11 enabled",true));
    plugin.addParam(mpc::intParam("arpStep11.length","Step 12 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep11.velocity","Step 12 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep11.enabled","Step 12 enabled",true));
    plugin.addParam(mpc::intParam("arpStep12.length","Step 13 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep12.velocity","Step 13 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep12.enabled","Step 13 enabled",true));
    plugin.addParam(mpc::intParam("arpStep13.length","Step 14 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep13.velocity","Step 14 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep13.enabled","Step 14 enabled",true));
    plugin.addParam(mpc::intParam("arpStep14.length","Step 15 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep14.velocity","Step 15 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep14.enabled","Step 15 enabled",true));
    plugin.addParam(mpc::intParam("arpStep15.length","Step 16 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep15.velocity","Step 16 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep15.enabled","Step 16 enabled",true));
    plugin.addParam(mpc::intParam("arpStep16.length","Step 17 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep16.velocity","Step 17 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep16.enabled","Step 17 enabled",true));
    plugin.addParam(mpc::intParam("arpStep17.length","Step 18 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep17.velocity","Step 18 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep17.enabled","Step 18 enabled",true));
    plugin.addParam(mpc::intParam("arpStep18.length","Step 19 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep18.velocity","Step 19 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep18.enabled","Step 19 enabled",true));
    plugin.addParam(mpc::intParam("arpStep19.length","Step 20 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep19.velocity","Step 20 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep19.enabled","Step 20 enabled",true));
    plugin.addParam(mpc::intParam("arpStep20.length","Step 21 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep20.velocity","Step 21 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep20.enabled","Step 21 enabled",true));
    plugin.addParam(mpc::intParam("arpStep21.length","Step 22 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep21.velocity","Step 22 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep21.enabled","Step 22 enabled",true));
    plugin.addParam(mpc::intParam("arpStep22.length","Step 23 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep22.velocity","Step 23 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep22.enabled","Step 23 enabled",true));
    plugin.addParam(mpc::intParam("arpStep23.length","Step 24 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep23.velocity","Step 24 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep23.enabled","Step 24 enabled",true));
    plugin.addParam(mpc::intParam("arpStep24.length","Step 25 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep24.velocity","Step 25 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep24.enabled","Step 25 enabled",true));
    plugin.addParam(mpc::intParam("arpStep25.length","Step 26 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep25.velocity","Step 26 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep25.enabled","Step 26 enabled",true));
    plugin.addParam(mpc::intParam("arpStep26.length","Step 27 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep26.velocity","Step 27 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep26.enabled","Step 27 enabled",true));
    plugin.addParam(mpc::intParam("arpStep27.length","Step 28 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep27.velocity","Step 28 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep27.enabled","Step 28 enabled",true));
    plugin.addParam(mpc::intParam("arpStep28.length","Step 29 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep28.velocity","Step 29 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep28.enabled","Step 29 enabled",true));
    plugin.addParam(mpc::intParam("arpStep29.length","Step 30 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep29.velocity","Step 30 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep29.enabled","Step 30 enabled",true));
    plugin.addParam(mpc::intParam("arpStep30.length","Step 31 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep30.velocity","Step 31 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep30.enabled","Step 31 enabled",true));
    plugin.addParam(mpc::intParam("arpStep31.length","Step 32 length",0,127,64,""));
    plugin.addParam(mpc::intParam("arpStep31.velocity","Step 32 velocity",0,127,100,""));
    plugin.addParam(mpc::boolParam("arpStep31.enabled","Step 32 enabled",true));
    plugin.addParam(mpc::intParam("unison","Unison",1,8,1,""));
    plugin.addParam(mpc::floatParam("unisonDetuneCents","Unison Detune Cents",0,100,12,"ct",0,1));
    plugin.addParam(mpc::floatParam("unisonStereoSpread","Unison Stereo Spread",0,100,70.0,"%",0,1));
    plugin.addParam(mpc::floatParam("unisonPhaseSpread","Unison Phase Spread",0,100,75.0,"%",0,1));
    plugin.addParam(mpc::choiceParam("oscillator1","Osc 1 Wave",{"Sine","Saw","Pulse","Triangle","Wavetable","Classic"},1));
    plugin.addParam(mpc::choiceParam("oscillator2","Osc 2 Wave",{"Sine","Saw","Pulse","Triangle","Wavetable","Classic"},1));
    plugin.addParam(mpc::floatParam("oscillatorMix","Osc Mix",0,100,50.0,"%",0,1));
    plugin.addParam(mpc::floatParam("detuneCents","Detune Cents",-100,100,7,"ct",0,1));
    plugin.addParam(mpc::floatParam("pulseWidth","Pulse Width 1",5,95,50.0,"%",0,1));
    plugin.addParam(mpc::floatParam("subLevel","Sub Level",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("noiseLevel","Noise Level",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("oscillator1Semitones","Osc 1Semitones",-96,96,0,"st",0,1));
    plugin.addParam(mpc::floatParam("oscillator2Semitones","Osc 2Semitones",-96,96,0,"st",0,1));
    plugin.addParam(mpc::floatParam("pulseWidth2","Pulse Width 2",5,95,50.0,"%",0,1));
    plugin.addParam(mpc::logParam("cutoffHz","Cutoff 1",20,18000,5000,"Hz",0));
    plugin.addParam(mpc::floatParam("resonanceQ","Resonance 1",0.5,10,0.707,"Q",2,1));
    plugin.addParam(mpc::choiceParam("filter1Mode","Filter1Mode",{"LP12","LP24","HP12","HP24","Bandpass","Notch","Bypass"},0));
    plugin.addParam(mpc::choiceParam("filter2Mode","Filter2Mode",{"LP12","LP24","HP12","HP24","Bandpass","Notch","Bypass"},6));
    plugin.addParam(mpc::logParam("cutoff2Hz","Cutoff 2",20,18000,1200,"Hz",0));
    plugin.addParam(mpc::floatParam("resonance2Q","Resonance 2",0.5,10,0.707,"Q",2,1));
    plugin.addParam(mpc::choiceParam("filterRouting","Filter Routing",{"Serial","Parallel"},0));
    plugin.addParam(mpc::floatParam("filterBalance","Filter Balance",0,100,50.0,"%",0,1));
    plugin.addParam(mpc::floatParam("filterEnvelopeOctaves","Filter Envelope Octaves",-8,8,0,"oct",2,1));
    plugin.addParam(mpc::floatParam("keyTracking","Key Tracking",-200,200,0,"%",0,1));
    plugin.addParam(mpc::floatParam("velocityToCutoff","Velocity To Cutoff",-8,8,0,"oct",2,1));
    plugin.addParam(mpc::floatParam("pan","Pan",-100,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("effects.drive","Drive",1,20,1,"x",2,1));
    plugin.addParam(mpc::floatParam("effects.distortionMix","Distortion Mix",0,100,0,"%",0,1));
    plugin.addParam(mpc::logParam("effects.chorusRateHz","Chorus Rate Hz",0.01,10,0.3,"Hz",2));
    plugin.addParam(mpc::floatParam("effects.chorusDepthMs","Chorus Depth Ms",0,8,3,"ms",2,1));
    plugin.addParam(mpc::floatParam("effects.chorusMix","Chorus Mix",0,100,0,"%",0,1));
    plugin.addParam(mpc::logParam("effects.delaySeconds","Delay Seconds",1,2000,375.0,"ms",0));
    plugin.addParam(mpc::floatParam("effects.delayFeedback","Delay Feedback",0,95,35.0,"%",0,1));
    plugin.addParam(mpc::floatParam("effects.delayMix","Delay Mix",0,100,0,"%",0,1));
    plugin.addParam(mpc::boolParam("effects.delaySync","Delay Sync",false));
    plugin.addParam(mpc::logParam("effects.delayBeats","Delay Beats",0.0625,16,0.75,"beats",2));
    plugin.addParam(mpc::floatParam("effects.reverbSize","Reverb Size",0,100,70.0,"%",0,1));
    plugin.addParam(mpc::floatParam("effects.reverbDamping","Reverb Damping",0,95,40.0,"%",0,1));
    plugin.addParam(mpc::floatParam("effects.reverbMix","Reverb Mix",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("amplitude.attack","Amp attack",0,30000,10.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("amplitude.decay","Amp decay",0,30000,150.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("amplitude.sustain","Amp sustain",0,100,65.0,"%",0,1));
    plugin.addParam(mpc::floatParam("amplitude.release","Amp release",0,30000,250.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("filterEnvelope.attack","Filter Env attack",0,30000,5.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("filterEnvelope.decay","Filter Env decay",0,30000,250.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("filterEnvelope.sustain","Filter Env sustain",0,100,0,"%",0,1));
    plugin.addParam(mpc::floatParam("filterEnvelope.release","Filter Env release",0,30000,200.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("modEnvelope0.attack","Mod Env 1 attack",0,30000,10.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("modEnvelope0.decay","Mod Env 1 decay",0,30000,150.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("modEnvelope0.sustain","Mod Env 1 sustain",0,100,65.0,"%",0,1));
    plugin.addParam(mpc::floatParam("modEnvelope0.release","Mod Env 1 release",0,30000,250.0,"ms",0,0.25));
    plugin.addParam(mpc::choiceParam("lfo0.waveform","LFO 1 waveform",{"Sine","Triangle","Saw","Square","Sample Hold"},0));
    plugin.addParam(mpc::logParam("lfo0.rateHz","LFO 1 rate Hz",0.01,40,1,"Hz",2));
    plugin.addParam(mpc::boolParam("lfo0.tempoSync","LFO 1 tempo Sync",false));
    plugin.addParam(mpc::logParam("lfo0.beatsPerCycle","LFO 1 beats Per Cycle",0.0625,64,1,"beats",0));
    plugin.addParam(mpc::floatParam("modEnvelope1.attack","Mod Env 2 attack",0,30000,10.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("modEnvelope1.decay","Mod Env 2 decay",0,30000,150.0,"ms",0,0.25));
    plugin.addParam(mpc::floatParam("modEnvelope1.sustain","Mod Env 2 sustain",0,100,65.0,"%",0,1));
    plugin.addParam(mpc::floatParam("modEnvelope1.release","Mod Env 2 release",0,30000,250.0,"ms",0,0.25));
    plugin.addParam(mpc::choiceParam("lfo1.waveform","LFO 2 waveform",{"Sine","Triangle","Saw","Square","Sample Hold"},0));
    plugin.addParam(mpc::logParam("lfo1.rateHz","LFO 2 rate Hz",0.01,40,1,"Hz",2));
    plugin.addParam(mpc::boolParam("lfo1.tempoSync","LFO 2 tempo Sync",false));
    plugin.addParam(mpc::logParam("lfo1.beatsPerCycle","LFO 2 beats Per Cycle",0.0625,64,1,"beats",0));
    plugin.addParam(mpc::choiceParam("mod0.source","Route 01 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod0.destination","Route 01 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod0.amount","Route 01 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod1.source","Route 02 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod1.destination","Route 02 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod1.amount","Route 02 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod2.source","Route 03 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod2.destination","Route 03 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod2.amount","Route 03 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod3.source","Route 04 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod3.destination","Route 04 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod3.amount","Route 04 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod4.source","Route 05 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod4.destination","Route 05 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod4.amount","Route 05 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod5.source","Route 06 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod5.destination","Route 06 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod5.amount","Route 06 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod6.source","Route 07 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod6.destination","Route 07 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod6.amount","Route 07 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod7.source","Route 08 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod7.destination","Route 08 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod7.amount","Route 08 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod8.source","Route 09 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod8.destination","Route 09 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod8.amount","Route 09 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod9.source","Route 10 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod9.destination","Route 10 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod9.amount","Route 10 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod10.source","Route 11 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod10.destination","Route 11 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod10.amount","Route 11 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod11.source","Route 12 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod11.destination","Route 12 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod11.amount","Route 12 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod12.source","Route 13 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod12.destination","Route 13 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod12.amount","Route 13 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod13.source","Route 14 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod13.destination","Route 14 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod13.amount","Route 14 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod14.source","Route 15 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod14.destination","Route 15 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod14.amount","Route 15 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod15.source","Route 16 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod15.destination","Route 16 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod15.amount","Route 16 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod16.source","Route 17 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod16.destination","Route 17 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod16.amount","Route 17 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod17.source","Route 18 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod17.destination","Route 18 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod17.amount","Route 18 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod18.source","Route 19 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod18.destination","Route 19 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod18.amount","Route 19 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod19.source","Route 20 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod19.destination","Route 20 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod19.amount","Route 20 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod20.source","Route 21 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod20.destination","Route 21 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod20.amount","Route 21 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod21.source","Route 22 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod21.destination","Route 22 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod21.amount","Route 22 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod22.source","Route 23 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod22.destination","Route 23 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod22.amount","Route 23 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod23.source","Route 24 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod23.destination","Route 24 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod23.amount","Route 24 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod24.source","Route 25 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod24.destination","Route 25 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod24.amount","Route 25 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod25.source","Route 26 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod25.destination","Route 26 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod25.amount","Route 26 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod26.source","Route 27 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod26.destination","Route 27 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod26.amount","Route 27 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod27.source","Route 28 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod27.destination","Route 28 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod27.amount","Route 28 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod28.source","Route 29 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod28.destination","Route 29 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod28.amount","Route 29 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod29.source","Route 30 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod29.destination","Route 30 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod29.amount","Route 30 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod30.source","Route 31 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod30.destination","Route 31 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod30.amount","Route 31 amount",-48,48,0,"",2,1));
    plugin.addParam(mpc::choiceParam("mod31.source","Route 32 source",{"Off","LFO 1","LFO 2","Filter Env","Mod Env 1","Mod Env 2","Velocity","Key","Mod Wheel","Aftertouch","Amp Env","Arpeggiator"},0));
    plugin.addParam(mpc::choiceParam("mod31.destination","Route 32 destination",{"Pitch","Cutoff 1","Cutoff 2","Pulse Width","Osc Mix","Amplitude","Pan","WT Position 1","WT Position 2","WT Position 3","Classic Shape 1","Classic Shape 2","Classic Shape 3"},1));
    plugin.addParam(mpc::floatParam("mod31.amount","Route 32 amount",-48,48,0,"",2,1));
    {auto p=mpc::floatParam("resource.status","Resource Status",0,1,0,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.0","Wave 1 Point 0",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.1","Wave 1 Point 1",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.2","Wave 1 Point 2",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.3","Wave 1 Point 3",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.4","Wave 1 Point 4",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.5","Wave 1 Point 5",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.6","Wave 1 Point 6",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.7","Wave 1 Point 7",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.8","Wave 1 Point 8",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.9","Wave 1 Point 9",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.10","Wave 1 Point 10",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.11","Wave 1 Point 11",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.12","Wave 1 Point 12",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.13","Wave 1 Point 13",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.14","Wave 1 Point 14",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.15","Wave 1 Point 15",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.16","Wave 1 Point 16",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.17","Wave 1 Point 17",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.18","Wave 1 Point 18",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.19","Wave 1 Point 19",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.20","Wave 1 Point 20",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.21","Wave 1 Point 21",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.22","Wave 1 Point 22",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.23","Wave 1 Point 23",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.24","Wave 1 Point 24",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.25","Wave 1 Point 25",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.26","Wave 1 Point 26",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.27","Wave 1 Point 27",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.28","Wave 1 Point 28",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.29","Wave 1 Point 29",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.30","Wave 1 Point 30",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.31","Wave 1 Point 31",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.32","Wave 1 Point 32",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.33","Wave 1 Point 33",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.34","Wave 1 Point 34",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.35","Wave 1 Point 35",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.36","Wave 1 Point 36",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.37","Wave 1 Point 37",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.38","Wave 1 Point 38",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.39","Wave 1 Point 39",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.40","Wave 1 Point 40",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.41","Wave 1 Point 41",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.42","Wave 1 Point 42",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.43","Wave 1 Point 43",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.44","Wave 1 Point 44",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.45","Wave 1 Point 45",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.46","Wave 1 Point 46",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.47","Wave 1 Point 47",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.48","Wave 1 Point 48",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.49","Wave 1 Point 49",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.50","Wave 1 Point 50",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.51","Wave 1 Point 51",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.52","Wave 1 Point 52",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.53","Wave 1 Point 53",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.54","Wave 1 Point 54",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.55","Wave 1 Point 55",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.56","Wave 1 Point 56",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.57","Wave 1 Point 57",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.58","Wave 1 Point 58",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.59","Wave 1 Point 59",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.60","Wave 1 Point 60",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.61","Wave 1 Point 61",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.62","Wave 1 Point 62",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.63","Wave 1 Point 63",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.64","Wave 1 Point 64",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.65","Wave 1 Point 65",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.66","Wave 1 Point 66",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.67","Wave 1 Point 67",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.68","Wave 1 Point 68",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.69","Wave 1 Point 69",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.70","Wave 1 Point 70",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.71","Wave 1 Point 71",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.72","Wave 1 Point 72",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.73","Wave 1 Point 73",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.74","Wave 1 Point 74",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.75","Wave 1 Point 75",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.76","Wave 1 Point 76",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.77","Wave 1 Point 77",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.78","Wave 1 Point 78",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.79","Wave 1 Point 79",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.80","Wave 1 Point 80",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.81","Wave 1 Point 81",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.82","Wave 1 Point 82",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.83","Wave 1 Point 83",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.84","Wave 1 Point 84",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.85","Wave 1 Point 85",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.86","Wave 1 Point 86",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.87","Wave 1 Point 87",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.88","Wave 1 Point 88",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.89","Wave 1 Point 89",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.90","Wave 1 Point 90",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.91","Wave 1 Point 91",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.92","Wave 1 Point 92",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.93","Wave 1 Point 93",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.94","Wave 1 Point 94",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.0.95","Wave 1 Point 95",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.0","Wave 2 Point 0",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.1","Wave 2 Point 1",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.2","Wave 2 Point 2",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.3","Wave 2 Point 3",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.4","Wave 2 Point 4",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.5","Wave 2 Point 5",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.6","Wave 2 Point 6",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.7","Wave 2 Point 7",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.8","Wave 2 Point 8",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.9","Wave 2 Point 9",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.10","Wave 2 Point 10",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.11","Wave 2 Point 11",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.12","Wave 2 Point 12",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.13","Wave 2 Point 13",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.14","Wave 2 Point 14",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.15","Wave 2 Point 15",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.16","Wave 2 Point 16",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.17","Wave 2 Point 17",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.18","Wave 2 Point 18",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.19","Wave 2 Point 19",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.20","Wave 2 Point 20",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.21","Wave 2 Point 21",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.22","Wave 2 Point 22",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.23","Wave 2 Point 23",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.24","Wave 2 Point 24",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.25","Wave 2 Point 25",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.26","Wave 2 Point 26",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.27","Wave 2 Point 27",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.28","Wave 2 Point 28",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.29","Wave 2 Point 29",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.30","Wave 2 Point 30",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.31","Wave 2 Point 31",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.32","Wave 2 Point 32",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.33","Wave 2 Point 33",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.34","Wave 2 Point 34",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.35","Wave 2 Point 35",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.36","Wave 2 Point 36",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.37","Wave 2 Point 37",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.38","Wave 2 Point 38",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.39","Wave 2 Point 39",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.40","Wave 2 Point 40",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.41","Wave 2 Point 41",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.42","Wave 2 Point 42",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.43","Wave 2 Point 43",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.44","Wave 2 Point 44",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.45","Wave 2 Point 45",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.46","Wave 2 Point 46",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.47","Wave 2 Point 47",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.48","Wave 2 Point 48",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.49","Wave 2 Point 49",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.50","Wave 2 Point 50",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.51","Wave 2 Point 51",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.52","Wave 2 Point 52",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.53","Wave 2 Point 53",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.54","Wave 2 Point 54",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.55","Wave 2 Point 55",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.56","Wave 2 Point 56",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.57","Wave 2 Point 57",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.58","Wave 2 Point 58",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.59","Wave 2 Point 59",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.60","Wave 2 Point 60",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.61","Wave 2 Point 61",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.62","Wave 2 Point 62",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.63","Wave 2 Point 63",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.64","Wave 2 Point 64",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.65","Wave 2 Point 65",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.66","Wave 2 Point 66",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.67","Wave 2 Point 67",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.68","Wave 2 Point 68",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.69","Wave 2 Point 69",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.70","Wave 2 Point 70",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.71","Wave 2 Point 71",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.72","Wave 2 Point 72",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.73","Wave 2 Point 73",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.74","Wave 2 Point 74",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.75","Wave 2 Point 75",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.76","Wave 2 Point 76",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.77","Wave 2 Point 77",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.78","Wave 2 Point 78",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.79","Wave 2 Point 79",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.80","Wave 2 Point 80",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.81","Wave 2 Point 81",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.82","Wave 2 Point 82",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.83","Wave 2 Point 83",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.84","Wave 2 Point 84",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.85","Wave 2 Point 85",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.86","Wave 2 Point 86",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.87","Wave 2 Point 87",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.88","Wave 2 Point 88",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.89","Wave 2 Point 89",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.90","Wave 2 Point 90",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.91","Wave 2 Point 91",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.92","Wave 2 Point 92",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.93","Wave 2 Point 93",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.94","Wave 2 Point 94",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.1.95","Wave 2 Point 95",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.0","Wave 3 Point 0",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.1","Wave 3 Point 1",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.2","Wave 3 Point 2",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.3","Wave 3 Point 3",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.4","Wave 3 Point 4",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.5","Wave 3 Point 5",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.6","Wave 3 Point 6",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.7","Wave 3 Point 7",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.8","Wave 3 Point 8",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.9","Wave 3 Point 9",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.10","Wave 3 Point 10",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.11","Wave 3 Point 11",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.12","Wave 3 Point 12",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.13","Wave 3 Point 13",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.14","Wave 3 Point 14",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.15","Wave 3 Point 15",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.16","Wave 3 Point 16",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.17","Wave 3 Point 17",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.18","Wave 3 Point 18",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.19","Wave 3 Point 19",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.20","Wave 3 Point 20",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.21","Wave 3 Point 21",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.22","Wave 3 Point 22",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.23","Wave 3 Point 23",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.24","Wave 3 Point 24",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.25","Wave 3 Point 25",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.26","Wave 3 Point 26",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.27","Wave 3 Point 27",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.28","Wave 3 Point 28",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.29","Wave 3 Point 29",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.30","Wave 3 Point 30",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.31","Wave 3 Point 31",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.32","Wave 3 Point 32",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.33","Wave 3 Point 33",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.34","Wave 3 Point 34",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.35","Wave 3 Point 35",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.36","Wave 3 Point 36",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.37","Wave 3 Point 37",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.38","Wave 3 Point 38",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.39","Wave 3 Point 39",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.40","Wave 3 Point 40",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.41","Wave 3 Point 41",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.42","Wave 3 Point 42",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.43","Wave 3 Point 43",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.44","Wave 3 Point 44",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.45","Wave 3 Point 45",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.46","Wave 3 Point 46",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.47","Wave 3 Point 47",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.48","Wave 3 Point 48",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.49","Wave 3 Point 49",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.50","Wave 3 Point 50",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.51","Wave 3 Point 51",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.52","Wave 3 Point 52",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.53","Wave 3 Point 53",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.54","Wave 3 Point 54",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.55","Wave 3 Point 55",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.56","Wave 3 Point 56",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.57","Wave 3 Point 57",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.58","Wave 3 Point 58",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.59","Wave 3 Point 59",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.60","Wave 3 Point 60",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.61","Wave 3 Point 61",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.62","Wave 3 Point 62",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.63","Wave 3 Point 63",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.64","Wave 3 Point 64",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.65","Wave 3 Point 65",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.66","Wave 3 Point 66",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.67","Wave 3 Point 67",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.68","Wave 3 Point 68",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.69","Wave 3 Point 69",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.70","Wave 3 Point 70",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.71","Wave 3 Point 71",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.72","Wave 3 Point 72",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.73","Wave 3 Point 73",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.74","Wave 3 Point 74",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.75","Wave 3 Point 75",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.76","Wave 3 Point 76",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.77","Wave 3 Point 77",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.78","Wave 3 Point 78",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.79","Wave 3 Point 79",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.80","Wave 3 Point 80",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.81","Wave 3 Point 81",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.82","Wave 3 Point 82",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.83","Wave 3 Point 83",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.84","Wave 3 Point 84",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.85","Wave 3 Point 85",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.86","Wave 3 Point 86",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.87","Wave 3 Point 87",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.88","Wave 3 Point 88",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.89","Wave 3 Point 89",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.90","Wave 3 Point 90",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.91","Wave 3 Point 91",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.92","Wave 3 Point 92",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.93","Wave 3 Point 93",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.94","Wave 3 Point 94",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.wave.2.95","Wave 3 Point 95",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.0","Filter 1 Point 0",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.1","Filter 1 Point 1",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.2","Filter 1 Point 2",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.3","Filter 1 Point 3",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.4","Filter 1 Point 4",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.5","Filter 1 Point 5",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.6","Filter 1 Point 6",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.7","Filter 1 Point 7",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.8","Filter 1 Point 8",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.9","Filter 1 Point 9",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.10","Filter 1 Point 10",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.11","Filter 1 Point 11",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.12","Filter 1 Point 12",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.13","Filter 1 Point 13",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.14","Filter 1 Point 14",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.15","Filter 1 Point 15",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.16","Filter 1 Point 16",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.17","Filter 1 Point 17",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.18","Filter 1 Point 18",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.19","Filter 1 Point 19",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.20","Filter 1 Point 20",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.21","Filter 1 Point 21",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.22","Filter 1 Point 22",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.23","Filter 1 Point 23",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.24","Filter 1 Point 24",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.25","Filter 1 Point 25",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.26","Filter 1 Point 26",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.27","Filter 1 Point 27",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.28","Filter 1 Point 28",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.29","Filter 1 Point 29",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.30","Filter 1 Point 30",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.31","Filter 1 Point 31",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.32","Filter 1 Point 32",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.33","Filter 1 Point 33",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.34","Filter 1 Point 34",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.35","Filter 1 Point 35",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.36","Filter 1 Point 36",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.37","Filter 1 Point 37",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.38","Filter 1 Point 38",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.39","Filter 1 Point 39",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.40","Filter 1 Point 40",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.41","Filter 1 Point 41",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.42","Filter 1 Point 42",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.43","Filter 1 Point 43",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.44","Filter 1 Point 44",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.45","Filter 1 Point 45",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.46","Filter 1 Point 46",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.47","Filter 1 Point 47",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.48","Filter 1 Point 48",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.49","Filter 1 Point 49",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.50","Filter 1 Point 50",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.51","Filter 1 Point 51",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.52","Filter 1 Point 52",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.53","Filter 1 Point 53",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.54","Filter 1 Point 54",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.55","Filter 1 Point 55",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.56","Filter 1 Point 56",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.57","Filter 1 Point 57",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.58","Filter 1 Point 58",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.59","Filter 1 Point 59",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.60","Filter 1 Point 60",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.61","Filter 1 Point 61",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.62","Filter 1 Point 62",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.63","Filter 1 Point 63",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.64","Filter 1 Point 64",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.65","Filter 1 Point 65",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.66","Filter 1 Point 66",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.67","Filter 1 Point 67",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.68","Filter 1 Point 68",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.69","Filter 1 Point 69",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.70","Filter 1 Point 70",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.71","Filter 1 Point 71",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.72","Filter 1 Point 72",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.73","Filter 1 Point 73",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.74","Filter 1 Point 74",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.75","Filter 1 Point 75",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.76","Filter 1 Point 76",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.77","Filter 1 Point 77",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.78","Filter 1 Point 78",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.79","Filter 1 Point 79",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.80","Filter 1 Point 80",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.81","Filter 1 Point 81",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.82","Filter 1 Point 82",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.83","Filter 1 Point 83",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.84","Filter 1 Point 84",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.85","Filter 1 Point 85",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.86","Filter 1 Point 86",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.87","Filter 1 Point 87",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.88","Filter 1 Point 88",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.89","Filter 1 Point 89",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.90","Filter 1 Point 90",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.91","Filter 1 Point 91",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.92","Filter 1 Point 92",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.93","Filter 1 Point 93",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.94","Filter 1 Point 94",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.0.95","Filter 1 Point 95",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.0","Filter 2 Point 0",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.1","Filter 2 Point 1",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.2","Filter 2 Point 2",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.3","Filter 2 Point 3",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.4","Filter 2 Point 4",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.5","Filter 2 Point 5",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.6","Filter 2 Point 6",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.7","Filter 2 Point 7",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.8","Filter 2 Point 8",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.9","Filter 2 Point 9",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.10","Filter 2 Point 10",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.11","Filter 2 Point 11",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.12","Filter 2 Point 12",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.13","Filter 2 Point 13",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.14","Filter 2 Point 14",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.15","Filter 2 Point 15",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.16","Filter 2 Point 16",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.17","Filter 2 Point 17",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.18","Filter 2 Point 18",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.19","Filter 2 Point 19",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.20","Filter 2 Point 20",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.21","Filter 2 Point 21",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.22","Filter 2 Point 22",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.23","Filter 2 Point 23",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.24","Filter 2 Point 24",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.25","Filter 2 Point 25",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.26","Filter 2 Point 26",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.27","Filter 2 Point 27",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.28","Filter 2 Point 28",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.29","Filter 2 Point 29",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.30","Filter 2 Point 30",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.31","Filter 2 Point 31",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.32","Filter 2 Point 32",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.33","Filter 2 Point 33",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.34","Filter 2 Point 34",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.35","Filter 2 Point 35",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.36","Filter 2 Point 36",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.37","Filter 2 Point 37",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.38","Filter 2 Point 38",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.39","Filter 2 Point 39",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.40","Filter 2 Point 40",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.41","Filter 2 Point 41",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.42","Filter 2 Point 42",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.43","Filter 2 Point 43",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.44","Filter 2 Point 44",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.45","Filter 2 Point 45",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.46","Filter 2 Point 46",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.47","Filter 2 Point 47",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.48","Filter 2 Point 48",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.49","Filter 2 Point 49",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.50","Filter 2 Point 50",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.51","Filter 2 Point 51",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.52","Filter 2 Point 52",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.53","Filter 2 Point 53",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.54","Filter 2 Point 54",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.55","Filter 2 Point 55",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.56","Filter 2 Point 56",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.57","Filter 2 Point 57",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.58","Filter 2 Point 58",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.59","Filter 2 Point 59",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.60","Filter 2 Point 60",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.61","Filter 2 Point 61",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.62","Filter 2 Point 62",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.63","Filter 2 Point 63",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.64","Filter 2 Point 64",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.65","Filter 2 Point 65",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.66","Filter 2 Point 66",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.67","Filter 2 Point 67",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.68","Filter 2 Point 68",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.69","Filter 2 Point 69",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.70","Filter 2 Point 70",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.71","Filter 2 Point 71",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.72","Filter 2 Point 72",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.73","Filter 2 Point 73",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.74","Filter 2 Point 74",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.75","Filter 2 Point 75",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.76","Filter 2 Point 76",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.77","Filter 2 Point 77",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.78","Filter 2 Point 78",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.79","Filter 2 Point 79",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.80","Filter 2 Point 80",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.81","Filter 2 Point 81",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.82","Filter 2 Point 82",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.83","Filter 2 Point 83",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.84","Filter 2 Point 84",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.85","Filter 2 Point 85",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.86","Filter 2 Point 86",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.87","Filter 2 Point 87",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.88","Filter 2 Point 88",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.89","Filter 2 Point 89",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.90","Filter 2 Point 90",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.91","Filter 2 Point 91",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.92","Filter 2 Point 92",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.93","Filter 2 Point 93",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.94","Filter 2 Point 94",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.filter.1.95","Filter 2 Point 95",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.0","LFO 1 Point 0",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.1","LFO 1 Point 1",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.2","LFO 1 Point 2",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.3","LFO 1 Point 3",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.4","LFO 1 Point 4",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.5","LFO 1 Point 5",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.6","LFO 1 Point 6",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.7","LFO 1 Point 7",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.8","LFO 1 Point 8",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.9","LFO 1 Point 9",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.10","LFO 1 Point 10",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.11","LFO 1 Point 11",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.12","LFO 1 Point 12",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.13","LFO 1 Point 13",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.14","LFO 1 Point 14",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.15","LFO 1 Point 15",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.16","LFO 1 Point 16",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.17","LFO 1 Point 17",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.18","LFO 1 Point 18",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.19","LFO 1 Point 19",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.20","LFO 1 Point 20",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.21","LFO 1 Point 21",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.22","LFO 1 Point 22",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.23","LFO 1 Point 23",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.24","LFO 1 Point 24",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.25","LFO 1 Point 25",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.26","LFO 1 Point 26",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.27","LFO 1 Point 27",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.28","LFO 1 Point 28",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.29","LFO 1 Point 29",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.30","LFO 1 Point 30",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.31","LFO 1 Point 31",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.32","LFO 1 Point 32",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.33","LFO 1 Point 33",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.34","LFO 1 Point 34",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.35","LFO 1 Point 35",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.36","LFO 1 Point 36",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.37","LFO 1 Point 37",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.38","LFO 1 Point 38",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.39","LFO 1 Point 39",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.40","LFO 1 Point 40",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.41","LFO 1 Point 41",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.42","LFO 1 Point 42",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.43","LFO 1 Point 43",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.44","LFO 1 Point 44",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.45","LFO 1 Point 45",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.46","LFO 1 Point 46",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.47","LFO 1 Point 47",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.48","LFO 1 Point 48",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.49","LFO 1 Point 49",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.50","LFO 1 Point 50",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.51","LFO 1 Point 51",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.52","LFO 1 Point 52",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.53","LFO 1 Point 53",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.54","LFO 1 Point 54",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.55","LFO 1 Point 55",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.56","LFO 1 Point 56",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.57","LFO 1 Point 57",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.58","LFO 1 Point 58",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.59","LFO 1 Point 59",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.60","LFO 1 Point 60",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.61","LFO 1 Point 61",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.62","LFO 1 Point 62",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.63","LFO 1 Point 63",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.64","LFO 1 Point 64",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.65","LFO 1 Point 65",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.66","LFO 1 Point 66",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.67","LFO 1 Point 67",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.68","LFO 1 Point 68",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.69","LFO 1 Point 69",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.70","LFO 1 Point 70",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.71","LFO 1 Point 71",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.72","LFO 1 Point 72",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.73","LFO 1 Point 73",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.74","LFO 1 Point 74",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.75","LFO 1 Point 75",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.76","LFO 1 Point 76",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.77","LFO 1 Point 77",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.78","LFO 1 Point 78",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.79","LFO 1 Point 79",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.80","LFO 1 Point 80",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.81","LFO 1 Point 81",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.82","LFO 1 Point 82",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.83","LFO 1 Point 83",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.84","LFO 1 Point 84",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.85","LFO 1 Point 85",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.86","LFO 1 Point 86",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.87","LFO 1 Point 87",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.88","LFO 1 Point 88",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.89","LFO 1 Point 89",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.90","LFO 1 Point 90",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.91","LFO 1 Point 91",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.92","LFO 1 Point 92",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.93","LFO 1 Point 93",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.94","LFO 1 Point 94",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.0.95","LFO 1 Point 95",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.0","LFO 2 Point 0",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.1","LFO 2 Point 1",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.2","LFO 2 Point 2",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.3","LFO 2 Point 3",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.4","LFO 2 Point 4",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.5","LFO 2 Point 5",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.6","LFO 2 Point 6",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.7","LFO 2 Point 7",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.8","LFO 2 Point 8",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.9","LFO 2 Point 9",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.10","LFO 2 Point 10",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.11","LFO 2 Point 11",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.12","LFO 2 Point 12",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.13","LFO 2 Point 13",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.14","LFO 2 Point 14",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.15","LFO 2 Point 15",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.16","LFO 2 Point 16",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.17","LFO 2 Point 17",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.18","LFO 2 Point 18",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.19","LFO 2 Point 19",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.20","LFO 2 Point 20",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.21","LFO 2 Point 21",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.22","LFO 2 Point 22",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.23","LFO 2 Point 23",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.24","LFO 2 Point 24",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.25","LFO 2 Point 25",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.26","LFO 2 Point 26",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.27","LFO 2 Point 27",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.28","LFO 2 Point 28",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.29","LFO 2 Point 29",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.30","LFO 2 Point 30",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.31","LFO 2 Point 31",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.32","LFO 2 Point 32",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.33","LFO 2 Point 33",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.34","LFO 2 Point 34",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.35","LFO 2 Point 35",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.36","LFO 2 Point 36",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.37","LFO 2 Point 37",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.38","LFO 2 Point 38",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.39","LFO 2 Point 39",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.40","LFO 2 Point 40",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.41","LFO 2 Point 41",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.42","LFO 2 Point 42",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.43","LFO 2 Point 43",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.44","LFO 2 Point 44",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.45","LFO 2 Point 45",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.46","LFO 2 Point 46",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.47","LFO 2 Point 47",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.48","LFO 2 Point 48",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.49","LFO 2 Point 49",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.50","LFO 2 Point 50",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.51","LFO 2 Point 51",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.52","LFO 2 Point 52",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.53","LFO 2 Point 53",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.54","LFO 2 Point 54",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.55","LFO 2 Point 55",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.56","LFO 2 Point 56",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.57","LFO 2 Point 57",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.58","LFO 2 Point 58",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.59","LFO 2 Point 59",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.60","LFO 2 Point 60",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.61","LFO 2 Point 61",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.62","LFO 2 Point 62",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.63","LFO 2 Point 63",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.64","LFO 2 Point 64",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.65","LFO 2 Point 65",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.66","LFO 2 Point 66",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.67","LFO 2 Point 67",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.68","LFO 2 Point 68",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.69","LFO 2 Point 69",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.70","LFO 2 Point 70",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.71","LFO 2 Point 71",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.72","LFO 2 Point 72",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.73","LFO 2 Point 73",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.74","LFO 2 Point 74",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.75","LFO 2 Point 75",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.76","LFO 2 Point 76",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.77","LFO 2 Point 77",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.78","LFO 2 Point 78",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.79","LFO 2 Point 79",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.80","LFO 2 Point 80",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.81","LFO 2 Point 81",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.82","LFO 2 Point 82",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.83","LFO 2 Point 83",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.84","LFO 2 Point 84",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.85","LFO 2 Point 85",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.86","LFO 2 Point 86",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.87","LFO 2 Point 87",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.88","LFO 2 Point 88",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.89","LFO 2 Point 89",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.90","LFO 2 Point 90",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.91","LFO 2 Point 91",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.92","LFO 2 Point 92",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.93","LFO 2 Point 93",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.94","LFO 2 Point 94",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("visual.lfo.1.95","LFO 2 Point 95",0,1,0.5,"",2,1);p.automatable=false;plugin.addParam(p);}
    plugin.addParam(mpc::choiceParam("browser.category","Preset Category",{"All","User Files","Uncategorized","Lead","Bass","Pad","Decay","Pluck","Acid","Classic","Arpeggiator","Effects","Drums","Percussion","Input","Vocoder","Favourite 1","Favourite 2","Favourite 3","Organ","Piano","String","FM","Digital","Atomizer"},0));
    {auto p=mpc::intParam("browser.page","Preset Page",0,1170,0,"");p.automatable=false;plugin.addParam(p);}
    plugin.addParam(mpc::boolParam("browser.previous","Previous Presets",false));
    plugin.addParam(mpc::boolParam("browser.next","Next Presets",false));
    plugin.addParam(mpc::boolParam("browser.load.0","Load Preset Row 1",false));
    plugin.addParam(mpc::boolParam("browser.load.1","Load Preset Row 2",false));
    plugin.addParam(mpc::boolParam("browser.load.2","Load Preset Row 3",false));
    plugin.addParam(mpc::boolParam("browser.load.3","Load Preset Row 4",false));
    plugin.addParam(mpc::boolParam("browser.load.4","Load Preset Row 5",false));
    plugin.addParam(mpc::boolParam("browser.load.5","Load Preset Row 6",false));
    plugin.addParam(mpc::boolParam("browser.load.6","Load Preset Row 7",false));
    {auto p=mpc::floatParam("browser.current","Current",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.count","Count",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.status","Status",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.row.0","Row.0",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.row.1","Row.1",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.row.2","Row.2",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.row.3","Row.3",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.row.4","Row.4",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.row.5","Row.5",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    {auto p=mpc::floatParam("browser.row.6","Row.6",0,8192,0,"",0,1);p.automatable=false;plugin.addParam(p);}
    plugin.addParam(mpc::boolParam("ti2ClassicFilters","Ti2Classic Filters",true));
    plugin.addParam(mpc::boolParam("ti2Serial6","Ti2Serial6",false));
    plugin.addParam(mpc::intParam("analogDriveRaw","Analog Drive Raw",0,127,64,""));
}
template<class Read> inline void applyNative(virion::Patch& patch,Read read) {
    patch.gain=static_cast<std::decay_t<decltype(patch.gain)>>(read(0)*0.01);
    patch.ti2Amplitude=static_cast<std::decay_t<decltype(patch.ti2Amplitude)>>(read(9)*1);
    patch.ti2AmplitudeControls[0]=static_cast<std::decay_t<decltype(patch.ti2AmplitudeControls[0])>>(read(10)*1);
    patch.ti2AmplitudeControls[1]=static_cast<std::decay_t<decltype(patch.ti2AmplitudeControls[1])>>(read(11)*1);
    patch.ti2AmplitudeControls[2]=static_cast<std::decay_t<decltype(patch.ti2AmplitudeControls[2])>>(read(12)*1);
    patch.ti2AmplitudeControls[3]=static_cast<std::decay_t<decltype(patch.ti2AmplitudeControls[3])>>(read(13)*1);
    patch.ti2AmplitudeControls[4]=static_cast<std::decay_t<decltype(patch.ti2AmplitudeControls[4])>>(read(14)*1);
    patch.subWaveform=static_cast<std::decay_t<decltype(patch.subWaveform)>>(read(15)*1);
    patch.amplitudeVelocityAmount=static_cast<std::decay_t<decltype(patch.amplitudeVelocityAmount)>>(read(16)*0.01);
    patch.wavetableIds[0]=static_cast<std::decay_t<decltype(patch.wavetableIds[0])>>(read(17)*1);
    patch.wavetablePositions[0]=static_cast<std::decay_t<decltype(patch.wavetablePositions[0])>>(read(18)*0.01);
    patch.wavetableInterpolation[0]=static_cast<std::decay_t<decltype(patch.wavetableInterpolation[0])>>(read(19)*1);
    patch.classicWaveIds[0]=static_cast<std::decay_t<decltype(patch.classicWaveIds[0])>>(read(20)*1);
    patch.classicShapes[0]=static_cast<std::decay_t<decltype(patch.classicShapes[0])>>(read(21)*0.01);
    patch.wavetableIds[1]=static_cast<std::decay_t<decltype(patch.wavetableIds[1])>>(read(22)*1);
    patch.wavetablePositions[1]=static_cast<std::decay_t<decltype(patch.wavetablePositions[1])>>(read(23)*0.01);
    patch.wavetableInterpolation[1]=static_cast<std::decay_t<decltype(patch.wavetableInterpolation[1])>>(read(24)*1);
    patch.classicWaveIds[1]=static_cast<std::decay_t<decltype(patch.classicWaveIds[1])>>(read(25)*1);
    patch.classicShapes[1]=static_cast<std::decay_t<decltype(patch.classicShapes[1])>>(read(26)*0.01);
    patch.wavetableIds[2]=static_cast<std::decay_t<decltype(patch.wavetableIds[2])>>(read(27)*1);
    patch.wavetablePositions[2]=static_cast<std::decay_t<decltype(patch.wavetablePositions[2])>>(read(28)*0.01);
    patch.wavetableInterpolation[2]=static_cast<std::decay_t<decltype(patch.wavetableInterpolation[2])>>(read(29)*1);
    patch.classicWaveIds[2]=static_cast<std::decay_t<decltype(patch.classicWaveIds[2])>>(read(30)*1);
    patch.classicShapes[2]=static_cast<std::decay_t<decltype(patch.classicShapes[2])>>(read(31)*0.01);
    patch.oscillator3=static_cast<std::decay_t<decltype(patch.oscillator3)>>(read(32)*1);
    patch.oscillator3Level=static_cast<std::decay_t<decltype(patch.oscillator3Level)>>(read(33)*0.01);
    patch.oscillator3Semitones=static_cast<std::decay_t<decltype(patch.oscillator3Semitones)>>(read(34)*1);
    patch.oscillator3DetuneCents=static_cast<std::decay_t<decltype(patch.oscillator3DetuneCents)>>(read(35)*1);
    patch.ringModLevel=static_cast<std::decay_t<decltype(patch.ringModLevel)>>(read(36)*0.01);
    patch.oscillator12Level=static_cast<std::decay_t<decltype(patch.oscillator12Level)>>(read(37)*0.01);
    patch.fmMode=static_cast<std::decay_t<decltype(patch.fmMode)>>(read(38)*1);
    patch.fmAmount=static_cast<std::decay_t<decltype(patch.fmAmount)>>(read(39)*1);
    patch.oscillatorSync=static_cast<std::decay_t<decltype(patch.oscillatorSync)>>(read(40)*1);
    patch.arpeggiator.mode=static_cast<std::decay_t<decltype(patch.arpeggiator.mode)>>(read(41)*1);
    patch.arpeggiator.pattern=static_cast<std::decay_t<decltype(patch.arpeggiator.pattern)>>(read(42)*1);
    patch.arpeggiator.octaves=static_cast<std::decay_t<decltype(patch.arpeggiator.octaves)>>(read(43)*1);
    patch.arpeggiator.clock=static_cast<std::decay_t<decltype(patch.arpeggiator.clock)>>(read(44)*1);
    patch.arpeggiator.noteLength=static_cast<std::decay_t<decltype(patch.arpeggiator.noteLength)>>(read(45)*1);
    patch.arpeggiator.swing=static_cast<std::decay_t<decltype(patch.arpeggiator.swing)>>(read(46)*1);
    patch.arpeggiator.userLength=static_cast<std::decay_t<decltype(patch.arpeggiator.userLength)>>(read(47)*1);
    patch.arpeggiator.hold=static_cast<std::decay_t<decltype(patch.arpeggiator.hold)>>(read(48)*1);
    patch.arpeggiator.tempoSync=static_cast<std::decay_t<decltype(patch.arpeggiator.tempoSync)>>(read(49)*1);
    patch.arpeggiator.tempo=static_cast<std::decay_t<decltype(patch.arpeggiator.tempo)>>(read(50)*1);
    patch.arpeggiator.steps[0].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[0].length)>>(read(51)*1);
    patch.arpeggiator.steps[0].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[0].velocity)>>(read(52)*1);
    patch.arpeggiator.steps[0].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[0].enabled)>>(read(53)*1);
    patch.arpeggiator.steps[1].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[1].length)>>(read(54)*1);
    patch.arpeggiator.steps[1].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[1].velocity)>>(read(55)*1);
    patch.arpeggiator.steps[1].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[1].enabled)>>(read(56)*1);
    patch.arpeggiator.steps[2].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[2].length)>>(read(57)*1);
    patch.arpeggiator.steps[2].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[2].velocity)>>(read(58)*1);
    patch.arpeggiator.steps[2].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[2].enabled)>>(read(59)*1);
    patch.arpeggiator.steps[3].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[3].length)>>(read(60)*1);
    patch.arpeggiator.steps[3].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[3].velocity)>>(read(61)*1);
    patch.arpeggiator.steps[3].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[3].enabled)>>(read(62)*1);
    patch.arpeggiator.steps[4].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[4].length)>>(read(63)*1);
    patch.arpeggiator.steps[4].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[4].velocity)>>(read(64)*1);
    patch.arpeggiator.steps[4].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[4].enabled)>>(read(65)*1);
    patch.arpeggiator.steps[5].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[5].length)>>(read(66)*1);
    patch.arpeggiator.steps[5].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[5].velocity)>>(read(67)*1);
    patch.arpeggiator.steps[5].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[5].enabled)>>(read(68)*1);
    patch.arpeggiator.steps[6].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[6].length)>>(read(69)*1);
    patch.arpeggiator.steps[6].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[6].velocity)>>(read(70)*1);
    patch.arpeggiator.steps[6].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[6].enabled)>>(read(71)*1);
    patch.arpeggiator.steps[7].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[7].length)>>(read(72)*1);
    patch.arpeggiator.steps[7].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[7].velocity)>>(read(73)*1);
    patch.arpeggiator.steps[7].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[7].enabled)>>(read(74)*1);
    patch.arpeggiator.steps[8].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[8].length)>>(read(75)*1);
    patch.arpeggiator.steps[8].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[8].velocity)>>(read(76)*1);
    patch.arpeggiator.steps[8].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[8].enabled)>>(read(77)*1);
    patch.arpeggiator.steps[9].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[9].length)>>(read(78)*1);
    patch.arpeggiator.steps[9].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[9].velocity)>>(read(79)*1);
    patch.arpeggiator.steps[9].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[9].enabled)>>(read(80)*1);
    patch.arpeggiator.steps[10].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[10].length)>>(read(81)*1);
    patch.arpeggiator.steps[10].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[10].velocity)>>(read(82)*1);
    patch.arpeggiator.steps[10].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[10].enabled)>>(read(83)*1);
    patch.arpeggiator.steps[11].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[11].length)>>(read(84)*1);
    patch.arpeggiator.steps[11].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[11].velocity)>>(read(85)*1);
    patch.arpeggiator.steps[11].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[11].enabled)>>(read(86)*1);
    patch.arpeggiator.steps[12].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[12].length)>>(read(87)*1);
    patch.arpeggiator.steps[12].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[12].velocity)>>(read(88)*1);
    patch.arpeggiator.steps[12].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[12].enabled)>>(read(89)*1);
    patch.arpeggiator.steps[13].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[13].length)>>(read(90)*1);
    patch.arpeggiator.steps[13].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[13].velocity)>>(read(91)*1);
    patch.arpeggiator.steps[13].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[13].enabled)>>(read(92)*1);
    patch.arpeggiator.steps[14].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[14].length)>>(read(93)*1);
    patch.arpeggiator.steps[14].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[14].velocity)>>(read(94)*1);
    patch.arpeggiator.steps[14].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[14].enabled)>>(read(95)*1);
    patch.arpeggiator.steps[15].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[15].length)>>(read(96)*1);
    patch.arpeggiator.steps[15].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[15].velocity)>>(read(97)*1);
    patch.arpeggiator.steps[15].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[15].enabled)>>(read(98)*1);
    patch.arpeggiator.steps[16].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[16].length)>>(read(99)*1);
    patch.arpeggiator.steps[16].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[16].velocity)>>(read(100)*1);
    patch.arpeggiator.steps[16].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[16].enabled)>>(read(101)*1);
    patch.arpeggiator.steps[17].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[17].length)>>(read(102)*1);
    patch.arpeggiator.steps[17].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[17].velocity)>>(read(103)*1);
    patch.arpeggiator.steps[17].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[17].enabled)>>(read(104)*1);
    patch.arpeggiator.steps[18].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[18].length)>>(read(105)*1);
    patch.arpeggiator.steps[18].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[18].velocity)>>(read(106)*1);
    patch.arpeggiator.steps[18].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[18].enabled)>>(read(107)*1);
    patch.arpeggiator.steps[19].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[19].length)>>(read(108)*1);
    patch.arpeggiator.steps[19].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[19].velocity)>>(read(109)*1);
    patch.arpeggiator.steps[19].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[19].enabled)>>(read(110)*1);
    patch.arpeggiator.steps[20].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[20].length)>>(read(111)*1);
    patch.arpeggiator.steps[20].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[20].velocity)>>(read(112)*1);
    patch.arpeggiator.steps[20].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[20].enabled)>>(read(113)*1);
    patch.arpeggiator.steps[21].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[21].length)>>(read(114)*1);
    patch.arpeggiator.steps[21].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[21].velocity)>>(read(115)*1);
    patch.arpeggiator.steps[21].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[21].enabled)>>(read(116)*1);
    patch.arpeggiator.steps[22].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[22].length)>>(read(117)*1);
    patch.arpeggiator.steps[22].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[22].velocity)>>(read(118)*1);
    patch.arpeggiator.steps[22].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[22].enabled)>>(read(119)*1);
    patch.arpeggiator.steps[23].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[23].length)>>(read(120)*1);
    patch.arpeggiator.steps[23].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[23].velocity)>>(read(121)*1);
    patch.arpeggiator.steps[23].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[23].enabled)>>(read(122)*1);
    patch.arpeggiator.steps[24].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[24].length)>>(read(123)*1);
    patch.arpeggiator.steps[24].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[24].velocity)>>(read(124)*1);
    patch.arpeggiator.steps[24].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[24].enabled)>>(read(125)*1);
    patch.arpeggiator.steps[25].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[25].length)>>(read(126)*1);
    patch.arpeggiator.steps[25].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[25].velocity)>>(read(127)*1);
    patch.arpeggiator.steps[25].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[25].enabled)>>(read(128)*1);
    patch.arpeggiator.steps[26].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[26].length)>>(read(129)*1);
    patch.arpeggiator.steps[26].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[26].velocity)>>(read(130)*1);
    patch.arpeggiator.steps[26].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[26].enabled)>>(read(131)*1);
    patch.arpeggiator.steps[27].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[27].length)>>(read(132)*1);
    patch.arpeggiator.steps[27].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[27].velocity)>>(read(133)*1);
    patch.arpeggiator.steps[27].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[27].enabled)>>(read(134)*1);
    patch.arpeggiator.steps[28].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[28].length)>>(read(135)*1);
    patch.arpeggiator.steps[28].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[28].velocity)>>(read(136)*1);
    patch.arpeggiator.steps[28].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[28].enabled)>>(read(137)*1);
    patch.arpeggiator.steps[29].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[29].length)>>(read(138)*1);
    patch.arpeggiator.steps[29].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[29].velocity)>>(read(139)*1);
    patch.arpeggiator.steps[29].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[29].enabled)>>(read(140)*1);
    patch.arpeggiator.steps[30].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[30].length)>>(read(141)*1);
    patch.arpeggiator.steps[30].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[30].velocity)>>(read(142)*1);
    patch.arpeggiator.steps[30].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[30].enabled)>>(read(143)*1);
    patch.arpeggiator.steps[31].length=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[31].length)>>(read(144)*1);
    patch.arpeggiator.steps[31].velocity=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[31].velocity)>>(read(145)*1);
    patch.arpeggiator.steps[31].enabled=static_cast<std::decay_t<decltype(patch.arpeggiator.steps[31].enabled)>>(read(146)*1);
    patch.unison=static_cast<std::decay_t<decltype(patch.unison)>>(read(147)*1);
    patch.unisonDetuneCents=static_cast<std::decay_t<decltype(patch.unisonDetuneCents)>>(read(148)*1);
    patch.unisonStereoSpread=static_cast<std::decay_t<decltype(patch.unisonStereoSpread)>>(read(149)*0.01);
    patch.unisonPhaseSpread=static_cast<std::decay_t<decltype(patch.unisonPhaseSpread)>>(read(150)*0.01);
    patch.oscillator1=static_cast<std::decay_t<decltype(patch.oscillator1)>>(read(151)*1);
    patch.oscillator2=static_cast<std::decay_t<decltype(patch.oscillator2)>>(read(152)*1);
    patch.oscillatorMix=static_cast<std::decay_t<decltype(patch.oscillatorMix)>>(read(153)*0.01);
    patch.detuneCents=static_cast<std::decay_t<decltype(patch.detuneCents)>>(read(154)*1);
    patch.pulseWidth=static_cast<std::decay_t<decltype(patch.pulseWidth)>>(read(155)*0.01);
    patch.subLevel=static_cast<std::decay_t<decltype(patch.subLevel)>>(read(156)*0.01);
    patch.noiseLevel=static_cast<std::decay_t<decltype(patch.noiseLevel)>>(read(157)*0.01);
    patch.oscillator1Semitones=static_cast<std::decay_t<decltype(patch.oscillator1Semitones)>>(read(158)*1);
    patch.oscillator2Semitones=static_cast<std::decay_t<decltype(patch.oscillator2Semitones)>>(read(159)*1);
    patch.pulseWidth2=static_cast<std::decay_t<decltype(patch.pulseWidth2)>>(read(160)*0.01);
    patch.cutoffHz=static_cast<std::decay_t<decltype(patch.cutoffHz)>>(read(161)*1);
    patch.resonanceQ=static_cast<std::decay_t<decltype(patch.resonanceQ)>>(read(162)*1);
    patch.filter1Mode=static_cast<std::decay_t<decltype(patch.filter1Mode)>>(read(163)*1);
    patch.filter2Mode=static_cast<std::decay_t<decltype(patch.filter2Mode)>>(read(164)*1);
    patch.cutoff2Hz=static_cast<std::decay_t<decltype(patch.cutoff2Hz)>>(read(165)*1);
    patch.resonance2Q=static_cast<std::decay_t<decltype(patch.resonance2Q)>>(read(166)*1);
    patch.filterRouting=static_cast<std::decay_t<decltype(patch.filterRouting)>>(read(167)*1);
    patch.filterBalance=static_cast<std::decay_t<decltype(patch.filterBalance)>>(read(168)*0.01);
    patch.filterEnvelopeOctaves=static_cast<std::decay_t<decltype(patch.filterEnvelopeOctaves)>>(read(169)*1);
    patch.keyTracking=static_cast<std::decay_t<decltype(patch.keyTracking)>>(read(170)*0.01);
    patch.velocityToCutoff=static_cast<std::decay_t<decltype(patch.velocityToCutoff)>>(read(171)*1);
    patch.pan=static_cast<std::decay_t<decltype(patch.pan)>>(read(172)*0.01);
    patch.effects.drive=static_cast<std::decay_t<decltype(patch.effects.drive)>>(read(173)*1);
    patch.effects.distortionMix=static_cast<std::decay_t<decltype(patch.effects.distortionMix)>>(read(174)*0.01);
    patch.effects.chorusRateHz=static_cast<std::decay_t<decltype(patch.effects.chorusRateHz)>>(read(175)*1);
    patch.effects.chorusDepthMs=static_cast<std::decay_t<decltype(patch.effects.chorusDepthMs)>>(read(176)*1);
    patch.effects.chorusMix=static_cast<std::decay_t<decltype(patch.effects.chorusMix)>>(read(177)*0.01);
    patch.effects.delaySeconds=static_cast<std::decay_t<decltype(patch.effects.delaySeconds)>>(read(178)*0.001);
    patch.effects.delayFeedback=static_cast<std::decay_t<decltype(patch.effects.delayFeedback)>>(read(179)*0.01);
    patch.effects.delayMix=static_cast<std::decay_t<decltype(patch.effects.delayMix)>>(read(180)*0.01);
    patch.effects.delaySync=static_cast<std::decay_t<decltype(patch.effects.delaySync)>>(read(181)*1);
    patch.effects.delayBeats=static_cast<std::decay_t<decltype(patch.effects.delayBeats)>>(read(182)*1);
    patch.effects.reverbSize=static_cast<std::decay_t<decltype(patch.effects.reverbSize)>>(read(183)*0.01);
    patch.effects.reverbDamping=static_cast<std::decay_t<decltype(patch.effects.reverbDamping)>>(read(184)*0.01);
    patch.effects.reverbMix=static_cast<std::decay_t<decltype(patch.effects.reverbMix)>>(read(185)*0.01);
    patch.amplitude.attack=static_cast<std::decay_t<decltype(patch.amplitude.attack)>>(read(186)*0.001);
    patch.amplitude.decay=static_cast<std::decay_t<decltype(patch.amplitude.decay)>>(read(187)*0.001);
    patch.amplitude.sustain=static_cast<std::decay_t<decltype(patch.amplitude.sustain)>>(read(188)*0.01);
    patch.amplitude.release=static_cast<std::decay_t<decltype(patch.amplitude.release)>>(read(189)*0.001);
    patch.filterEnvelope.attack=static_cast<std::decay_t<decltype(patch.filterEnvelope.attack)>>(read(190)*0.001);
    patch.filterEnvelope.decay=static_cast<std::decay_t<decltype(patch.filterEnvelope.decay)>>(read(191)*0.001);
    patch.filterEnvelope.sustain=static_cast<std::decay_t<decltype(patch.filterEnvelope.sustain)>>(read(192)*0.01);
    patch.filterEnvelope.release=static_cast<std::decay_t<decltype(patch.filterEnvelope.release)>>(read(193)*0.001);
    patch.modulationEnvelopes[0].attack=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[0].attack)>>(read(194)*0.001);
    patch.modulationEnvelopes[0].decay=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[0].decay)>>(read(195)*0.001);
    patch.modulationEnvelopes[0].sustain=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[0].sustain)>>(read(196)*0.01);
    patch.modulationEnvelopes[0].release=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[0].release)>>(read(197)*0.001);
    patch.lfos[0].waveform=static_cast<std::decay_t<decltype(patch.lfos[0].waveform)>>(read(198)*1);
    patch.lfos[0].rateHz=static_cast<std::decay_t<decltype(patch.lfos[0].rateHz)>>(read(199)*1);
    patch.lfos[0].tempoSync=static_cast<std::decay_t<decltype(patch.lfos[0].tempoSync)>>(read(200)*1);
    patch.lfos[0].beatsPerCycle=static_cast<std::decay_t<decltype(patch.lfos[0].beatsPerCycle)>>(read(201)*1);
    patch.modulationEnvelopes[1].attack=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[1].attack)>>(read(202)*0.001);
    patch.modulationEnvelopes[1].decay=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[1].decay)>>(read(203)*0.001);
    patch.modulationEnvelopes[1].sustain=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[1].sustain)>>(read(204)*0.01);
    patch.modulationEnvelopes[1].release=static_cast<std::decay_t<decltype(patch.modulationEnvelopes[1].release)>>(read(205)*0.001);
    patch.lfos[1].waveform=static_cast<std::decay_t<decltype(patch.lfos[1].waveform)>>(read(206)*1);
    patch.lfos[1].rateHz=static_cast<std::decay_t<decltype(patch.lfos[1].rateHz)>>(read(207)*1);
    patch.lfos[1].tempoSync=static_cast<std::decay_t<decltype(patch.lfos[1].tempoSync)>>(read(208)*1);
    patch.lfos[1].beatsPerCycle=static_cast<std::decay_t<decltype(patch.lfos[1].beatsPerCycle)>>(read(209)*1);
    patch.modulation[0].source=static_cast<std::decay_t<decltype(patch.modulation[0].source)>>(read(210)*1);
    patch.modulation[0].destination=static_cast<std::decay_t<decltype(patch.modulation[0].destination)>>(read(211)*1);
    patch.modulation[0].amount=static_cast<std::decay_t<decltype(patch.modulation[0].amount)>>(read(212)*1);
    patch.modulation[1].source=static_cast<std::decay_t<decltype(patch.modulation[1].source)>>(read(213)*1);
    patch.modulation[1].destination=static_cast<std::decay_t<decltype(patch.modulation[1].destination)>>(read(214)*1);
    patch.modulation[1].amount=static_cast<std::decay_t<decltype(patch.modulation[1].amount)>>(read(215)*1);
    patch.modulation[2].source=static_cast<std::decay_t<decltype(patch.modulation[2].source)>>(read(216)*1);
    patch.modulation[2].destination=static_cast<std::decay_t<decltype(patch.modulation[2].destination)>>(read(217)*1);
    patch.modulation[2].amount=static_cast<std::decay_t<decltype(patch.modulation[2].amount)>>(read(218)*1);
    patch.modulation[3].source=static_cast<std::decay_t<decltype(patch.modulation[3].source)>>(read(219)*1);
    patch.modulation[3].destination=static_cast<std::decay_t<decltype(patch.modulation[3].destination)>>(read(220)*1);
    patch.modulation[3].amount=static_cast<std::decay_t<decltype(patch.modulation[3].amount)>>(read(221)*1);
    patch.modulation[4].source=static_cast<std::decay_t<decltype(patch.modulation[4].source)>>(read(222)*1);
    patch.modulation[4].destination=static_cast<std::decay_t<decltype(patch.modulation[4].destination)>>(read(223)*1);
    patch.modulation[4].amount=static_cast<std::decay_t<decltype(patch.modulation[4].amount)>>(read(224)*1);
    patch.modulation[5].source=static_cast<std::decay_t<decltype(patch.modulation[5].source)>>(read(225)*1);
    patch.modulation[5].destination=static_cast<std::decay_t<decltype(patch.modulation[5].destination)>>(read(226)*1);
    patch.modulation[5].amount=static_cast<std::decay_t<decltype(patch.modulation[5].amount)>>(read(227)*1);
    patch.modulation[6].source=static_cast<std::decay_t<decltype(patch.modulation[6].source)>>(read(228)*1);
    patch.modulation[6].destination=static_cast<std::decay_t<decltype(patch.modulation[6].destination)>>(read(229)*1);
    patch.modulation[6].amount=static_cast<std::decay_t<decltype(patch.modulation[6].amount)>>(read(230)*1);
    patch.modulation[7].source=static_cast<std::decay_t<decltype(patch.modulation[7].source)>>(read(231)*1);
    patch.modulation[7].destination=static_cast<std::decay_t<decltype(patch.modulation[7].destination)>>(read(232)*1);
    patch.modulation[7].amount=static_cast<std::decay_t<decltype(patch.modulation[7].amount)>>(read(233)*1);
    patch.modulation[8].source=static_cast<std::decay_t<decltype(patch.modulation[8].source)>>(read(234)*1);
    patch.modulation[8].destination=static_cast<std::decay_t<decltype(patch.modulation[8].destination)>>(read(235)*1);
    patch.modulation[8].amount=static_cast<std::decay_t<decltype(patch.modulation[8].amount)>>(read(236)*1);
    patch.modulation[9].source=static_cast<std::decay_t<decltype(patch.modulation[9].source)>>(read(237)*1);
    patch.modulation[9].destination=static_cast<std::decay_t<decltype(patch.modulation[9].destination)>>(read(238)*1);
    patch.modulation[9].amount=static_cast<std::decay_t<decltype(patch.modulation[9].amount)>>(read(239)*1);
    patch.modulation[10].source=static_cast<std::decay_t<decltype(patch.modulation[10].source)>>(read(240)*1);
    patch.modulation[10].destination=static_cast<std::decay_t<decltype(patch.modulation[10].destination)>>(read(241)*1);
    patch.modulation[10].amount=static_cast<std::decay_t<decltype(patch.modulation[10].amount)>>(read(242)*1);
    patch.modulation[11].source=static_cast<std::decay_t<decltype(patch.modulation[11].source)>>(read(243)*1);
    patch.modulation[11].destination=static_cast<std::decay_t<decltype(patch.modulation[11].destination)>>(read(244)*1);
    patch.modulation[11].amount=static_cast<std::decay_t<decltype(patch.modulation[11].amount)>>(read(245)*1);
    patch.modulation[12].source=static_cast<std::decay_t<decltype(patch.modulation[12].source)>>(read(246)*1);
    patch.modulation[12].destination=static_cast<std::decay_t<decltype(patch.modulation[12].destination)>>(read(247)*1);
    patch.modulation[12].amount=static_cast<std::decay_t<decltype(patch.modulation[12].amount)>>(read(248)*1);
    patch.modulation[13].source=static_cast<std::decay_t<decltype(patch.modulation[13].source)>>(read(249)*1);
    patch.modulation[13].destination=static_cast<std::decay_t<decltype(patch.modulation[13].destination)>>(read(250)*1);
    patch.modulation[13].amount=static_cast<std::decay_t<decltype(patch.modulation[13].amount)>>(read(251)*1);
    patch.modulation[14].source=static_cast<std::decay_t<decltype(patch.modulation[14].source)>>(read(252)*1);
    patch.modulation[14].destination=static_cast<std::decay_t<decltype(patch.modulation[14].destination)>>(read(253)*1);
    patch.modulation[14].amount=static_cast<std::decay_t<decltype(patch.modulation[14].amount)>>(read(254)*1);
    patch.modulation[15].source=static_cast<std::decay_t<decltype(patch.modulation[15].source)>>(read(255)*1);
    patch.modulation[15].destination=static_cast<std::decay_t<decltype(patch.modulation[15].destination)>>(read(256)*1);
    patch.modulation[15].amount=static_cast<std::decay_t<decltype(patch.modulation[15].amount)>>(read(257)*1);
    patch.modulation[16].source=static_cast<std::decay_t<decltype(patch.modulation[16].source)>>(read(258)*1);
    patch.modulation[16].destination=static_cast<std::decay_t<decltype(patch.modulation[16].destination)>>(read(259)*1);
    patch.modulation[16].amount=static_cast<std::decay_t<decltype(patch.modulation[16].amount)>>(read(260)*1);
    patch.modulation[17].source=static_cast<std::decay_t<decltype(patch.modulation[17].source)>>(read(261)*1);
    patch.modulation[17].destination=static_cast<std::decay_t<decltype(patch.modulation[17].destination)>>(read(262)*1);
    patch.modulation[17].amount=static_cast<std::decay_t<decltype(patch.modulation[17].amount)>>(read(263)*1);
    patch.modulation[18].source=static_cast<std::decay_t<decltype(patch.modulation[18].source)>>(read(264)*1);
    patch.modulation[18].destination=static_cast<std::decay_t<decltype(patch.modulation[18].destination)>>(read(265)*1);
    patch.modulation[18].amount=static_cast<std::decay_t<decltype(patch.modulation[18].amount)>>(read(266)*1);
    patch.modulation[19].source=static_cast<std::decay_t<decltype(patch.modulation[19].source)>>(read(267)*1);
    patch.modulation[19].destination=static_cast<std::decay_t<decltype(patch.modulation[19].destination)>>(read(268)*1);
    patch.modulation[19].amount=static_cast<std::decay_t<decltype(patch.modulation[19].amount)>>(read(269)*1);
    patch.modulation[20].source=static_cast<std::decay_t<decltype(patch.modulation[20].source)>>(read(270)*1);
    patch.modulation[20].destination=static_cast<std::decay_t<decltype(patch.modulation[20].destination)>>(read(271)*1);
    patch.modulation[20].amount=static_cast<std::decay_t<decltype(patch.modulation[20].amount)>>(read(272)*1);
    patch.modulation[21].source=static_cast<std::decay_t<decltype(patch.modulation[21].source)>>(read(273)*1);
    patch.modulation[21].destination=static_cast<std::decay_t<decltype(patch.modulation[21].destination)>>(read(274)*1);
    patch.modulation[21].amount=static_cast<std::decay_t<decltype(patch.modulation[21].amount)>>(read(275)*1);
    patch.modulation[22].source=static_cast<std::decay_t<decltype(patch.modulation[22].source)>>(read(276)*1);
    patch.modulation[22].destination=static_cast<std::decay_t<decltype(patch.modulation[22].destination)>>(read(277)*1);
    patch.modulation[22].amount=static_cast<std::decay_t<decltype(patch.modulation[22].amount)>>(read(278)*1);
    patch.modulation[23].source=static_cast<std::decay_t<decltype(patch.modulation[23].source)>>(read(279)*1);
    patch.modulation[23].destination=static_cast<std::decay_t<decltype(patch.modulation[23].destination)>>(read(280)*1);
    patch.modulation[23].amount=static_cast<std::decay_t<decltype(patch.modulation[23].amount)>>(read(281)*1);
    patch.modulation[24].source=static_cast<std::decay_t<decltype(patch.modulation[24].source)>>(read(282)*1);
    patch.modulation[24].destination=static_cast<std::decay_t<decltype(patch.modulation[24].destination)>>(read(283)*1);
    patch.modulation[24].amount=static_cast<std::decay_t<decltype(patch.modulation[24].amount)>>(read(284)*1);
    patch.modulation[25].source=static_cast<std::decay_t<decltype(patch.modulation[25].source)>>(read(285)*1);
    patch.modulation[25].destination=static_cast<std::decay_t<decltype(patch.modulation[25].destination)>>(read(286)*1);
    patch.modulation[25].amount=static_cast<std::decay_t<decltype(patch.modulation[25].amount)>>(read(287)*1);
    patch.modulation[26].source=static_cast<std::decay_t<decltype(patch.modulation[26].source)>>(read(288)*1);
    patch.modulation[26].destination=static_cast<std::decay_t<decltype(patch.modulation[26].destination)>>(read(289)*1);
    patch.modulation[26].amount=static_cast<std::decay_t<decltype(patch.modulation[26].amount)>>(read(290)*1);
    patch.modulation[27].source=static_cast<std::decay_t<decltype(patch.modulation[27].source)>>(read(291)*1);
    patch.modulation[27].destination=static_cast<std::decay_t<decltype(patch.modulation[27].destination)>>(read(292)*1);
    patch.modulation[27].amount=static_cast<std::decay_t<decltype(patch.modulation[27].amount)>>(read(293)*1);
    patch.modulation[28].source=static_cast<std::decay_t<decltype(patch.modulation[28].source)>>(read(294)*1);
    patch.modulation[28].destination=static_cast<std::decay_t<decltype(patch.modulation[28].destination)>>(read(295)*1);
    patch.modulation[28].amount=static_cast<std::decay_t<decltype(patch.modulation[28].amount)>>(read(296)*1);
    patch.modulation[29].source=static_cast<std::decay_t<decltype(patch.modulation[29].source)>>(read(297)*1);
    patch.modulation[29].destination=static_cast<std::decay_t<decltype(patch.modulation[29].destination)>>(read(298)*1);
    patch.modulation[29].amount=static_cast<std::decay_t<decltype(patch.modulation[29].amount)>>(read(299)*1);
    patch.modulation[30].source=static_cast<std::decay_t<decltype(patch.modulation[30].source)>>(read(300)*1);
    patch.modulation[30].destination=static_cast<std::decay_t<decltype(patch.modulation[30].destination)>>(read(301)*1);
    patch.modulation[30].amount=static_cast<std::decay_t<decltype(patch.modulation[30].amount)>>(read(302)*1);
    patch.modulation[31].source=static_cast<std::decay_t<decltype(patch.modulation[31].source)>>(read(303)*1);
    patch.modulation[31].destination=static_cast<std::decay_t<decltype(patch.modulation[31].destination)>>(read(304)*1);
    patch.modulation[31].amount=static_cast<std::decay_t<decltype(patch.modulation[31].amount)>>(read(305)*1);
    patch.ti2ClassicFilters=static_cast<std::decay_t<decltype(patch.ti2ClassicFilters)>>(read(1000)*1);
    patch.ti2Serial6=static_cast<std::decay_t<decltype(patch.ti2Serial6)>>(read(1001)*1);
    patch.analogDriveRaw=static_cast<std::decay_t<decltype(patch.analogDriveRaw)>>(read(1002)*1);
}
inline std::vector<float> valuesForPatch(const virion::Patch& patch) {
    std::vector<float> values(kParamCount);
    values[0]=float(double(patch.gain)/0.01);
    values[1]=50;
    values[2]=50;
    values[3]=50;
    values[4]=0;
    values[5]=50;
    values[6]=50;
    values[7]=0;
    values[8]=100;
    values[9]=float(double(patch.ti2Amplitude)/1);
    values[10]=float(double(patch.ti2AmplitudeControls[0])/1);
    values[11]=float(double(patch.ti2AmplitudeControls[1])/1);
    values[12]=float(double(patch.ti2AmplitudeControls[2])/1);
    values[13]=float(double(patch.ti2AmplitudeControls[3])/1);
    values[14]=float(double(patch.ti2AmplitudeControls[4])/1);
    values[15]=float(double(patch.subWaveform)/1);
    values[16]=float(double(patch.amplitudeVelocityAmount)/0.01);
    values[17]=float(double(patch.wavetableIds[0])/1);
    values[18]=float(double(patch.wavetablePositions[0])/0.01);
    values[19]=float(double(patch.wavetableInterpolation[0])/1);
    values[20]=float(double(patch.classicWaveIds[0])/1);
    values[21]=float(double(patch.classicShapes[0])/0.01);
    values[22]=float(double(patch.wavetableIds[1])/1);
    values[23]=float(double(patch.wavetablePositions[1])/0.01);
    values[24]=float(double(patch.wavetableInterpolation[1])/1);
    values[25]=float(double(patch.classicWaveIds[1])/1);
    values[26]=float(double(patch.classicShapes[1])/0.01);
    values[27]=float(double(patch.wavetableIds[2])/1);
    values[28]=float(double(patch.wavetablePositions[2])/0.01);
    values[29]=float(double(patch.wavetableInterpolation[2])/1);
    values[30]=float(double(patch.classicWaveIds[2])/1);
    values[31]=float(double(patch.classicShapes[2])/0.01);
    values[32]=float(double(patch.oscillator3)/1);
    values[33]=float(double(patch.oscillator3Level)/0.01);
    values[34]=float(double(patch.oscillator3Semitones)/1);
    values[35]=float(double(patch.oscillator3DetuneCents)/1);
    values[36]=float(double(patch.ringModLevel)/0.01);
    values[37]=float(double(patch.oscillator12Level)/0.01);
    values[38]=float(double(patch.fmMode)/1);
    values[39]=float(double(patch.fmAmount)/1);
    values[40]=float(double(patch.oscillatorSync)/1);
    values[41]=float(double(patch.arpeggiator.mode)/1);
    values[42]=float(double(patch.arpeggiator.pattern)/1);
    values[43]=float(double(patch.arpeggiator.octaves)/1);
    values[44]=float(double(patch.arpeggiator.clock)/1);
    values[45]=float(double(patch.arpeggiator.noteLength)/1);
    values[46]=float(double(patch.arpeggiator.swing)/1);
    values[47]=float(double(patch.arpeggiator.userLength)/1);
    values[48]=float(double(patch.arpeggiator.hold)/1);
    values[49]=float(double(patch.arpeggiator.tempoSync)/1);
    values[50]=float(double(patch.arpeggiator.tempo)/1);
    values[51]=float(double(patch.arpeggiator.steps[0].length)/1);
    values[52]=float(double(patch.arpeggiator.steps[0].velocity)/1);
    values[53]=float(double(patch.arpeggiator.steps[0].enabled)/1);
    values[54]=float(double(patch.arpeggiator.steps[1].length)/1);
    values[55]=float(double(patch.arpeggiator.steps[1].velocity)/1);
    values[56]=float(double(patch.arpeggiator.steps[1].enabled)/1);
    values[57]=float(double(patch.arpeggiator.steps[2].length)/1);
    values[58]=float(double(patch.arpeggiator.steps[2].velocity)/1);
    values[59]=float(double(patch.arpeggiator.steps[2].enabled)/1);
    values[60]=float(double(patch.arpeggiator.steps[3].length)/1);
    values[61]=float(double(patch.arpeggiator.steps[3].velocity)/1);
    values[62]=float(double(patch.arpeggiator.steps[3].enabled)/1);
    values[63]=float(double(patch.arpeggiator.steps[4].length)/1);
    values[64]=float(double(patch.arpeggiator.steps[4].velocity)/1);
    values[65]=float(double(patch.arpeggiator.steps[4].enabled)/1);
    values[66]=float(double(patch.arpeggiator.steps[5].length)/1);
    values[67]=float(double(patch.arpeggiator.steps[5].velocity)/1);
    values[68]=float(double(patch.arpeggiator.steps[5].enabled)/1);
    values[69]=float(double(patch.arpeggiator.steps[6].length)/1);
    values[70]=float(double(patch.arpeggiator.steps[6].velocity)/1);
    values[71]=float(double(patch.arpeggiator.steps[6].enabled)/1);
    values[72]=float(double(patch.arpeggiator.steps[7].length)/1);
    values[73]=float(double(patch.arpeggiator.steps[7].velocity)/1);
    values[74]=float(double(patch.arpeggiator.steps[7].enabled)/1);
    values[75]=float(double(patch.arpeggiator.steps[8].length)/1);
    values[76]=float(double(patch.arpeggiator.steps[8].velocity)/1);
    values[77]=float(double(patch.arpeggiator.steps[8].enabled)/1);
    values[78]=float(double(patch.arpeggiator.steps[9].length)/1);
    values[79]=float(double(patch.arpeggiator.steps[9].velocity)/1);
    values[80]=float(double(patch.arpeggiator.steps[9].enabled)/1);
    values[81]=float(double(patch.arpeggiator.steps[10].length)/1);
    values[82]=float(double(patch.arpeggiator.steps[10].velocity)/1);
    values[83]=float(double(patch.arpeggiator.steps[10].enabled)/1);
    values[84]=float(double(patch.arpeggiator.steps[11].length)/1);
    values[85]=float(double(patch.arpeggiator.steps[11].velocity)/1);
    values[86]=float(double(patch.arpeggiator.steps[11].enabled)/1);
    values[87]=float(double(patch.arpeggiator.steps[12].length)/1);
    values[88]=float(double(patch.arpeggiator.steps[12].velocity)/1);
    values[89]=float(double(patch.arpeggiator.steps[12].enabled)/1);
    values[90]=float(double(patch.arpeggiator.steps[13].length)/1);
    values[91]=float(double(patch.arpeggiator.steps[13].velocity)/1);
    values[92]=float(double(patch.arpeggiator.steps[13].enabled)/1);
    values[93]=float(double(patch.arpeggiator.steps[14].length)/1);
    values[94]=float(double(patch.arpeggiator.steps[14].velocity)/1);
    values[95]=float(double(patch.arpeggiator.steps[14].enabled)/1);
    values[96]=float(double(patch.arpeggiator.steps[15].length)/1);
    values[97]=float(double(patch.arpeggiator.steps[15].velocity)/1);
    values[98]=float(double(patch.arpeggiator.steps[15].enabled)/1);
    values[99]=float(double(patch.arpeggiator.steps[16].length)/1);
    values[100]=float(double(patch.arpeggiator.steps[16].velocity)/1);
    values[101]=float(double(patch.arpeggiator.steps[16].enabled)/1);
    values[102]=float(double(patch.arpeggiator.steps[17].length)/1);
    values[103]=float(double(patch.arpeggiator.steps[17].velocity)/1);
    values[104]=float(double(patch.arpeggiator.steps[17].enabled)/1);
    values[105]=float(double(patch.arpeggiator.steps[18].length)/1);
    values[106]=float(double(patch.arpeggiator.steps[18].velocity)/1);
    values[107]=float(double(patch.arpeggiator.steps[18].enabled)/1);
    values[108]=float(double(patch.arpeggiator.steps[19].length)/1);
    values[109]=float(double(patch.arpeggiator.steps[19].velocity)/1);
    values[110]=float(double(patch.arpeggiator.steps[19].enabled)/1);
    values[111]=float(double(patch.arpeggiator.steps[20].length)/1);
    values[112]=float(double(patch.arpeggiator.steps[20].velocity)/1);
    values[113]=float(double(patch.arpeggiator.steps[20].enabled)/1);
    values[114]=float(double(patch.arpeggiator.steps[21].length)/1);
    values[115]=float(double(patch.arpeggiator.steps[21].velocity)/1);
    values[116]=float(double(patch.arpeggiator.steps[21].enabled)/1);
    values[117]=float(double(patch.arpeggiator.steps[22].length)/1);
    values[118]=float(double(patch.arpeggiator.steps[22].velocity)/1);
    values[119]=float(double(patch.arpeggiator.steps[22].enabled)/1);
    values[120]=float(double(patch.arpeggiator.steps[23].length)/1);
    values[121]=float(double(patch.arpeggiator.steps[23].velocity)/1);
    values[122]=float(double(patch.arpeggiator.steps[23].enabled)/1);
    values[123]=float(double(patch.arpeggiator.steps[24].length)/1);
    values[124]=float(double(patch.arpeggiator.steps[24].velocity)/1);
    values[125]=float(double(patch.arpeggiator.steps[24].enabled)/1);
    values[126]=float(double(patch.arpeggiator.steps[25].length)/1);
    values[127]=float(double(patch.arpeggiator.steps[25].velocity)/1);
    values[128]=float(double(patch.arpeggiator.steps[25].enabled)/1);
    values[129]=float(double(patch.arpeggiator.steps[26].length)/1);
    values[130]=float(double(patch.arpeggiator.steps[26].velocity)/1);
    values[131]=float(double(patch.arpeggiator.steps[26].enabled)/1);
    values[132]=float(double(patch.arpeggiator.steps[27].length)/1);
    values[133]=float(double(patch.arpeggiator.steps[27].velocity)/1);
    values[134]=float(double(patch.arpeggiator.steps[27].enabled)/1);
    values[135]=float(double(patch.arpeggiator.steps[28].length)/1);
    values[136]=float(double(patch.arpeggiator.steps[28].velocity)/1);
    values[137]=float(double(patch.arpeggiator.steps[28].enabled)/1);
    values[138]=float(double(patch.arpeggiator.steps[29].length)/1);
    values[139]=float(double(patch.arpeggiator.steps[29].velocity)/1);
    values[140]=float(double(patch.arpeggiator.steps[29].enabled)/1);
    values[141]=float(double(patch.arpeggiator.steps[30].length)/1);
    values[142]=float(double(patch.arpeggiator.steps[30].velocity)/1);
    values[143]=float(double(patch.arpeggiator.steps[30].enabled)/1);
    values[144]=float(double(patch.arpeggiator.steps[31].length)/1);
    values[145]=float(double(patch.arpeggiator.steps[31].velocity)/1);
    values[146]=float(double(patch.arpeggiator.steps[31].enabled)/1);
    values[147]=float(double(patch.unison)/1);
    values[148]=float(double(patch.unisonDetuneCents)/1);
    values[149]=float(double(patch.unisonStereoSpread)/0.01);
    values[150]=float(double(patch.unisonPhaseSpread)/0.01);
    values[151]=float(double(patch.oscillator1)/1);
    values[152]=float(double(patch.oscillator2)/1);
    values[153]=float(double(patch.oscillatorMix)/0.01);
    values[154]=float(double(patch.detuneCents)/1);
    values[155]=float(double(patch.pulseWidth)/0.01);
    values[156]=float(double(patch.subLevel)/0.01);
    values[157]=float(double(patch.noiseLevel)/0.01);
    values[158]=float(double(patch.oscillator1Semitones)/1);
    values[159]=float(double(patch.oscillator2Semitones)/1);
    values[160]=float(double(patch.pulseWidth2)/0.01);
    values[161]=float(double(patch.cutoffHz)/1);
    values[162]=float(double(patch.resonanceQ)/1);
    values[163]=float(double(patch.filter1Mode)/1);
    values[164]=float(double(patch.filter2Mode)/1);
    values[165]=float(double(patch.cutoff2Hz)/1);
    values[166]=float(double(patch.resonance2Q)/1);
    values[167]=float(double(patch.filterRouting)/1);
    values[168]=float(double(patch.filterBalance)/0.01);
    values[169]=float(double(patch.filterEnvelopeOctaves)/1);
    values[170]=float(double(patch.keyTracking)/0.01);
    values[171]=float(double(patch.velocityToCutoff)/1);
    values[172]=float(double(patch.pan)/0.01);
    values[173]=float(double(patch.effects.drive)/1);
    values[174]=float(double(patch.effects.distortionMix)/0.01);
    values[175]=float(double(patch.effects.chorusRateHz)/1);
    values[176]=float(double(patch.effects.chorusDepthMs)/1);
    values[177]=float(double(patch.effects.chorusMix)/0.01);
    values[178]=float(double(patch.effects.delaySeconds)/0.001);
    values[179]=float(double(patch.effects.delayFeedback)/0.01);
    values[180]=float(double(patch.effects.delayMix)/0.01);
    values[181]=float(double(patch.effects.delaySync)/1);
    values[182]=float(double(patch.effects.delayBeats)/1);
    values[183]=float(double(patch.effects.reverbSize)/0.01);
    values[184]=float(double(patch.effects.reverbDamping)/0.01);
    values[185]=float(double(patch.effects.reverbMix)/0.01);
    values[186]=float(double(patch.amplitude.attack)/0.001);
    values[187]=float(double(patch.amplitude.decay)/0.001);
    values[188]=float(double(patch.amplitude.sustain)/0.01);
    values[189]=float(double(patch.amplitude.release)/0.001);
    values[190]=float(double(patch.filterEnvelope.attack)/0.001);
    values[191]=float(double(patch.filterEnvelope.decay)/0.001);
    values[192]=float(double(patch.filterEnvelope.sustain)/0.01);
    values[193]=float(double(patch.filterEnvelope.release)/0.001);
    values[194]=float(double(patch.modulationEnvelopes[0].attack)/0.001);
    values[195]=float(double(patch.modulationEnvelopes[0].decay)/0.001);
    values[196]=float(double(patch.modulationEnvelopes[0].sustain)/0.01);
    values[197]=float(double(patch.modulationEnvelopes[0].release)/0.001);
    values[198]=float(double(patch.lfos[0].waveform)/1);
    values[199]=float(double(patch.lfos[0].rateHz)/1);
    values[200]=float(double(patch.lfos[0].tempoSync)/1);
    values[201]=float(double(patch.lfos[0].beatsPerCycle)/1);
    values[202]=float(double(patch.modulationEnvelopes[1].attack)/0.001);
    values[203]=float(double(patch.modulationEnvelopes[1].decay)/0.001);
    values[204]=float(double(patch.modulationEnvelopes[1].sustain)/0.01);
    values[205]=float(double(patch.modulationEnvelopes[1].release)/0.001);
    values[206]=float(double(patch.lfos[1].waveform)/1);
    values[207]=float(double(patch.lfos[1].rateHz)/1);
    values[208]=float(double(patch.lfos[1].tempoSync)/1);
    values[209]=float(double(patch.lfos[1].beatsPerCycle)/1);
    values[210]=float(double(patch.modulation[0].source)/1);
    values[211]=float(double(patch.modulation[0].destination)/1);
    values[212]=float(double(patch.modulation[0].amount)/1);
    values[213]=float(double(patch.modulation[1].source)/1);
    values[214]=float(double(patch.modulation[1].destination)/1);
    values[215]=float(double(patch.modulation[1].amount)/1);
    values[216]=float(double(patch.modulation[2].source)/1);
    values[217]=float(double(patch.modulation[2].destination)/1);
    values[218]=float(double(patch.modulation[2].amount)/1);
    values[219]=float(double(patch.modulation[3].source)/1);
    values[220]=float(double(patch.modulation[3].destination)/1);
    values[221]=float(double(patch.modulation[3].amount)/1);
    values[222]=float(double(patch.modulation[4].source)/1);
    values[223]=float(double(patch.modulation[4].destination)/1);
    values[224]=float(double(patch.modulation[4].amount)/1);
    values[225]=float(double(patch.modulation[5].source)/1);
    values[226]=float(double(patch.modulation[5].destination)/1);
    values[227]=float(double(patch.modulation[5].amount)/1);
    values[228]=float(double(patch.modulation[6].source)/1);
    values[229]=float(double(patch.modulation[6].destination)/1);
    values[230]=float(double(patch.modulation[6].amount)/1);
    values[231]=float(double(patch.modulation[7].source)/1);
    values[232]=float(double(patch.modulation[7].destination)/1);
    values[233]=float(double(patch.modulation[7].amount)/1);
    values[234]=float(double(patch.modulation[8].source)/1);
    values[235]=float(double(patch.modulation[8].destination)/1);
    values[236]=float(double(patch.modulation[8].amount)/1);
    values[237]=float(double(patch.modulation[9].source)/1);
    values[238]=float(double(patch.modulation[9].destination)/1);
    values[239]=float(double(patch.modulation[9].amount)/1);
    values[240]=float(double(patch.modulation[10].source)/1);
    values[241]=float(double(patch.modulation[10].destination)/1);
    values[242]=float(double(patch.modulation[10].amount)/1);
    values[243]=float(double(patch.modulation[11].source)/1);
    values[244]=float(double(patch.modulation[11].destination)/1);
    values[245]=float(double(patch.modulation[11].amount)/1);
    values[246]=float(double(patch.modulation[12].source)/1);
    values[247]=float(double(patch.modulation[12].destination)/1);
    values[248]=float(double(patch.modulation[12].amount)/1);
    values[249]=float(double(patch.modulation[13].source)/1);
    values[250]=float(double(patch.modulation[13].destination)/1);
    values[251]=float(double(patch.modulation[13].amount)/1);
    values[252]=float(double(patch.modulation[14].source)/1);
    values[253]=float(double(patch.modulation[14].destination)/1);
    values[254]=float(double(patch.modulation[14].amount)/1);
    values[255]=float(double(patch.modulation[15].source)/1);
    values[256]=float(double(patch.modulation[15].destination)/1);
    values[257]=float(double(patch.modulation[15].amount)/1);
    values[258]=float(double(patch.modulation[16].source)/1);
    values[259]=float(double(patch.modulation[16].destination)/1);
    values[260]=float(double(patch.modulation[16].amount)/1);
    values[261]=float(double(patch.modulation[17].source)/1);
    values[262]=float(double(patch.modulation[17].destination)/1);
    values[263]=float(double(patch.modulation[17].amount)/1);
    values[264]=float(double(patch.modulation[18].source)/1);
    values[265]=float(double(patch.modulation[18].destination)/1);
    values[266]=float(double(patch.modulation[18].amount)/1);
    values[267]=float(double(patch.modulation[19].source)/1);
    values[268]=float(double(patch.modulation[19].destination)/1);
    values[269]=float(double(patch.modulation[19].amount)/1);
    values[270]=float(double(patch.modulation[20].source)/1);
    values[271]=float(double(patch.modulation[20].destination)/1);
    values[272]=float(double(patch.modulation[20].amount)/1);
    values[273]=float(double(patch.modulation[21].source)/1);
    values[274]=float(double(patch.modulation[21].destination)/1);
    values[275]=float(double(patch.modulation[21].amount)/1);
    values[276]=float(double(patch.modulation[22].source)/1);
    values[277]=float(double(patch.modulation[22].destination)/1);
    values[278]=float(double(patch.modulation[22].amount)/1);
    values[279]=float(double(patch.modulation[23].source)/1);
    values[280]=float(double(patch.modulation[23].destination)/1);
    values[281]=float(double(patch.modulation[23].amount)/1);
    values[282]=float(double(patch.modulation[24].source)/1);
    values[283]=float(double(patch.modulation[24].destination)/1);
    values[284]=float(double(patch.modulation[24].amount)/1);
    values[285]=float(double(patch.modulation[25].source)/1);
    values[286]=float(double(patch.modulation[25].destination)/1);
    values[287]=float(double(patch.modulation[25].amount)/1);
    values[288]=float(double(patch.modulation[26].source)/1);
    values[289]=float(double(patch.modulation[26].destination)/1);
    values[290]=float(double(patch.modulation[26].amount)/1);
    values[291]=float(double(patch.modulation[27].source)/1);
    values[292]=float(double(patch.modulation[27].destination)/1);
    values[293]=float(double(patch.modulation[27].amount)/1);
    values[294]=float(double(patch.modulation[28].source)/1);
    values[295]=float(double(patch.modulation[28].destination)/1);
    values[296]=float(double(patch.modulation[28].amount)/1);
    values[297]=float(double(patch.modulation[29].source)/1);
    values[298]=float(double(patch.modulation[29].destination)/1);
    values[299]=float(double(patch.modulation[29].amount)/1);
    values[300]=float(double(patch.modulation[30].source)/1);
    values[301]=float(double(patch.modulation[30].destination)/1);
    values[302]=float(double(patch.modulation[30].amount)/1);
    values[303]=float(double(patch.modulation[31].source)/1);
    values[304]=float(double(patch.modulation[31].destination)/1);
    values[305]=float(double(patch.modulation[31].amount)/1);
    values[306]=0;
    values[307]=0.5;
    values[308]=0.5;
    values[309]=0.5;
    values[310]=0.5;
    values[311]=0.5;
    values[312]=0.5;
    values[313]=0.5;
    values[314]=0.5;
    values[315]=0.5;
    values[316]=0.5;
    values[317]=0.5;
    values[318]=0.5;
    values[319]=0.5;
    values[320]=0.5;
    values[321]=0.5;
    values[322]=0.5;
    values[323]=0.5;
    values[324]=0.5;
    values[325]=0.5;
    values[326]=0.5;
    values[327]=0.5;
    values[328]=0.5;
    values[329]=0.5;
    values[330]=0.5;
    values[331]=0.5;
    values[332]=0.5;
    values[333]=0.5;
    values[334]=0.5;
    values[335]=0.5;
    values[336]=0.5;
    values[337]=0.5;
    values[338]=0.5;
    values[339]=0.5;
    values[340]=0.5;
    values[341]=0.5;
    values[342]=0.5;
    values[343]=0.5;
    values[344]=0.5;
    values[345]=0.5;
    values[346]=0.5;
    values[347]=0.5;
    values[348]=0.5;
    values[349]=0.5;
    values[350]=0.5;
    values[351]=0.5;
    values[352]=0.5;
    values[353]=0.5;
    values[354]=0.5;
    values[355]=0.5;
    values[356]=0.5;
    values[357]=0.5;
    values[358]=0.5;
    values[359]=0.5;
    values[360]=0.5;
    values[361]=0.5;
    values[362]=0.5;
    values[363]=0.5;
    values[364]=0.5;
    values[365]=0.5;
    values[366]=0.5;
    values[367]=0.5;
    values[368]=0.5;
    values[369]=0.5;
    values[370]=0.5;
    values[371]=0.5;
    values[372]=0.5;
    values[373]=0.5;
    values[374]=0.5;
    values[375]=0.5;
    values[376]=0.5;
    values[377]=0.5;
    values[378]=0.5;
    values[379]=0.5;
    values[380]=0.5;
    values[381]=0.5;
    values[382]=0.5;
    values[383]=0.5;
    values[384]=0.5;
    values[385]=0.5;
    values[386]=0.5;
    values[387]=0.5;
    values[388]=0.5;
    values[389]=0.5;
    values[390]=0.5;
    values[391]=0.5;
    values[392]=0.5;
    values[393]=0.5;
    values[394]=0.5;
    values[395]=0.5;
    values[396]=0.5;
    values[397]=0.5;
    values[398]=0.5;
    values[399]=0.5;
    values[400]=0.5;
    values[401]=0.5;
    values[402]=0.5;
    values[403]=0.5;
    values[404]=0.5;
    values[405]=0.5;
    values[406]=0.5;
    values[407]=0.5;
    values[408]=0.5;
    values[409]=0.5;
    values[410]=0.5;
    values[411]=0.5;
    values[412]=0.5;
    values[413]=0.5;
    values[414]=0.5;
    values[415]=0.5;
    values[416]=0.5;
    values[417]=0.5;
    values[418]=0.5;
    values[419]=0.5;
    values[420]=0.5;
    values[421]=0.5;
    values[422]=0.5;
    values[423]=0.5;
    values[424]=0.5;
    values[425]=0.5;
    values[426]=0.5;
    values[427]=0.5;
    values[428]=0.5;
    values[429]=0.5;
    values[430]=0.5;
    values[431]=0.5;
    values[432]=0.5;
    values[433]=0.5;
    values[434]=0.5;
    values[435]=0.5;
    values[436]=0.5;
    values[437]=0.5;
    values[438]=0.5;
    values[439]=0.5;
    values[440]=0.5;
    values[441]=0.5;
    values[442]=0.5;
    values[443]=0.5;
    values[444]=0.5;
    values[445]=0.5;
    values[446]=0.5;
    values[447]=0.5;
    values[448]=0.5;
    values[449]=0.5;
    values[450]=0.5;
    values[451]=0.5;
    values[452]=0.5;
    values[453]=0.5;
    values[454]=0.5;
    values[455]=0.5;
    values[456]=0.5;
    values[457]=0.5;
    values[458]=0.5;
    values[459]=0.5;
    values[460]=0.5;
    values[461]=0.5;
    values[462]=0.5;
    values[463]=0.5;
    values[464]=0.5;
    values[465]=0.5;
    values[466]=0.5;
    values[467]=0.5;
    values[468]=0.5;
    values[469]=0.5;
    values[470]=0.5;
    values[471]=0.5;
    values[472]=0.5;
    values[473]=0.5;
    values[474]=0.5;
    values[475]=0.5;
    values[476]=0.5;
    values[477]=0.5;
    values[478]=0.5;
    values[479]=0.5;
    values[480]=0.5;
    values[481]=0.5;
    values[482]=0.5;
    values[483]=0.5;
    values[484]=0.5;
    values[485]=0.5;
    values[486]=0.5;
    values[487]=0.5;
    values[488]=0.5;
    values[489]=0.5;
    values[490]=0.5;
    values[491]=0.5;
    values[492]=0.5;
    values[493]=0.5;
    values[494]=0.5;
    values[495]=0.5;
    values[496]=0.5;
    values[497]=0.5;
    values[498]=0.5;
    values[499]=0.5;
    values[500]=0.5;
    values[501]=0.5;
    values[502]=0.5;
    values[503]=0.5;
    values[504]=0.5;
    values[505]=0.5;
    values[506]=0.5;
    values[507]=0.5;
    values[508]=0.5;
    values[509]=0.5;
    values[510]=0.5;
    values[511]=0.5;
    values[512]=0.5;
    values[513]=0.5;
    values[514]=0.5;
    values[515]=0.5;
    values[516]=0.5;
    values[517]=0.5;
    values[518]=0.5;
    values[519]=0.5;
    values[520]=0.5;
    values[521]=0.5;
    values[522]=0.5;
    values[523]=0.5;
    values[524]=0.5;
    values[525]=0.5;
    values[526]=0.5;
    values[527]=0.5;
    values[528]=0.5;
    values[529]=0.5;
    values[530]=0.5;
    values[531]=0.5;
    values[532]=0.5;
    values[533]=0.5;
    values[534]=0.5;
    values[535]=0.5;
    values[536]=0.5;
    values[537]=0.5;
    values[538]=0.5;
    values[539]=0.5;
    values[540]=0.5;
    values[541]=0.5;
    values[542]=0.5;
    values[543]=0.5;
    values[544]=0.5;
    values[545]=0.5;
    values[546]=0.5;
    values[547]=0.5;
    values[548]=0.5;
    values[549]=0.5;
    values[550]=0.5;
    values[551]=0.5;
    values[552]=0.5;
    values[553]=0.5;
    values[554]=0.5;
    values[555]=0.5;
    values[556]=0.5;
    values[557]=0.5;
    values[558]=0.5;
    values[559]=0.5;
    values[560]=0.5;
    values[561]=0.5;
    values[562]=0.5;
    values[563]=0.5;
    values[564]=0.5;
    values[565]=0.5;
    values[566]=0.5;
    values[567]=0.5;
    values[568]=0.5;
    values[569]=0.5;
    values[570]=0.5;
    values[571]=0.5;
    values[572]=0.5;
    values[573]=0.5;
    values[574]=0.5;
    values[575]=0.5;
    values[576]=0.5;
    values[577]=0.5;
    values[578]=0.5;
    values[579]=0.5;
    values[580]=0.5;
    values[581]=0.5;
    values[582]=0.5;
    values[583]=0.5;
    values[584]=0.5;
    values[585]=0.5;
    values[586]=0.5;
    values[587]=0.5;
    values[588]=0.5;
    values[589]=0.5;
    values[590]=0.5;
    values[591]=0.5;
    values[592]=0.5;
    values[593]=0.5;
    values[594]=0.5;
    values[595]=0.5;
    values[596]=0.5;
    values[597]=0.5;
    values[598]=0.5;
    values[599]=0.5;
    values[600]=0.5;
    values[601]=0.5;
    values[602]=0.5;
    values[603]=0.5;
    values[604]=0.5;
    values[605]=0.5;
    values[606]=0.5;
    values[607]=0.5;
    values[608]=0.5;
    values[609]=0.5;
    values[610]=0.5;
    values[611]=0.5;
    values[612]=0.5;
    values[613]=0.5;
    values[614]=0.5;
    values[615]=0.5;
    values[616]=0.5;
    values[617]=0.5;
    values[618]=0.5;
    values[619]=0.5;
    values[620]=0.5;
    values[621]=0.5;
    values[622]=0.5;
    values[623]=0.5;
    values[624]=0.5;
    values[625]=0.5;
    values[626]=0.5;
    values[627]=0.5;
    values[628]=0.5;
    values[629]=0.5;
    values[630]=0.5;
    values[631]=0.5;
    values[632]=0.5;
    values[633]=0.5;
    values[634]=0.5;
    values[635]=0.5;
    values[636]=0.5;
    values[637]=0.5;
    values[638]=0.5;
    values[639]=0.5;
    values[640]=0.5;
    values[641]=0.5;
    values[642]=0.5;
    values[643]=0.5;
    values[644]=0.5;
    values[645]=0.5;
    values[646]=0.5;
    values[647]=0.5;
    values[648]=0.5;
    values[649]=0.5;
    values[650]=0.5;
    values[651]=0.5;
    values[652]=0.5;
    values[653]=0.5;
    values[654]=0.5;
    values[655]=0.5;
    values[656]=0.5;
    values[657]=0.5;
    values[658]=0.5;
    values[659]=0.5;
    values[660]=0.5;
    values[661]=0.5;
    values[662]=0.5;
    values[663]=0.5;
    values[664]=0.5;
    values[665]=0.5;
    values[666]=0.5;
    values[667]=0.5;
    values[668]=0.5;
    values[669]=0.5;
    values[670]=0.5;
    values[671]=0.5;
    values[672]=0.5;
    values[673]=0.5;
    values[674]=0.5;
    values[675]=0.5;
    values[676]=0.5;
    values[677]=0.5;
    values[678]=0.5;
    values[679]=0.5;
    values[680]=0.5;
    values[681]=0.5;
    values[682]=0.5;
    values[683]=0.5;
    values[684]=0.5;
    values[685]=0.5;
    values[686]=0.5;
    values[687]=0.5;
    values[688]=0.5;
    values[689]=0.5;
    values[690]=0.5;
    values[691]=0.5;
    values[692]=0.5;
    values[693]=0.5;
    values[694]=0.5;
    values[695]=0.5;
    values[696]=0.5;
    values[697]=0.5;
    values[698]=0.5;
    values[699]=0.5;
    values[700]=0.5;
    values[701]=0.5;
    values[702]=0.5;
    values[703]=0.5;
    values[704]=0.5;
    values[705]=0.5;
    values[706]=0.5;
    values[707]=0.5;
    values[708]=0.5;
    values[709]=0.5;
    values[710]=0.5;
    values[711]=0.5;
    values[712]=0.5;
    values[713]=0.5;
    values[714]=0.5;
    values[715]=0.5;
    values[716]=0.5;
    values[717]=0.5;
    values[718]=0.5;
    values[719]=0.5;
    values[720]=0.5;
    values[721]=0.5;
    values[722]=0.5;
    values[723]=0.5;
    values[724]=0.5;
    values[725]=0.5;
    values[726]=0.5;
    values[727]=0.5;
    values[728]=0.5;
    values[729]=0.5;
    values[730]=0.5;
    values[731]=0.5;
    values[732]=0.5;
    values[733]=0.5;
    values[734]=0.5;
    values[735]=0.5;
    values[736]=0.5;
    values[737]=0.5;
    values[738]=0.5;
    values[739]=0.5;
    values[740]=0.5;
    values[741]=0.5;
    values[742]=0.5;
    values[743]=0.5;
    values[744]=0.5;
    values[745]=0.5;
    values[746]=0.5;
    values[747]=0.5;
    values[748]=0.5;
    values[749]=0.5;
    values[750]=0.5;
    values[751]=0.5;
    values[752]=0.5;
    values[753]=0.5;
    values[754]=0.5;
    values[755]=0.5;
    values[756]=0.5;
    values[757]=0.5;
    values[758]=0.5;
    values[759]=0.5;
    values[760]=0.5;
    values[761]=0.5;
    values[762]=0.5;
    values[763]=0.5;
    values[764]=0.5;
    values[765]=0.5;
    values[766]=0.5;
    values[767]=0.5;
    values[768]=0.5;
    values[769]=0.5;
    values[770]=0.5;
    values[771]=0.5;
    values[772]=0.5;
    values[773]=0.5;
    values[774]=0.5;
    values[775]=0.5;
    values[776]=0.5;
    values[777]=0.5;
    values[778]=0.5;
    values[779]=0.5;
    values[780]=0.5;
    values[781]=0.5;
    values[782]=0.5;
    values[783]=0.5;
    values[784]=0.5;
    values[785]=0.5;
    values[786]=0.5;
    values[787]=0.5;
    values[788]=0.5;
    values[789]=0.5;
    values[790]=0.5;
    values[791]=0.5;
    values[792]=0.5;
    values[793]=0.5;
    values[794]=0.5;
    values[795]=0.5;
    values[796]=0.5;
    values[797]=0.5;
    values[798]=0.5;
    values[799]=0.5;
    values[800]=0.5;
    values[801]=0.5;
    values[802]=0.5;
    values[803]=0.5;
    values[804]=0.5;
    values[805]=0.5;
    values[806]=0.5;
    values[807]=0.5;
    values[808]=0.5;
    values[809]=0.5;
    values[810]=0.5;
    values[811]=0.5;
    values[812]=0.5;
    values[813]=0.5;
    values[814]=0.5;
    values[815]=0.5;
    values[816]=0.5;
    values[817]=0.5;
    values[818]=0.5;
    values[819]=0.5;
    values[820]=0.5;
    values[821]=0.5;
    values[822]=0.5;
    values[823]=0.5;
    values[824]=0.5;
    values[825]=0.5;
    values[826]=0.5;
    values[827]=0.5;
    values[828]=0.5;
    values[829]=0.5;
    values[830]=0.5;
    values[831]=0.5;
    values[832]=0.5;
    values[833]=0.5;
    values[834]=0.5;
    values[835]=0.5;
    values[836]=0.5;
    values[837]=0.5;
    values[838]=0.5;
    values[839]=0.5;
    values[840]=0.5;
    values[841]=0.5;
    values[842]=0.5;
    values[843]=0.5;
    values[844]=0.5;
    values[845]=0.5;
    values[846]=0.5;
    values[847]=0.5;
    values[848]=0.5;
    values[849]=0.5;
    values[850]=0.5;
    values[851]=0.5;
    values[852]=0.5;
    values[853]=0.5;
    values[854]=0.5;
    values[855]=0.5;
    values[856]=0.5;
    values[857]=0.5;
    values[858]=0.5;
    values[859]=0.5;
    values[860]=0.5;
    values[861]=0.5;
    values[862]=0.5;
    values[863]=0.5;
    values[864]=0.5;
    values[865]=0.5;
    values[866]=0.5;
    values[867]=0.5;
    values[868]=0.5;
    values[869]=0.5;
    values[870]=0.5;
    values[871]=0.5;
    values[872]=0.5;
    values[873]=0.5;
    values[874]=0.5;
    values[875]=0.5;
    values[876]=0.5;
    values[877]=0.5;
    values[878]=0.5;
    values[879]=0.5;
    values[880]=0.5;
    values[881]=0.5;
    values[882]=0.5;
    values[883]=0.5;
    values[884]=0.5;
    values[885]=0.5;
    values[886]=0.5;
    values[887]=0.5;
    values[888]=0.5;
    values[889]=0.5;
    values[890]=0.5;
    values[891]=0.5;
    values[892]=0.5;
    values[893]=0.5;
    values[894]=0.5;
    values[895]=0.5;
    values[896]=0.5;
    values[897]=0.5;
    values[898]=0.5;
    values[899]=0.5;
    values[900]=0.5;
    values[901]=0.5;
    values[902]=0.5;
    values[903]=0.5;
    values[904]=0.5;
    values[905]=0.5;
    values[906]=0.5;
    values[907]=0.5;
    values[908]=0.5;
    values[909]=0.5;
    values[910]=0.5;
    values[911]=0.5;
    values[912]=0.5;
    values[913]=0.5;
    values[914]=0.5;
    values[915]=0.5;
    values[916]=0.5;
    values[917]=0.5;
    values[918]=0.5;
    values[919]=0.5;
    values[920]=0.5;
    values[921]=0.5;
    values[922]=0.5;
    values[923]=0.5;
    values[924]=0.5;
    values[925]=0.5;
    values[926]=0.5;
    values[927]=0.5;
    values[928]=0.5;
    values[929]=0.5;
    values[930]=0.5;
    values[931]=0.5;
    values[932]=0.5;
    values[933]=0.5;
    values[934]=0.5;
    values[935]=0.5;
    values[936]=0.5;
    values[937]=0.5;
    values[938]=0.5;
    values[939]=0.5;
    values[940]=0.5;
    values[941]=0.5;
    values[942]=0.5;
    values[943]=0.5;
    values[944]=0.5;
    values[945]=0.5;
    values[946]=0.5;
    values[947]=0.5;
    values[948]=0.5;
    values[949]=0.5;
    values[950]=0.5;
    values[951]=0.5;
    values[952]=0.5;
    values[953]=0.5;
    values[954]=0.5;
    values[955]=0.5;
    values[956]=0.5;
    values[957]=0.5;
    values[958]=0.5;
    values[959]=0.5;
    values[960]=0.5;
    values[961]=0.5;
    values[962]=0.5;
    values[963]=0.5;
    values[964]=0.5;
    values[965]=0.5;
    values[966]=0.5;
    values[967]=0.5;
    values[968]=0.5;
    values[969]=0.5;
    values[970]=0.5;
    values[971]=0.5;
    values[972]=0.5;
    values[973]=0.5;
    values[974]=0.5;
    values[975]=0.5;
    values[976]=0.5;
    values[977]=0.5;
    values[978]=0.5;
    values[979]=0;
    values[980]=0;
    values[981]=0;
    values[982]=0;
    values[983]=0;
    values[984]=0;
    values[985]=0;
    values[986]=0;
    values[987]=0;
    values[988]=0;
    values[989]=0;
    values[990]=0;
    values[991]=0;
    values[992]=0;
    values[993]=0;
    values[994]=0;
    values[995]=0;
    values[996]=0;
    values[997]=0;
    values[998]=0;
    values[999]=0;
    values[1000]=float(double(patch.ti2ClassicFilters)/1);
    values[1001]=float(double(patch.ti2Serial6)/1);
    values[1002]=float(double(patch.analogDriveRaw)/1);
    return values;
}
constexpr int kBrowserCategoryIndex=979;
constexpr int kBrowserPageIndex=980;
constexpr int kBrowserPreviousIndex=981;
constexpr int kBrowserNextIndex=982;
constexpr int kBrowserCurrentIndex=990;
constexpr int kBrowserCountIndex=991;
constexpr int kBrowserStatusIndex=992;
inline constexpr std::array<int,7> kBrowserRows{993,994,995,996,997,998,999};
inline constexpr std::array<int,7> kBrowserLoads{983,984,985,986,987,988,989};
constexpr int kArpPatternIndex=42;
inline constexpr std::array<int,96> kArpStepParameters{51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146};
