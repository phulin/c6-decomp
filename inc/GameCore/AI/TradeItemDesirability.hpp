#pragma once

#include "Libraries.hpp"

namespace GameCore::AI {

enum class TradeItemDesirability : int { DESIRED = 0, NEUTRAL = 1, DISFAVORED = 2, POOR = 3, FORBIDDEN = 4, };

} // namespace GameCore::AI
