#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct BuildingName; }

namespace GameCore::City {

using BuildingNameArray = eastl::vector<GameCore::City::BuildingName, eastl::allocator>;

} // namespace GameCore::City
