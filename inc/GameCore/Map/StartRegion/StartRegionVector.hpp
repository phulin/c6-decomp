#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::StartRegion { class Instance; }

namespace GameCore::Map::StartRegion {

using StartRegionVector = eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>;

} // namespace GameCore::Map::StartRegion
