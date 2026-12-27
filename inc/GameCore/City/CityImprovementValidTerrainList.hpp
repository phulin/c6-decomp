#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct ImprovementValidTerrain; }

namespace GameCore::City {

using CityImprovementValidTerrainList = eastl::vector<GameCore::City::ImprovementValidTerrain, eastl::allocator>;

} // namespace GameCore::City
