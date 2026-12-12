#include "c6/random.hpp"

#include <charconv>
#include <cstddef>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace c6 {
namespace {

using SerializedRandom = std::array<unsigned char, 18>;

std::uint16_t next_value(std::uint32_t& seed, std::uint16_t bound) noexcept {
    seed = seed * 0x41c64e6du + 0x3039u;
    return static_cast<std::uint16_t>(((seed >> 16) * bound) >> 16);
}

void write_word(SerializedRandom& bytes, std::size_t offset, std::uint32_t word) noexcept {
    for (unsigned index = 0; index < 4; ++index) {
        bytes[offset + index] = static_cast<unsigned char>(word >> (8 * index));
    }
}

std::uint32_t read_word(const SerializedRandom& bytes, std::size_t offset) noexcept {
    std::uint32_t word = 0;
    for (unsigned index = 0; index < 4; ++index) {
        word |= static_cast<std::uint32_t>(bytes[offset + index]) << (8 * index);
    }
    return word;
}

std::uint32_t read_number(std::istream& input, const char* field) {
    std::string token;
    std::uint32_t value = 0;
    if (input >> token) {
        const char* end = token.data() + token.size();
        const auto parsed = std::from_chars(token.data(), end, value);
        if (parsed.ec == std::errc{} && parsed.ptr == end) {
            return value;
        }
    }
    throw std::invalid_argument(std::string("invalid random command field ") + field);
}

char read_hex_byte(std::istream& input) {
    std::string token;
    if (!(input >> token) || token.size() != 2) {
        throw std::invalid_argument("expected a two-digit hexadecimal random byte");
    }
    unsigned byte = 0;
    const char* end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, byte, 16);
    if (parsed.ec != std::errc{} || parsed.ptr != end) {
        throw std::invalid_argument("invalid hexadecimal random byte");
    }
    return static_cast<char>(byte);
}

std::string hex_bytes(const std::string& bytes) {
    constexpr char digits[] = "0123456789abcdef";
    std::string hex;
    hex.reserve(bytes.size() * 2);
    for (unsigned char byte : bytes) {
        hex.push_back(digits[byte >> 4]);
        hex.push_back(digits[byte & 15]);
    }
    return hex;
}

} // namespace

Random::Random(bool) noexcept : resets(0) {}

Random::Random(const Random& other) noexcept
    : seed(other.seed), calls(other.calls), resets(other.resets), sync(other.sync) {}

bool Random::operator==(const Random& other) const noexcept {
    return seed == other.seed;
}

void Random::Reset(std::uint32_t new_seed) noexcept {
    seed = new_seed;
    ++resets;
}

void Random::Reseed(std::uint32_t new_seed) noexcept {
    Reset(new_seed);
}

void Random::Initialize(std::uint32_t initial_seed) noexcept {
    Reset(initial_seed);
    calls = 0;
    resets = 0;
    locks = 0;
}

void Random::Lock() noexcept {
    ++locks;
}

void Random::Unlock() noexcept {
    if (locks != 0) {
        --locks;
    }
}

std::uint32_t Random::GetSeed() const noexcept {
    return seed;
}

std::uint32_t Random::GetCallCount() const noexcept {
    return calls;
}

std::uint32_t Random::GetResetCount() const noexcept {
    return resets;
}

void Random::SetSynchronous(bool synchronous) noexcept {
    sync = synchronous;
}

std::uint16_t Random::Get(std::uint16_t bound) noexcept {
    const auto value = next_value(seed, bound);
    ++calls;
    return value;
}

std::uint16_t ScopedRandom::Get(std::uint16_t bound) noexcept {
    return next_value(seed, bound);
}

void Random::Write(std::ostream& output) const {
    SerializedRandom bytes{};
    write_word(bytes, 0, 1);
    write_word(bytes, 4, seed);
    write_word(bytes, 8, calls);
    write_word(bytes, 12, resets);
    bytes[16] = sync;
    if (!output.write(reinterpret_cast<const char*>(bytes.data()), bytes.size())) {
        throw std::ios_base::failure("could not write random state");
    }
}

void Random::Read(std::istream& input) {
    SerializedRandom bytes;
    if (!input.read(reinterpret_cast<char*>(bytes.data()), bytes.size())) {
        throw std::invalid_argument("truncated random state");
    }
    if (bytes[17] != 0) {
        throw std::invalid_argument("legacy random state vectors are unsupported");
    }

    seed = read_word(bytes, 4);
    calls = read_word(bytes, 8);
    resets = read_word(bytes, 12);
    sync = bytes[16];
}

void random_command(std::istream& input, std::ostream& output, std::array<Random, 4>& streams) {
    const auto opcode = read_number(input, "op");
    const auto stream_index = read_number(input, "stream");
    const auto argument = read_number(input, "arg");
    const auto supplied_seed = read_number(input, "seed");
    const auto supplied_calls = read_number(input, "calls");
    const auto supplied_resets = read_number(input, "resets");
    const auto supplied_locks = read_number(input, "locks");
    const auto supplied_sync = read_number(input, "sync");

    if (stream_index >= streams.size() || supplied_sync > 255) {
        throw std::invalid_argument("random stream index or sync byte out of range");
    }
    if (opcode > 6 && (opcode < 10 || opcode > 14)) {
        throw std::invalid_argument("unsupported random command opcode");
    }

    Random state;
    if (opcode <= 6) {
        state.seed = supplied_seed;
        state.calls = supplied_calls;
        state.resets = supplied_resets;
        state.locks = supplied_locks;
        state.sync = static_cast<std::uint8_t>(supplied_sync);
    } else {
        state = streams[stream_index];
    }

    unsigned result = 0;
    std::size_t consumed = 0;
    std::string hex;
    const auto operation = opcode <= 6 ? opcode : opcode - 10;
    switch (operation) {
    case 0:
        result = state.Get(static_cast<std::uint16_t>(argument));
        break;
    case 1:
        state.Reset(argument);
        break;
    case 2:
        state.Initialize(argument);
        break;
    case 3:
        state.Lock();
        break;
    case 4:
        state.Unlock();
        break;
    case 5: {
        std::ostringstream binary;
        state.Write(binary);
        const auto bytes = binary.str();
        consumed = bytes.size();
        hex = hex_bytes(bytes);
        break;
    }
    case 6: {
        if (argument < SerializedRandom{}.size() || argument > 64) {
            throw std::invalid_argument("random read byte count must be in 18..64");
        }
        std::string bytes;
        bytes.reserve(argument);
        for (std::uint32_t index = 0; index < argument; ++index) {
            bytes.push_back(read_hex_byte(input));
        }
        std::istringstream binary(bytes);
        state.Read(binary);
        consumed = static_cast<std::size_t>(binary.gcount());
        break;
    }
    }

    std::string extra;
    if (input >> extra || !input.eof() || input.bad()) {
        throw std::invalid_argument("invalid trailing random command input");
    }

    streams[stream_index] = state;
    output << result << ' ' << state.seed << ' ' << state.calls << ' ' << state.resets << ' '
           << state.locks << ' ' << static_cast<unsigned>(state.sync) << ' ' << consumed << ' '
           << hex << '\n';
}

} // namespace c6
