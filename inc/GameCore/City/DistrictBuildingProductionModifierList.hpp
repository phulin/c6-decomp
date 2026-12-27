#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class DistrictBuildingProductionModifier; }

namespace GameCore::City {

using DistrictBuildingProductionModifierList = eastl::vector<GameCore::City::DistrictBuildingProductionModifier, eastl::allocator>;

} // namespace GameCore::City
