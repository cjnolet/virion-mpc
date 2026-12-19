#pragma once
#include <array>
#include <cstdint>
#include <istream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

// Preset-container I/O only. No firmware execution, synthesis conversion or
// allocations on the audio thread. A validated dump is not a sound match.
namespace virion {
struct VirusPreset {
    std::array<std::uint8_t, 512> parameters{};
    std::string name;
    std::uint8_t bank = 0, program = 0;
    std::uint8_t parameter(unsigned page, unsigned index) const {
        if (index >= 128) throw std::out_of_range("Virus parameter index");
        unsigned offset;
        switch (page) {
        case 0x70: offset = 0; break;
        case 0x71: offset = 128; break;
        case 0x6e: offset = 256; break;
        case 0x6f: offset = 384; break;
        default: throw std::out_of_range("Virus preset page");
        }
        return parameters[offset + index];
    }
};
namespace virus_bank_detail {
inline VirusPreset single(const std::vector<std::uint8_t>& bytes) {
    if (bytes.size() != 524 || bytes[0] != 0xf0 || bytes[1] != 0 || bytes[2] != 0x20 ||
        bytes[3] != 0x33 || bytes[4] != 1 || bytes[6] != 0x10 || bytes.back() != 0xf7)
        throw std::runtime_error("Expected a TI 512-byte single-preset dump");
    for (std::size_t i = 1; i + 1 < bytes.size(); ++i)
        if (bytes[i] > 127) throw std::runtime_error("Invalid SysEx data byte");
    unsigned sum = 0;
    for (std::size_t i = 5; i < 265; ++i) sum += bytes[i];
    if ((sum & 127) != bytes[265]) throw std::runtime_error("Virus legacy checksum mismatch");
    for (std::size_t i = 265; i < 522; ++i) sum += bytes[i];
    if ((sum & 127) != bytes[522]) throw std::runtime_error("Virus extended checksum mismatch");
    VirusPreset result;
    result.bank = bytes[7]; result.program = bytes[8];
    for (std::size_t i = 0; i < 256; ++i) {
        result.parameters[i] = bytes[9 + i]; result.parameters[256 + i] = bytes[266 + i];
    }
    for (std::size_t i = 240; i < 250; ++i) {
        const auto c = result.parameters[i];
        if (c < 32 || c > 126) throw std::runtime_error("Invalid Virus preset name");
        result.name.push_back(static_cast<char>(c));
    }
    while (!result.name.empty() && result.name.back() == ' ') result.name.pop_back();
    if (result.name.empty()) throw std::runtime_error("Empty Virus preset name");
    return result;
}
class Cursor {
public:
    Cursor(const std::vector<std::uint8_t>& bytes, std::size_t begin, std::size_t end)
        : bytes_(bytes), position_(begin), end_(end) {
        if (begin > end || end > bytes.size()) throw std::runtime_error("Invalid MIDI range");
    }
    std::size_t position() const { return position_; }
    std::size_t remaining() const { return end_ - position_; }
    std::uint8_t byte() {
        if (!remaining()) throw std::runtime_error("Truncated MIDI data");
        return bytes_[position_++];
    }
    std::uint32_t big(unsigned count) {
        std::uint32_t result = 0;
        while (count--) result = (result << 8) | byte();
        return result;
    }
    std::uint32_t vlq() {
        std::uint32_t result = 0;
        for (unsigned i = 0; i < 4; ++i) {
            const auto value = byte(); result = (result << 7) | (value & 127);
            if (!(value & 128)) return result;
        }
        throw std::runtime_error("Overlong MIDI variable-length quantity");
    }
    void skip(std::size_t size) {
        if (size > remaining()) throw std::runtime_error("Truncated MIDI payload");
        position_ += size;
    }
private:
    const std::vector<std::uint8_t>& bytes_;
    std::size_t position_, end_;
};
inline void track(Cursor& input, std::vector<VirusPreset>& presets) {
    std::uint8_t running = 0;
    std::vector<std::uint8_t> pending;
    bool ended = false;
    while (input.remaining()) {
        input.vlq();
        auto status = input.byte();
        bool firstData = status < 0x80;
        std::uint8_t first = status;
        if (firstData) {
            if (running < 0x80 || running >= 0xf0) throw std::runtime_error("Invalid MIDI running status");
            status = running;
        }
        if (status >= 0x80 && status < 0xf0) {
            running = status;
            const unsigned size = ((status & 0xf0) == 0xc0 || (status & 0xf0) == 0xd0) ? 1 : 2;
            for (unsigned i = 0; i < size; ++i)
                if ((i == 0 && firstData ? first : input.byte()) > 127) throw std::runtime_error("Invalid MIDI channel byte");
        } else if (status == 0xff) {
            running = 0;
            const auto type = input.byte(); const auto size = input.vlq();
            if (type == 0x2f) {
                if (size || !pending.empty()) throw std::runtime_error("Invalid MIDI end-of-track");
                ended = true;
                if (input.remaining()) throw std::runtime_error("Bytes after MIDI end-of-track");
                break;
            }
            input.skip(size);
        } else if (status == 0xf0 || status == 0xf7) {
            running = 0;
            const auto size = input.vlq();
            if (size > input.remaining()) throw std::runtime_error("Truncated MIDI SysEx payload");
            if (status == 0xf0) {
                if (!pending.empty()) throw std::runtime_error("Nested MIDI SysEx");
                pending.push_back(0xf0);
            } else if (pending.empty()) throw std::runtime_error("Orphan MIDI SysEx continuation");
            if (size > 524 - pending.size()) throw std::runtime_error("Oversized TI single dump");
            for (std::uint32_t i = 0; i < size; ++i) pending.push_back(input.byte());
            if (!pending.empty() && pending.back() == 0xf7) {
                presets.push_back(single(pending)); pending.clear();
            }
        } else throw std::runtime_error("Unsupported MIDI system event");
    }
    if (!ended || !pending.empty()) throw std::runtime_error("Incomplete MIDI track");
}
}
inline bool loadVirusBank(std::istream& input, std::vector<VirusPreset>& destination, std::string* error = nullptr) {
    try {
        constexpr std::size_t maxBytes = 16 * 1024 * 1024;
        std::vector<std::uint8_t> bytes;
        char value;
        while (input.get(value)) {
            if (bytes.size() == maxBytes) throw std::runtime_error("Virus bank exceeds 16 MiB");
            bytes.push_back(static_cast<std::uint8_t>(static_cast<unsigned char>(value)));
        }
        if (input.bad()) throw std::runtime_error("Virus bank read failed");
        std::vector<VirusPreset> parsed;
        if (!bytes.empty() && bytes[0] == 0xf0) {
            if (bytes.size() % 524) throw std::runtime_error("Truncated TI SysEx bank");
            for (std::size_t position = 0; position < bytes.size(); position += 524)
                parsed.push_back(virus_bank_detail::single({bytes.begin() + static_cast<std::ptrdiff_t>(position),
                                                       bytes.begin() + static_cast<std::ptrdiff_t>(position + 524)}));
        } else {
            virus_bank_detail::Cursor cursor(bytes, 0, bytes.size());
            if (cursor.big(4) != 0x4d546864 || cursor.big(4) != 6) throw std::runtime_error("Expected MIDI bank header");
            const auto format = cursor.big(2), tracks = cursor.big(2), division = cursor.big(2);
            if (format > 1 || !tracks || (format == 0 && tracks != 1) || !division)
                throw std::runtime_error("Unsupported MIDI bank format");
            for (std::uint32_t i = 0; i < tracks; ++i) {
                if (cursor.big(4) != 0x4d54726b) throw std::runtime_error("Expected MIDI track");
                const auto size = cursor.big(4);
                if (size > cursor.remaining()) throw std::runtime_error("Truncated MIDI track");
                virus_bank_detail::Cursor track(bytes, cursor.position(), cursor.position() + size);
                virus_bank_detail::track(track, parsed); cursor.skip(size);
            }
            if (cursor.remaining()) throw std::runtime_error("Trailing MIDI bytes");
        }
        if (parsed.empty()) throw std::runtime_error("Bank contains no TI single presets");
        destination = std::move(parsed); if (error) error->clear(); return true;
    } catch (const std::exception& failure) { if (error) *error = failure.what(); return false; }
}
} // namespace virion
