#include "CivTech/Libs/Math/Common/Math_Random.h"

namespace Math {

namespace {
constexpr std::uint64_t Multiplier = 0x5851f42d4c957f2dULL;
constexpr std::uint64_t Increment = 3;

std::uint32_t Rotate(std::uint32_t bits, std::uint32_t turn) {
    const std::uint32_t back = (~turn + 1) & 31;
    return (bits >> turn) | (bits << back);
}

std::uint32_t Next(internal_state& random) {
    const std::uint64_t old = random.state;
    random.state = old * Multiplier + random.inc;
    const std::uint32_t bits = static_cast<std::uint32_t>(((old >> 18) ^ old) >> 27);
    const std::uint32_t turn = static_cast<std::uint32_t>(old >> 59);
    return Rotate(bits, turn);
}

void Start(internal_state& random, std::uint64_t seed, std::uint64_t sequence) {
    random.state = 0;
    random.inc = (sequence << 1) | 1;
    Next(random);
    random.state += seed;
    Next(random);
}
} // namespace

// Linux Civ6 VA 0x3c087b4
RandomPCG32::RandomPCG32() : m_kState{0x08f5dc87e5c07d8aULL, Increment} {}

// Linux Civ6 VA 0x3c087c0
RandomPCG32::RandomPCG32(unsigned int seed) { Seed(seed); }

// Linux Civ6 VA 0x3c08814
RandomPCG32::~RandomPCG32() {}

// Linux Civ6 VA 0x3c087ea
void RandomPCG32::Seed(unsigned int seed) { Start(m_kState, seed, 1); }

// Linux Civ6 VA 0x3c08816
unsigned int RandomPCG32::Rand() { return Next(m_kState); }

// Linux Civ6 VA 0x3c08850
float RandomPCG32::fRand() { return static_cast<float>(Rand()) * (1.0f / 4294967296.0f); }

} // namespace Math
