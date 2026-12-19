#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>
#include <vector>

// Original interoperability parser. See docs/virus-sysex.md for protocol sources.
namespace virion {
struct VirusSingle {
    std::uint8_t device = 0x10, bank = 0, program = 0;
    std::size_t parameterCount = 512;
    // A, B, 6E, 6F pages in order; embedded wire checksums are not parameters.
    std::array<std::uint8_t, 512> parameters{};
    std::string name() const {
        std::string result;
        for (std::size_t i = 240; i < 250; ++i) {
            const auto c = parameters[i]; result += c >= 32 && c < 127 ? static_cast<char>(c) : '?';
        }
        while (!result.empty() && result.back() == ' ') result.pop_back();
        return result;
    }
};
struct VirusBank {
    std::vector<VirusSingle> patches;
    std::size_t ignoredMessages = 0;
};
namespace virus_detail {
inline bool fail(std::string* error, const char* message) { if (error) *error = message; return false; }
inline std::uint8_t checksum(const std::vector<std::uint8_t>& bytes, std::size_t end) {
    unsigned sum = 0;
    for (std::size_t i = 5; i < end; ++i) sum += bytes[i];
    return static_cast<std::uint8_t>(sum & 0x7fU);
}
}

inline bool decodeVirusSingle(const std::vector<std::uint8_t>& message, VirusSingle& output, std::string* error = nullptr) {
    using namespace virus_detail;
    if (message.size() != 267 && message.size() != 524) return fail(error, "Expected a 267-byte classic or 524-byte TI single dump");
    constexpr std::array<std::uint8_t, 5> header{{0xf0, 0x00, 0x20, 0x33, 0x01}};
    if (!std::equal(header.begin(), header.end(), message.begin()) || message[6] != 0x10 || message.back() != 0xf7)
        return fail(error, "Not an Access Virus single-patch dump");
    if (message[5] > 0x10) return fail(error, "Invalid Virus device ID");
    for (std::size_t i = 5; i + 1 < message.size(); ++i)
        if (message[i] >= 0x80) return fail(error, "Non-7-bit SysEx data");
    if (message[265] != checksum(message, 265)) return fail(error, "Classic-block checksum mismatch");
    if (message.size() == 524 && message[522] != checksum(message, 522)) return fail(error, "TI-block checksum mismatch");
    VirusSingle candidate;
    candidate.device = message[5]; candidate.bank = message[7]; candidate.program = message[8];
    candidate.parameterCount = message.size() == 524 ? 512 : 256;
    std::copy_n(message.begin() + 9, 256, candidate.parameters.begin());
    if (candidate.parameterCount == 512) std::copy_n(message.begin() + 266, 256, candidate.parameters.begin() + 256);
    output = candidate; if (error) error->clear(); return true;
}

inline bool encodeVirusSingle(const VirusSingle& patch, std::vector<std::uint8_t>& output, std::string* error = nullptr) {
    using namespace virus_detail;
    if ((patch.parameterCount != 256 && patch.parameterCount != 512) || patch.device > 0x10 || patch.bank >= 128 || patch.program >= 128)
        return fail(error, "Invalid Virus single metadata");
    if (std::any_of(patch.parameters.begin(), patch.parameters.begin() + patch.parameterCount,
        [](std::uint8_t value) { return value >= 128; })) return fail(error, "Non-7-bit patch parameter");
    std::vector<std::uint8_t> message{0xf0, 0x00, 0x20, 0x33, 0x01, patch.device, 0x10, patch.bank, patch.program};
    message.insert(message.end(), patch.parameters.begin(), patch.parameters.begin() + 256);
    message.push_back(checksum(message, message.size()));
    if (patch.parameterCount == 512) {
        message.insert(message.end(), patch.parameters.begin() + 256, patch.parameters.end());
        message.push_back(checksum(message, message.size()));
    }
    message.push_back(0xf7); output = std::move(message); if (error) error->clear(); return true;
}

namespace virus_detail {
constexpr std::size_t fileLimit = 8 * 1024 * 1024, patchLimit = 4096;
inline bool accept(const std::vector<std::uint8_t>& message, VirusBank& bank, std::string* error) {
    if (message.size() >= 7 && message[1] == 0 && message[2] == 0x20 && message[3] == 0x33 && message[4] == 1 && message[6] == 0x10) {
        if (bank.patches.size() >= patchLimit) return fail(error, "Too many patches");
        VirusSingle patch; if (!decodeVirusSingle(message, patch, error)) return false;
        bank.patches.push_back(patch);
    } else ++bank.ignoredMessages;
    return true;
}
inline bool raw(const std::vector<std::uint8_t>& bytes, VirusBank& bank, std::string* error) {
    std::vector<std::uint8_t> pending;
    for (const auto byte : bytes) {
        if (byte >= 0xf8) continue; // MIDI real-time bytes can interrupt SysEx.
        if (byte == 0xf0) {
            if (!pending.empty()) return fail(error, "Nested or truncated SysEx message");
            pending.push_back(byte);
        } else if (byte == 0xf7) {
            if (pending.empty()) return fail(error, "SysEx terminator without start");
            pending.push_back(byte); if (!accept(pending, bank, error)) return false; pending.clear();
        } else {
            if (pending.empty() || byte >= 0x80) return fail(error, "Unexpected byte in raw SysEx file");
            pending.push_back(byte);
            if (pending.size() > 4096) return fail(error, "SysEx message exceeds supported size");
        }
    }
    return pending.empty() || fail(error, "Truncated SysEx message");
}
class Cursor {
public:
    Cursor(const std::vector<std::uint8_t>& data, std::size_t start, std::size_t end) : bytes(data), position(start), limit(end) {}
    bool byte(std::uint8_t& out) { if (position >= limit) return false; out = bytes[position++]; return true; }
    bool integer(unsigned count, std::uint32_t& out) {
        out = 0; std::uint8_t value = 0;
        for (unsigned i = 0; i < count; ++i) { if (!byte(value)) return false; out = (out << 8) | value; }
        return true;
    }
    bool vlq(std::uint32_t& out) {
        out = 0; std::uint8_t value = 0;
        for (unsigned i = 0; i < 4; ++i) {
            if (!byte(value)) return false;
            out = (out << 7) | (value & 0x7fU); if (!(value & 0x80U)) return true;
        }
        return false;
    }
    bool skip(std::size_t count) { if (count > limit - position) return false; position += count; return true; }
    const std::vector<std::uint8_t>& bytes;
    std::size_t position, limit;
};
inline bool track(Cursor& cursor, VirusBank& bank, std::string* error) {
    std::uint8_t running = 0;
    std::vector<std::uint8_t> pending;
    while (cursor.position < cursor.limit) {
        std::uint32_t delta = 0, length = 0; std::uint8_t status = 0;
        if (!cursor.vlq(delta) || !cursor.byte(status)) return fail(error, "Truncated MIDI event");
        if (status < 0x80) {
            if (!running) return fail(error, "MIDI running status without channel event");
            --cursor.position; status = running;
        }
        if (status < 0xf0) {
            running = status;
            const unsigned count = (status & 0xf0U) == 0xc0 || (status & 0xf0U) == 0xd0 ? 1 : 2;
            std::uint8_t value = 0;
            for (unsigned i = 0; i < count; ++i)
                if (!cursor.byte(value) || value >= 0x80) return fail(error, "Invalid MIDI channel event");
        } else if (status == 0xff) {
            std::uint8_t type = 0;
            if (!cursor.byte(type) || !cursor.vlq(length) || !cursor.skip(length)) return fail(error, "Truncated MIDI meta event");
            if (type == 0x2f) {
                if (length || !pending.empty() || cursor.position != cursor.limit) return fail(error, "Invalid MIDI end-of-track");
                return true;
            }
        } else if (status == 0xf0 || status == 0xf7) {
            running = 0;
            if (!cursor.vlq(length) || length > cursor.limit - cursor.position) return fail(error, "Truncated MIDI SysEx event");
            if (status == 0xf0) {
                if (!pending.empty()) return fail(error, "Unfinished MIDI SysEx before new message");
                pending.push_back(0xf0);
            } else if (pending.empty()) {
                // Standalone SMF escape events carry arbitrary MIDI, not a patch.
                if (!cursor.skip(length)) return false;
                ++bank.ignoredMessages; continue;
            }
            const std::size_t end = cursor.position + length;
            while (cursor.position < end) {
                std::uint8_t value = 0; cursor.byte(value);
                if (value >= 0xf8) continue;
                if (value == 0xf7) {
                    if (cursor.position != end) return fail(error, "Data after MIDI SysEx terminator");
                    pending.push_back(value); if (!accept(pending, bank, error)) return false; pending.clear();
                } else {
                    if (value >= 0x80) return fail(error, "Non-data byte in MIDI SysEx");
                    pending.push_back(value); if (pending.size() > 4096) return fail(error, "MIDI SysEx too large");
                }
            }
        } else return fail(error, "Unsupported system event in MIDI track");
    }
    return fail(error, "MIDI track missing end-of-track");
}
inline bool midi(const std::vector<std::uint8_t>& bytes, VirusBank& bank, std::string* error) {
    Cursor file(bytes, 4, bytes.size());
    std::uint32_t header = 0, format = 0, tracks = 0, division = 0;
    if (!file.integer(4, header) || header < 6 || header > bytes.size() - file.position ||
        !file.integer(2, format) || !file.integer(2, tracks) || !file.integer(2, division)) return fail(error, "Invalid MIDI header");
    if (format > 1 || !tracks || tracks > 256 || (format == 0 && tracks != 1) || !division)
        return fail(error, "Unsupported MIDI format or track count");
    if (!file.skip(header - 6)) return fail(error, "Truncated MIDI header");
    for (std::uint32_t i = 0; i < tracks; ++i) {
        std::uint32_t kind = 0, length = 0;
        if (!file.integer(4, kind) || !file.integer(4, length) || length > file.limit - file.position || kind != 0x4d54726b)
            return fail(error, "Invalid MIDI track chunk");
        Cursor events(bytes, file.position, file.position + length);
        if (!track(events, bank, error)) return false;
        file.skip(length);
    }
    return file.position == file.limit || fail(error, "Unexpected data after MIDI tracks");
}
}

inline bool loadVirusBank(std::istream& input, VirusBank& output, std::string* error = nullptr) {
    using namespace virus_detail;
    std::vector<std::uint8_t> bytes;
    char value = 0;
    while (input.get(value)) {
        if (bytes.size() == fileLimit) return fail(error, "Patch file exceeds 8 MiB limit");
        bytes.push_back(static_cast<std::uint8_t>(static_cast<unsigned char>(value)));
    }
    if (input.bad() || (!input.eof() && input.fail())) return fail(error, "Patch file read failed");
    VirusBank candidate;
    const bool isMidi = bytes.size() >= 4 && bytes[0] == 'M' && bytes[1] == 'T' && bytes[2] == 'h' && bytes[3] == 'd';
    if (!(isMidi ? midi(bytes, candidate, error) : raw(bytes, candidate, error))) return false;
    if (candidate.patches.empty()) return fail(error, "No Virus single-patch dumps found");
    output = std::move(candidate); if (error) error->clear(); return true;
}
} // namespace virion
