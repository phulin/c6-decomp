#pragma once

#include "Simulation/Economic.hpp"

#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace GameCore::Configuration::Game { struct Instance; }

namespace Simulation {

// Resolved for one item at the time of the query or update. Use identity
// multipliers for inapplicable plot conditions and ordinary buildings.
struct ProductionRules {
    std::int32_t cost = 0;
    std::uint32_t type_hash = 0;
    std::int32_t multiplier_q8 = 256;
    std::int32_t government_percent = 0;
    std::int32_t unit_percent = 0;
    std::int32_t district_percent = 0;
    std::int32_t wonder_percent = 0;
    std::int32_t prerequisite_district = -1;
    bool wonder = false;
    std::int32_t wonder_q8 = 256;
    std::int32_t non_wonder_q8 = 256;
    std::int32_t river_q8 = 256;
    std::int32_t natural_wonder_q8 = 256;
    std::int32_t adjacent_city_river_q8 = 256;
};

struct ProductionCosts {
    Economic economic{100};
    std::int32_t tech_percent = 0, civic_percent = 0, game_escalation = 0;
    std::int32_t era_chronology = -1;
    [[nodiscard]] std::int32_t ComputeCostEscalation(std::int32_t model, std::int32_t cost,
        std::int32_t parameter, std::int32_t count) const;
};

struct BuildingTraits {
    // A missing definition differs from an existing definition with no traits.
    std::optional<std::span<const std::int32_t>> civilization{}, leader{};
    std::optional<std::int32_t> start_chronology{};
    std::span<const std::pair<std::int32_t, std::int32_t>> overrides{};
};

struct BuildingCosts {
    const GameCore::Configuration::Game::Instance& configuration;
    // Indexed by StartEra and Feature collection positions respectively.
    std::span<const std::int32_t> production_rates;
    std::span<const std::uint32_t> feature_removal_counts{};
    [[nodiscard]] std::int32_t EraIndex(std::uint32_t type) const;
    [[nodiscard]] std::int32_t GetProductionRate() const;
};

// Resolved civilization and leader definitions. Leader traits are grouped
// in inheritance order, starting with the configured leader.
struct TrainingTraits {
    std::uint32_t level;
    bool can_found_cities = true;
    std::span<const std::int32_t> civilization{};
    std::vector<std::vector<std::int32_t>> leaders{};
};

} // namespace Simulation
