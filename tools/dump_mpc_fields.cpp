// Build-time inspection only: enumerate every serializable native patch field.
#include "../include/virion/preset_io.hpp"
#include <iostream>
#include <iomanip>
#include <type_traits>

template<class T> const char* choices() {
    using namespace virion;
    if constexpr(std::is_same_v<T,Waveform>)return "Sine|Saw|Pulse|Triangle|Wavetable|Classic";
    if constexpr(std::is_same_v<T,FilterMode>)return "LP12|LP24|HP12|HP24|Bandpass|Notch|Bypass";
    if constexpr(std::is_same_v<T,FilterRouting>)return "Serial|Parallel";
    if constexpr(std::is_same_v<T,SubWaveform>)return "Sine|Square|Triangle";
    if constexpr(std::is_same_v<T,FmMode>)return "Off|Linear|Exponential";
    if constexpr(std::is_same_v<T,UnisonCount>)return "1|2|3|4|5|6|7|8";
    if constexpr(std::is_same_v<T,ArpMode>)return "Off|Up|Down|Up Down|As Played|Random|Chord|Matrix";
    if constexpr(std::is_same_v<T,LfoWave>)return "Sine|Triangle|Saw|Square|Sample Hold";
    if constexpr(std::is_same_v<T,ModSource>)return "Off|LFO 1|LFO 2|Filter Env|Mod Env 1|Mod Env 2|Velocity|Key|Mod Wheel|Aftertouch|Amp Env|Arpeggiator";
    if constexpr(std::is_same_v<T,ModDestination>)return "Pitch|Cutoff 1|Cutoff 2|Pulse Width|Osc Mix|Amplitude|Pan|WT Position 1|WT Position 2|WT Position 3|Classic Shape 1|Classic Shape 2|Classic Shape 3";
    return "";
}
int main() {
    virion::Patch patch;patch.arpeggiator.pattern=0;
    std::cout << "[\n";bool first=true;
    virion::detail::visitPatch(patch,[&](const auto& name,const auto& field) {
        using T=std::decay_t<decltype(field)>;
        if(!first)std::cout << ",\n";first=false;
        std::cout << "{\"field\":" << std::quoted(std::string(name))
          << ",\"default\":" << std::setprecision(17) << double(field)
          << ",\"kind\":" << std::quoted(std::is_same_v<T,bool>?"bool":std::is_enum_v<T>?"choice":std::is_integral_v<T>?"int":"float")
          << ",\"choices\":" << std::quoted(choices<T>()) << "}";
    });
    std::cout << "\n]\n";
}
