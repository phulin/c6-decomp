#pragma once

#include <array>
#include <cstdint>
#include <iosfwd>

namespace c6 {

class Random {
public:
    std::uint32_t seed = 0;
    std::uint32_t calls = 0;
    std::uint32_t resets = 1;
    std::uint32_t locks = 0;
    std::uint8_t sync = 0;

    Random() noexcept = default;
    explicit Random(bool synchronous) noexcept;
    Random(const Random& other) noexcept;
    Random& operator=(const Random& other) noexcept = default;
    bool operator==(const Random& other) const noexcept;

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
};

class ScopedRandom {
public:
    std::uint32_t seed;

    explicit ScopedRandom(std::uint32_t initial_seed = 0) noexcept : seed(initial_seed) {}
    std::uint16_t Get(std::uint16_t bound) noexcept;
};

// Read one command from its own line stream and update the selected random stream.
void random_command(std::istream& input, std::ostream& output, std::array<Random, 4>& streams);

} // namespace c6
