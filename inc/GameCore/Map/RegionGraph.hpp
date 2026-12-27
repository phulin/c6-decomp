#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class RegionCell; }

namespace GameCore::Map {

using RegionGraph = eastl::vector<GameCore::Map::RegionCell, eastl::allocator>;

} // namespace GameCore::Map
