#pragma once

#include "GameCore/City/BuildQueue.hpp"
#include "Simulation/FoundCity/Types.hpp"

#include <cstddef>
#include <span>

namespace Simulation { struct UnitBuildingPrerequisite; }
namespace GameCore::City { struct Placement; }
namespace GameCore::Map::Improvement { struct Yields; }

namespace Simulation::FoundCity {

// Local bindings for the global services and definition tables used by XP2.
struct CityConstruction {
    GameCore::City::Placement* world = nullptr;
    GameCore::Map::Improvement::Yields* rules = nullptr;
    ProductionCatalogSizes production{};
    std::span<const UnitBuildingPrerequisite> prerequisites{};
    std::size_t yield_count = 6;
    Id loyalty = 100;
};

} // namespace Simulation::FoundCity
