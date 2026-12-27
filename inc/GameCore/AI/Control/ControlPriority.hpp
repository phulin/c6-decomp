#pragma once

#include "Libraries.hpp"

namespace GameCore::AI::Control {

enum class ControlPriority : int { CP_INVALID_PRIORITY = -1, CP_DEFAULT_PRIORITY = 0, CP_LOW_PRIORITY = 1, CP_MEDIUM_PRIORITY = 2, CP_HIGH_PRIORITY = 3, CP_STRATEGIC_PRIORITY = 4, CP_NUM_PRIORITIES = 5, };

} // namespace GameCore::AI::Control
