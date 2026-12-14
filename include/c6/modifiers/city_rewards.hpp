#pragma once

#include "c6/modifiers/attachment_effects.hpp"
#include "c6/production.hpp"

namespace c6::builder { struct World; }
namespace c6::civics { struct TourismWorld; }

namespace c6::modifiers {

// Bound to live city and player managers. Definition names are in database index order.
struct CityRewardBindings {
    builder::World& world;
    std::span<const std::string> yield_types{}, feature_types{};
    std::span<const ArgumentFunction> functions{};
    std::function<const civics::TourismWorld&(Id owner)> tourism{};
    std::function<ProductionCostQueries(const found_city::Record&)> costs{};
    std::function<ProductionRules(const found_city::Record&)> rules{};
    std::function<const BuildingCompletion*(const found_city::Record&)> completion{};
};

} // namespace c6::modifiers
