#pragma once

#include "Libraries.hpp"

namespace GameCore {

enum class UnitAITypes : int { NO_UNIT_AI = -1, UNITAI_SETTLE = 0, UNITAI_BUILD = 1, UNITAI_EXPLORE = 2, UNITAI_COMBAT = 3, UNITAI_DEFENDER = 4, UNITAI_LEADER = 5, };

} // namespace GameCore
