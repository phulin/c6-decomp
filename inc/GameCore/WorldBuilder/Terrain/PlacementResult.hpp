#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder::Terrain {

enum class PlacementResult : int { NO_CUSTOM_PLACEMENT_RULE = 0, CUSTOM_PLACEMENT_RULE_SUCCEEDED = 1, CUSTOM_PLACEMENT_RULE_FAILED = 2, };

} // namespace GameCore::WorldBuilder::Terrain
