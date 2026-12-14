#pragma once

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

#include <array>
#include <cstdint>
#include <iosfwd>

namespace GameCore {

class Random {
public:
    using SeedHistory = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>;

    std::uint32_t seed = 0;
    std::uint32_t calls = 0;
    std::uint32_t resets = 1;
    std::uint32_t locks = 0;
    std::uint8_t sync = 0;

    // Linux XP2 RVA 0x2d48c10
    Random() noexcept : resets(0) { Reset(0); }
    explicit Random(bool synchronous) noexcept;
    Random(const Random& other) noexcept;
    // Linux XP2 RVA 0x2692810
    Random& operator=(const Random& other) noexcept = default;
    bool operator==(const Random& other) const noexcept;
    // Linux XP2 RVA 0x2d48ca0
    bool operator!=(const Random& other) const noexcept { return !(*this == other); }

    void Reset(std::uint32_t new_seed) noexcept;
    void Reseed(std::uint32_t new_seed) noexcept;
    void Initialize(std::uint32_t initial_seed) noexcept;
    void Lock() noexcept;
    void Unlock() noexcept;

    std::uint32_t GetSeed() const noexcept;
    std::uint32_t GetCallCount() const noexcept;
    std::uint32_t GetResetCount() const noexcept;
    void SetSynchronous(bool synchronous) noexcept;
    std::uint16_t Get(std::uint16_t bound) noexcept;

    void Write(std::ostream& output) const;
    void Read(std::istream& input);

public:
    // XP2 declaration 0x2d48bb0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2d48cb0
    // XP2 declaration 0x2d48cd0
    void Destruct();
    // XP2 declaration 0x2d48cc0
    void Uninitialize();
    // XP2 declaration 0x2d48d50
    void RecordCallStack();
    // XP2 declaration 0x2d48ec0
    // DWARF: const GameCore::Random::SeedHistory & GetSeedHistory() const;
    const SeedHistory & GetSeedHistory() const;
    // XP2 declaration 0x2d48f30
    bool GetCallStackDebuggingEnabled() const;
    // XP2 declaration 0x2d48f40
    void SetCallStackDebuggingEnabled(bool enabled);
    // XP2 declaration 0x2d48f50
    void ClearCallstacks();
};

std::istream& operator>>(std::istream& input, Random& random);
std::ostream& operator<<(std::ostream& output, const Random& random);

} // namespace GameCore

namespace Simulation {

class ScopedRandom {
public:
    std::uint32_t seed;

    // Linux XP2 RVA 0x2d4d030
    explicit ScopedRandom(std::uint32_t initial_seed = 0) noexcept : seed(0) { Reset(initial_seed); }
    // Linux XP2 RVA 0x2d4d040
    void Reset(std::uint32_t value) noexcept { seed = value; }
    // Linux XP2 RVA 0x2d4d070
    [[nodiscard]] std::uint32_t GetSeed() const noexcept { return seed; }
    std::uint16_t Get(std::uint16_t bound) noexcept;
};

// Read one command from its own line stream and update the selected random stream.
void random_command(std::istream& input, std::ostream& output, std::array<GameCore::Random, 4>& streams);

} // namespace Simulation
