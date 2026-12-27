#pragma once

#include "Libraries.hpp"

namespace GameCore::AI {

enum class DiplomaticTriggers : int { NO_TRIGGER = -1, GO_TO_WAR = 0, MAKE_PEACE = 1, DENOUNCE = 2, DENOUNCE_EXPIRES = 3, DECLARE_FRIENDSHIP = 4, DECLARE_FRIENDSHIP_EXPIRES = 5, DECLARE_ALLIANCE = 6, LEAVE_ALLIANCE = 7, };

} // namespace GameCore::AI
