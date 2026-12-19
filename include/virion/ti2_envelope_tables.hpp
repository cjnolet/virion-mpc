#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <istream>
#include <string>

namespace virion::ti2 {
// User-extracted data only. No firmware table contents are embedded here.
struct EnvelopeTables {
    std::array<std::int32_t,33> attack{},decay{},sustain{};
};
inline bool loadEnvelopeTables(std::istream& input,EnvelopeTables& destination,std::string* error=nullptr) {
    const auto fail=[&](const char* message){if(error)*error=message;return false;};
    std::string magic;unsigned version=0,count=0;
    if(!(input>>magic>>version>>count)||magic!="VirionEnvelopeTables"||version!=1||count!=33)
        return fail("Invalid TI2 envelope table header");
    EnvelopeTables candidate;
    unsigned index=0;
    for(auto* table:{&candidate.attack,&candidate.decay,&candidate.sustain}) {
        std::string label;const char* expected=index==0?"attack":index==1?"decay":"sustain";
        if(!(input>>label)||label!=expected)return fail("Invalid TI2 envelope table section");
        for(auto& value:*table) {
            std::int64_t number=0;
            if(!(input>>number)||number<0||number>0x7fffff)return fail("Invalid TI2 envelope table word");
            value=static_cast<std::int32_t>(number);
        }
        for(unsigned i=1;i<33;++i)
            if(index==2?(*table)[i]<(*table)[i-1]:(*table)[i]>(*table)[i-1])
                return fail("Nonmonotonic TI2 envelope table");
        ++index;
    }
    std::string extra;if(input>>extra||input.bad())return fail("Trailing or unreadable envelope data");
    destination=candidate;if(error)error->clear();return true;
}
inline std::int32_t interpolateEnvelopeWord(const std::array<std::int32_t,33>& table,std::uint32_t coordinate) {
    // Ordinary nonnegative Q23 table coordinate used by the identified setters.
    // Division rounds down, including a descending interpolation segment.
    coordinate=std::min(coordinate,0x7fffffu);
    const auto index=coordinate>>18;const std::int64_t fraction=coordinate&0x3ffffu;
    const std::int64_t numerator=std::int64_t(table[index])*262144+
        std::int64_t(table[index+1]-table[index])*fraction;
    return static_cast<std::int32_t>(numerator/262144);
}
inline std::int32_t attackCoefficient(const EnvelopeTables& tables,unsigned raw,std::int32_t rateScaleQ23) {
    const auto word=interpolateEnvelopeWord(tables.attack,std::min(raw,127u)<<16);
    // A transfer to a data word limits positive overflow (visible at raw zero
    // in the 44.1 kHz runtime), even though the accumulator itself is wider.
    return static_cast<std::int32_t>(std::min<std::int64_t>(0x7fffff,(std::int64_t(word)*rateScaleQ23)/4194304));
}
inline std::int32_t fallingCoefficient(const EnvelopeTables& tables,unsigned raw,std::int32_t rateScaleQ23) {
    const auto word=interpolateEnvelopeWord(tables.decay,std::min(raw,127u)<<16);
    // NEG occurs before accumulator transfer: floor(-positive), not -floor.
    const auto product=std::int64_t(word)*rateScaleQ23;
    return static_cast<std::int32_t>(-(product+4194303)/4194304);
}
inline std::int32_t sustainTarget(const EnvelopeTables& tables,unsigned raw) {
    const std::uint32_t expanded=std::min(raw,127u)*66052u; // u + u/128 + u/16384, u=raw<<16
    const auto table=interpolateEnvelopeWord(tables.sustain,expanded);
    return static_cast<std::int32_t>(std::min<std::int64_t>(0x7fffff,(std::int64_t(expanded)+table)/2+256));
}
// Setters/control conversions only; sample timing, special stage markers and
// live DSP mode assumptions must be validated before audible engine integration.
// Tables must be validated resources and rateScaleQ23 a nonnegative signed word.
} // namespace virion::ti2
