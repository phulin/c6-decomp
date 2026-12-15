#include "GameCore/Random.hpp"

#include <charconv>
#include <cstddef>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace Simulation {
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

}

namespace GameCore {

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
    const auto value = Simulation::next_value(seed, bound);
    ++calls;
    return value;
}

} // namespace GameCore

namespace Simulation {

// Linux XP2 RVA 0x2d4d050
std::uint16_t ScopedRandom::Get(std::uint16_t bound) noexcept {
    return next_value(seed, bound);
}

}

namespace GameCore {

// Linux XP2 RVA 0x2d48a20
void Random::Write(std::ostream& output) const {
    Simulation::SerializedRandom bytes{};
    Simulation::write_word(bytes, 0, 1);
    Simulation::write_word(bytes, 4, seed);
    Simulation::write_word(bytes, 8, calls);
    Simulation::write_word(bytes, 12, resets);
    bytes[16] = sync;
    if (!output.write(reinterpret_cast<const char*>(bytes.data()), bytes.size())) {
        throw std::ios_base::failure("could not write random state");
    }
}

// Linux XP2 RVA 0x2d48ab0
void Random::Read(std::istream& input) {
    Reset(0);
    (void)Simulation::read_word(input); // Version is consumed but ignored.
    seed = Simulation::read_word(input);
    calls = Simulation::read_word(input);
    resets = Simulation::read_word(input);
    sync = Simulation::read_byte(input);
    if (Simulation::read_byte(input)) {
        // XP2 creates a temporary vector and destroys it immediately.
        const auto count = Simulation::read_word(input);
        for (std::uint32_t i = 0; i < count; ++i) (void)Simulation::read_word(input);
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

} // namespace GameCore

namespace Simulation {

void random_command(std::istream& input, std::ostream& output, std::array<GameCore::Random, 4>& streams) {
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

    GameCore::Random state;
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

} // namespace Simulation

namespace GameCore {

// XP2 pending 0x2d48bb0
AutoVariableString Random::toString() const {
    /* XP2 assembly
    0x2d48bb0: push   r14
    0x2d48bb2: push   rbx
    0x2d48bb3: push   rax
    0x2d48bb4: mov    rbx,rsi
    0x2d48bb7: mov    r14,rdi
    0x2d48bba: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2d48bbf: mov    esi,0x100
    0x2d48bc4: mov    rdi,r14
    0x2d48bc7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2d48bcc: mov    edx,DWORD PTR [rbx+0x8]
    0x2d48bcf: mov    ecx,DWORD PTR [rbx+0xc]
    0x2d48bd2: mov    r8d,DWORD PTR [rbx+0x10]
    0x2d48bd6: movzx  r9d,BYTE PTR [rbx+0x18]
    0x2d48bdb: lea    rsi,[rip+0x24019a]        # 2f88d7c <GameSummaryRepository_CurrentVersion+0x170c>
    0x2d48be2: xor    eax,eax
    0x2d48be4: mov    rdi,r14
    0x2d48be7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2d48bec: mov    rax,r14
    0x2d48bef: add    rsp,0x8
    0x2d48bf3: pop    rbx
    0x2d48bf4: pop    r14
    0x2d48bf6: ret
    0x2d48bf7: mov    rbx,rax
    0x2d48bfa: mov    rdi,r14
    0x2d48bfd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d48c02: mov    rdi,rbx
    0x2d48c05: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d48bb0);
}

// XP2 pending 0x2d48cb0
// XP2 pending 0x2d48cd0
void Random::Destruct() {
    /* XP2 assembly
    0x2d48cb0: mov    rax,QWORD PTR [rip+0xdd1519]        # 3b1a1d0 <vtable for GameCore::Random+0x23058>
    0x2d48cb7: add    rax,0x10
    0x2d48cbb: mov    QWORD PTR [rdi],rax
    0x2d48cbe: ret
    */
    /* XP2 assembly
    0x2d48cd0: push   rbx
    0x2d48cd1: mov    rbx,rdi
    0x2d48cd4: call   1f412c0 <GameCore::Random::~Random()@plt>
    0x2d48cd9: mov    rdi,rbx
    0x2d48cdc: pop    rbx
    0x2d48cdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d48cb0);
}

// XP2 pending 0x2d48cc0
void Random::Uninitialize() {
    /* XP2 assembly
    0x2d48cc0: ret
    */
    ::xp2::unimplemented(0x2d48cc0);
}

// XP2 pending 0x2d48d50
void Random::RecordCallStack() {
    /* XP2 assembly
    0x2d48d50: ret
    */
    ::xp2::unimplemented(0x2d48d50);
}

// XP2 pending 0x2d48ec0
const Random::SeedHistory & Random::GetSeedHistory() const {
    /* XP2 assembly
    0x2d48ec0: push   rbx
    0x2d48ec1: mov    al,BYTE PTR [rip+0xebea61]        # 3c07928 <guard variable for GameCore::Random::GetSeedHistory() const::empty>
    0x2d48ec7: test   al,al
    0x2d48ec9: je     2d48ed4
    0x2d48ecb: lea    rax,[rip+0xebea3e]        # 3c07910 <GameCore::Random::GetSeedHistory() const::empty>
    0x2d48ed2: pop    rbx
    0x2d48ed3: ret
    0x2d48ed4: lea    rdi,[rip+0xebea4d]        # 3c07928 <guard variable for GameCore::Random::GetSeedHistory() const::empty>
    0x2d48edb: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x2d48ee0: test   eax,eax
    0x2d48ee2: je     2d48ecb
    0x2d48ee4: lea    rdi,[rip+0xebea25]        # 3c07910 <GameCore::Random::GetSeedHistory() const::empty>
    0x2d48eeb: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2d48ef0: mov    rdi,QWORD PTR [rip+0xdbce71]        # 3b05d68 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()+0x1b38358>
    0x2d48ef7: lea    rsi,[rip+0xebea12]        # 3c07910 <GameCore::Random::GetSeedHistory() const::empty>
    0x2d48efe: lea    rdx,[rip+0xeb63bb]        # 3bff2c0 <__dso_handle>
    0x2d48f05: call   1f47140 <__cxa_atexit@plt>
    0x2d48f0a: lea    rdi,[rip+0xebea17]        # 3c07928 <guard variable for GameCore::Random::GetSeedHistory() const::empty>
    0x2d48f11: call   1fb1160 <__cxa_guard_release@plt>
    0x2d48f16: jmp    2d48ecb
    0x2d48f18: mov    rbx,rax
    0x2d48f1b: lea    rdi,[rip+0xebea06]        # 3c07928 <guard variable for GameCore::Random::GetSeedHistory() const::empty>
    0x2d48f22: call   1ee9f90 <__cxa_guard_abort@plt>
    0x2d48f27: mov    rdi,rbx
    0x2d48f2a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d48ec0);
}

// XP2 pending 0x2d48f30
bool Random::GetCallStackDebuggingEnabled() const {
    /* XP2 assembly
    0x2d48f30: xor    eax,eax
    0x2d48f32: ret
    */
    ::xp2::unimplemented(0x2d48f30);
}

// XP2 pending 0x2d48f40
void Random::SetCallStackDebuggingEnabled(bool enabled) {
    /* XP2 assembly
    0x2d48f40: ret
    */
    ::xp2::unimplemented(0x2d48f40);
}

// XP2 pending 0x2d48f50
void Random::ClearCallstacks() {
    /* XP2 assembly
    0x2d48f50: ret
    */
    ::xp2::unimplemented(0x2d48f50);
}

// Linux XP2 RVA 0x2d48c10
Random::Random() noexcept : resets(0) { Reset(0); }

// Linux XP2 RVA 0x2d48ca0
bool Random::operator!=(const Random& other) const noexcept { return !(*this == other); }

} // namespace GameCore

namespace Simulation {

// Linux XP2 RVA 0x2d4d030
ScopedRandom::ScopedRandom(std::uint32_t initial_seed) noexcept : seed(0) { Reset(initial_seed); }

// Linux XP2 RVA 0x2d4d040
void ScopedRandom::Reset(std::uint32_t value) noexcept { seed = value; }

// Linux XP2 RVA 0x2d4d070
std::uint32_t ScopedRandom::GetSeed() const noexcept { return seed; }

} // namespace Simulation
