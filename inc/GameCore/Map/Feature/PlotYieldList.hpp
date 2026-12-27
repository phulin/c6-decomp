#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Feature { class FeatureYields; }

namespace GameCore::Map::Feature {

using PlotYieldList = eastl::vector<GameCore::Map::Feature::FeatureYields, eastl::allocator>;

} // namespace GameCore::Map::Feature
