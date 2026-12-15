#pragma once

#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/City/ProductionRules.hpp"

namespace Simulation { struct BuildingCompletion; }
namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::Civics { struct TourismWorld; }

namespace Simulation::Modifiers {

// Bound to live city and player managers. Definition names are in database index order.
struct CityRewardBindings {
    GameCore::Map::Improvement::Builder& world;
    std::span<const std::string> yield_types{}, feature_types{};
    std::span<const GameEffects::ArgumentFunction> functions{};
    std::function<const Simulation::Civics::TourismWorld&(Id owner)> tourism{};
    std::function<ProductionRules(const GameCore::City::Instance&)> rules{};
    std::function<const BuildingCompletion*(const GameCore::City::Instance&)> completion{};
};

} // namespace Simulation::Modifiers
