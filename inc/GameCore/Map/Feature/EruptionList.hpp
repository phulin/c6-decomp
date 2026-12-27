#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Feature { struct Eruption; }

namespace GameCore::Map::Feature {

using EruptionList = eastl::vector<GameCore::Map::Feature::Eruption, eastl::allocator>;

} // namespace GameCore::Map::Feature
