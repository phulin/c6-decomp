#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct TerrainClassYieldImprovementModifiers; }

namespace GameCore::City {

using TerrainClassYieldImprovementModifiersList = eastl::vector<GameCore::City::TerrainClassYieldImprovementModifiers, eastl::allocator>;

} // namespace GameCore::City
