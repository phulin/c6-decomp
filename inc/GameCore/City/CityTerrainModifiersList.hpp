#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct TerrainModifiers; }

namespace GameCore::City {

using CityTerrainModifiersList = eastl::vector<GameCore::City::TerrainModifiers, eastl::allocator>;

} // namespace GameCore::City
