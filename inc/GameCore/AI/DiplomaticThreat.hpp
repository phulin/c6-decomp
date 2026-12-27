#pragma once

#include "Libraries.hpp"

namespace GameCore::AI {

enum class DiplomaticThreat : int { UNKNOWN_THREAT = -1, INVALID_THREAT = 0, MAJOR_THREAT = 1, MODERATE_THREAT = 2, MINOR_THREAT = 3, NO_THREAT = 4, };

} // namespace GameCore::AI
