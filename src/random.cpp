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

std::uint8_t read_byte(std::istream& input) {
    const auto byte = input.get();
    if (byte == std::char_traits<char>::eof()) throw std::invalid_argument("truncated random state");
    return static_cast<std::uint8_t>(byte);
}

std::uint32_t read_word(std::istream& input) {
    std::uint32_t word = 0;
    for (unsigned index = 0; index < 4; ++index) {
        word |= std::uint32_t{read_byte(input)} << (8 * index);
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

// Linux XP2 RVA 0x2d48c40
Random::Random(bool) noexcept : resets(0) {}

// Linux XP2 RVA 0x2d48c60
Random::Random(const Random& other) noexcept
    : seed(other.seed), calls(other.calls), resets(other.resets), sync(other.sync) {}

// Linux XP2 RVA 0x2d48c90
bool Random::operator==(const Random& other) const noexcept {
    return seed == other.seed;
}

// Linux XP2 RVA 0x2d48c30
void Random::Reset(std::uint32_t new_seed) noexcept {
    seed = new_seed;
    ++resets;
}

// Linux XP2 RVA 0x2d48e70
void Random::Reseed(std::uint32_t new_seed) noexcept {
    Reset(new_seed);
}

// Linux XP2 RVA 0x2d48cf0
void Random::Initialize(std::uint32_t initial_seed) noexcept {
    Reset(initial_seed);
    calls = 0;
    resets = 0;
    locks = 0;
}

// Linux XP2 RVA 0x2d48ea0
void Random::Lock() noexcept {
    ++locks;
}

// Linux XP2 RVA 0x2d48eb0
void Random::Unlock() noexcept {
    if (locks != 0) {
        --locks;
    }
}

// Linux XP2 RVA 0x2d48e60
std::uint32_t Random::GetSeed() const noexcept {
    return seed;
}

// Linux XP2 RVA 0x2d48e80
std::uint32_t Random::GetCallCount() const noexcept {
    return calls;
}

// Linux XP2 RVA 0x2d48e90
std::uint32_t Random::GetResetCount() const noexcept {
    return resets;
}

// Linux XP2 RVA 0x2662080
void Random::SetSynchronous(bool synchronous) noexcept {
    sync = synchronous;
}

// Linux XP2 RVA 0x2d48d60
std::uint16_t Random::Get(std::uint16_t bound) noexcept {
    const auto value = next_value(seed, bound);
    ++calls;
    return value;
}

// Linux XP2 RVA 0x2d4d050
std::uint16_t ScopedRandom::Get(std::uint16_t bound) noexcept {
    return next_value(seed, bound);
}

// Linux XP2 RVA 0x2d48a20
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

// Linux XP2 RVA 0x2d48ab0
void Random::Read(std::istream& input) {
    Reset(0);
    (void)read_word(input); // Version is consumed but ignored.
    seed = read_word(input);
    calls = read_word(input);
    resets = read_word(input);
    sync = read_byte(input);
    if (read_byte(input)) {
        // XP2 creates a temporary vector and destroys it immediately.
        const auto count = read_word(input);
        for (std::uint32_t i = 0; i < count; ++i) (void)read_word(input);
    }
}

// Linux XP2 RVA 0x2d48a90
std::istream& operator>>(std::istream& input, Random& random) {
    random.Read(input);
    return input;
}

// Linux XP2 RVA 0x2d48a00
std::ostream& operator<<(std::ostream& output, const Random& random) {
    random.Write(output);
    return output;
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
        consumed = static_cast<std::size_t>(binary.tellg());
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

#if 0 // XP2 scaffold
// GameCore::Random
// XP2 pending 0x2d48cb0
c6::Random::~Random() {
    throw "TODO: reconstruct 0x2d48cb0";
}
// XP2 pending 0x2d48cd0
c6::Random::~Random() {
    throw "TODO: reconstruct 0x2d48cd0";
}
// XP2 pending 0x2d48cc0
void c6::Random::Uninitialize() {
    throw "TODO: reconstruct 0x2d48cc0";
}
// XP2 pending 0x2d48bb0
AutoVariableString c6::Random::toString() const {
    throw "TODO: reconstruct 0x2d48bb0";
}
// XP2 pending 0x2d48ec0
const c6::Random::SeedHistory & c6::Random::GetSeedHistory() const {
    throw "TODO: reconstruct 0x2d48ec0";
}
// XP2 pending 0x2d48f30
bool c6::Random::GetCallStackDebuggingEnabled() const {
    throw "TODO: reconstruct 0x2d48f30";
}
// XP2 pending 0x2d48f40
void c6::Random::SetCallStackDebuggingEnabled(bool enabled) {
    throw "TODO: reconstruct 0x2d48f40";
}
// XP2 pending 0x2d48f50
void c6::Random::ClearCallstacks() {
    throw "TODO: reconstruct 0x2d48f50";
}
// XP2 pending 0x2d48d50
void c6::Random::RecordCallStack() {
    throw "TODO: reconstruct 0x2d48d50";
}
#endif // XP2 scaffold
