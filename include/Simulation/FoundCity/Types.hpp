#pragma once

#include "Simulation/Initialization/Types.hpp"

#include <optional>
#include <vector>

namespace Simulation::FoundCity {

using Initialization::Hash;
using Initialization::Id;

struct Feature {
    bool settlement = true, removable = false;
};

struct StartingBuilding {
    Id building, district;
    std::optional<Id> difficulty{};
    bool minor_only = false;
};

struct Era {
    Id capital_population = 1, other_population = 1;
    Id capital_housing = 0, other_housing = 0;
    Id capital_amenities = 0, other_amenities = 0, tiles = 0;
    std::vector<StartingBuilding> buildings{};
};

enum class Step {
    feature_removed, initialized, appeal, district_complete, valid_domains,
    population, expel, activate_improvement, annexed, district_costs, city_ai,
    starting_buildings, created, new_continent, capital_changed, failed_placement,
    identity_created, delayed_death, remove_sight, formation_changed, renamed
};

} // namespace Simulation::FoundCity
