#pragma once
#include "dsp.hpp"
#include <complex>
#include <cstring>
#include <istream>
#include <limits>
#include <string>
#include <vector>

namespace virion {
namespace wave_detail {
inline void fft(std::vector<std::complex<double>>& values, bool inverse) {
    const auto size = values.size();
    for (std::size_t i=1,j=0;i<size;++i) {
        std::size_t bit=size>>1;
        for (;j&bit;bit>>=1)j^=bit;
        j^=bit;if(i<j)std::swap(values[i],values[j]);
    }
    for(std::size_t length=2;length<=size;length<<=1) {
        const auto root=std::polar(1.0,(inverse?2:-2)*pi/static_cast<double>(length));
        for(std::size_t offset=0;offset<size;offset+=length) {
            std::complex<double> phase(1,0);
            for(std::size_t i=0;i<length/2;++i) {
                const auto even=values[offset+i],odd=values[offset+i+length/2]*phase;
                values[offset+i]=even+odd;values[offset+i+length/2]=even-odd;phase*=root;
            }
        }
    }
    if(inverse)for(auto& value:values)value/=static_cast<double>(size);
}
}

// Immutable after preparation. Native code builds harmonic-limited levels from
// supplied single-cycle data; no firmware engine runs in this oscillator.
class Wavetable {
public:
    bool prepare(const std::vector<std::vector<float>>& frames) {
        if(frames.empty()||frames.size()>128)return false;
        const auto size=frames.front().size();
        if(size<64||size>4096||(size&(size-1)))return false;
        std::vector<Frame> candidate;candidate.reserve(frames.size());
        for(const auto& samples:frames) {
            if(samples.size()!=size)return false;
            std::vector<std::complex<double>> spectrum(size);
            for(std::size_t i=0;i<size;++i) {
                if(!std::isfinite(samples[i])||std::abs(samples[i])>4)return false;
                spectrum[i]=samples[i];
            }
            wave_detail::fft(spectrum,false);
            Frame frame;
            for(std::size_t harmonic=size/2;harmonic;harmonic>>=1) {
                auto bins=spectrum;
                for(std::size_t i=harmonic+1;i<size-harmonic;++i)bins[i]=0;
                wave_detail::fft(bins,true);
                std::vector<float> level(size+1);
                for(std::size_t i=0;i<size;++i)level[i]=static_cast<float>(bins[i].real());
                level[size]=level[0];frame.levels.push_back(std::move(level));
            }
            candidate.push_back(std::move(frame));
        }
        frames_=std::move(candidate);size_=size;return true;
    }
    bool ready()const{return !frames_.empty();}
    std::size_t frameCount()const{return frames_.size();}
    double sample(double phase,double increment,double position,bool interpolate=true)const {
        if(frames_.empty())return 0;
        phase=std::isfinite(phase)?phase-std::floor(phase):0;
        position=bounded(position,0,1,0)*static_cast<double>(frames_.size()-1);
        const auto first=static_cast<std::size_t>(position),second=std::min(first+1,frames_.size()-1);
        const double fraction=interpolate?position-first:0;
        const double step=std::abs(bounded(increment,-.45,.45,0));
        // A factor-two guard leaves both levels below Nyquist throughout a
        // continuous level crossfade. The last level contains the fundamental.
        const double mip=std::clamp(std::log2(std::max(1.0,static_cast<double>(size_)*step/.45)),
                                    0.0,static_cast<double>(frames_[first].levels.size()-1));
        const auto lo=static_cast<std::size_t>(mip),hi=std::min(lo+1,frames_[first].levels.size()-1);
        const auto frameSample=[&](const Frame& frame) {
            const auto lookup=[&](std::size_t level) {
                const double coordinate=phase*size_;const auto index=static_cast<std::size_t>(coordinate);
                const auto& values=frame.levels[level];
                return values[index]+(coordinate-index)*(values[index+1]-values[index]);
            };
            const double a=lookup(lo);return a+(mip-lo)*(lookup(hi)-a);
        };
        const double a=frameSample(frames_[first]);return a+fraction*(frameSample(frames_[second])-a);
    }
private:
    struct Frame{std::vector<std::vector<float>> levels;};
    std::vector<Frame> frames_;
    std::size_t size_=0;
};
template<std::size_t Count> struct WaveLibrary {
    static constexpr std::size_t tableCount=Count;
    std::array<Wavetable,tableCount> tables;
    bool complete()const{for(const auto& table:tables)if(!table.ready())return false;return true;}
};

// Versioned local resource: "VirionWT", u32 LE version/sample-count/table-count,
// then u16 LE id/frame-count and IEEE binary32 LE samples for every table.
// The stream must contain all 100 IDs once, in order. Preparing levels allocates
// and performs FFTs; load only outside the audio callback.
using WavetableLibrary = WaveLibrary<100>;
using ClassicWaveLibrary = WaveLibrary<64>;
template<std::size_t Count> bool loadWaveResource(std::istream& input,WaveLibrary<Count>& destination,const char* expectedMagic,std::string* error=nullptr) {
    const auto fail=[&](const char* text){if(error)*error=text;return false;};
    const auto little=[&](unsigned bytes,std::uint32_t& value){value=0;for(unsigned i=0;i<bytes;++i){const int c=input.get();if(c==std::char_traits<char>::eof())return false;value|=static_cast<std::uint32_t>(static_cast<unsigned char>(c))<<(i*8);}return true;};
    char magic[8]{};if(!input.read(magic,8)||std::memcmp(magic,expectedMagic,8)!=0)return fail("Invalid wavetable resource header");
    std::uint32_t version=0,size=0,count=0;
    if(!little(4,version)||!little(4,size)||!little(4,count)||version!=1||count!=Count||size<64||size>4096||(size&(size-1)))
        return fail("Unsupported wavetable resource format");
    if(sizeof(float)!=4||!std::numeric_limits<float>::is_iec559)return fail("IEEE binary32 float required");
    WaveLibrary<Count> candidate;std::size_t totalSamples=0;
    for(std::uint32_t i=0;i<count;++i) {
        std::uint32_t identity=0,frames=0;
        if(!little(2,identity)||!little(2,frames)||identity!=i||frames<1||frames>128)return fail("Invalid wavetable identity/frame count");
        totalSamples+=frames*size;if(totalSamples>16*1024*1024)return fail("Wavetable resource exceeds sample budget");
        std::vector<std::vector<float>> data(frames,std::vector<float>(size));
        for(auto& frame:data)for(auto& sample:frame){std::uint32_t bits=0;if(!little(4,bits))return fail("Truncated wavetable data");std::memcpy(&sample,&bits,4);}
        if(!candidate.tables[i].prepare(data))return fail("Invalid wavetable sample data");
    }
    if(input.peek()!=std::char_traits<char>::eof()||input.bad())return fail("Trailing or unreadable wavetable bytes");
    destination=std::move(candidate);if(error)error->clear();return true;
}
inline bool loadWavetables(std::istream& input,WavetableLibrary& destination,std::string* error=nullptr) {
    return loadWaveResource(input,destination,"VirionWT",error);
}
inline bool loadClassicWaveforms(std::istream& input,ClassicWaveLibrary& destination,std::string* error=nullptr) {
    return loadWaveResource(input,destination,"VirionCW",error);
}
} // namespace virion
