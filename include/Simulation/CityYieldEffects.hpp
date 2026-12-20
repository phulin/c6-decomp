#pragma once

#include "Simulation/Economic.hpp"
#include "Simulation/PlotYield/Change.hpp"

#include <cstddef>
#include <cstdint>
#include <vector>

namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation {

[[nodiscard]] std::size_t CityYieldCount(const GameCore::Map::Improvement::Yields& rules);

struct CityYieldEffects {
    std::int32_t extra_per_population_q8 = 0, per_district = 0;
    std::int32_t great_works = 0, per_resource_count = 0, per_resource_type = 0;
    std::int32_t change = 0, project_q8 = 0, from_faith_percent = 0;
    std::int32_t follower_percent = 0, per_title_percent_q8 = 0;
    std::int32_t modifier_percent = 0, diplomatic_percent = 0;
    std::int32_t powered_row_bonus = 0, regional_stacking = 0;
};

struct BuildingAdjustment {
    std::int32_t building, yield, amount;
};

struct FeatureAdjustment {
    std::int32_t feature, yield, amount;
};

struct RegionalDistrict {
    std::int32_t range = 0;
    std::vector<PlotYield::Change> extra{};
};

struct HappinessYield {
    Happiness happiness;
    std::int32_t yield, percent;
    std::int32_t person_class = -1, points = 0;
};

} // namespace Simulation
