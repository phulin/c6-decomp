#pragma once

#include "Libraries.hpp"

namespace GameCore::City { struct DynamicAdjacencyBonus; }

namespace GameCore::City {

using DynamicBonusList = eastl::vector<GameCore::City::DynamicAdjacencyBonus, eastl::allocator>;

} // namespace GameCore::City
