#pragma once

#include "Libraries.hpp"

namespace GameCore::Combat {

enum CHECK_OPTIONS { NO_OPTIONS = 0, MUST_BE_AT_WAR = 1, MUST_BE_POTENTIAL_ENEMY = 2, MUST_BE_ABLE_TO_MOVE = 4, CAN_BE_NON_COMBAT = 8, MUST_NOT_BE_AIR_UNIT = 16, BYPASS_COMBAT_UNIT = 32, USE_ATTACKER_VISIBLITY = 64, NO_SUPPORT_UNITS = 128, CAN_SEE_PLOT = 256, };

} // namespace GameCore::Combat
