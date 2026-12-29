#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Terrain {

using PlotIndexArray = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::WorldBuilder::Terrain

namespace Data { class TypedVariantMap; }

namespace GameCore::WorldBuilder::Terrain {

using ResultsType = ::Data::TypedVariantMap;

} // namespace GameCore::WorldBuilder::Terrain

namespace GameCore::WorldBuilder::Terrain {

enum class PlacementResult : int { NO_CUSTOM_PLACEMENT_RULE = 0, CUSTOM_PLACEMENT_RULE_SUCCEEDED = 1, CUSTOM_PLACEMENT_RULE_FAILED = 2, };

} // namespace GameCore::WorldBuilder::Terrain
