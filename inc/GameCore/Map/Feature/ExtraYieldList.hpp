#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Feature { struct ExtraYield; }

namespace GameCore::Map::Feature {

using ExtraYieldList = eastl::vector<GameCore::Map::Feature::ExtraYield, eastl::allocator>;

} // namespace GameCore::Map::Feature
