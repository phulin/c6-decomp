#pragma once

#include <cstdint>
#include <span>

namespace Simulation {
struct WorshipModifier {
    std::int32_t yield, percent;
    bool founder_only;
};
}

namespace Simulation::Religion {
using Id = std::int32_t;
using Q8 = std::int32_t;
inline constexpr Id none = -1;
inline constexpr std::uint32_t minor_level = 0xc2577075;

struct BeliefDefinitions;
struct FoundingEffects;

struct BeliefDefinitions {
    std::span<const std::uint32_t> hashes{};
    std::span<const std::uint32_t> class_hashes{}; // Indexed by belief.
    Id class_count = 0;
    [[nodiscard]] Id GetTypeIndex(std::uint32_t index_or_hash) const;
    [[nodiscard]] Id GetIndex(std::uint32_t index_or_hash) const;
};

enum class BeliefYieldType : Id {
    cities, followers, foreign_cities, foreign_followers, districts, cities_with_wonders
};

struct BeliefYield {
    BeliefYieldType kind;
    Id yield;
    std::int32_t amount;
    std::int32_t divisor;
    Id district = none;
};
}
