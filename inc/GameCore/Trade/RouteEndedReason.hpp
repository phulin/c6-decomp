#pragma once

#include "Libraries.hpp"

namespace GameCore::Trade {

enum class RouteEndedReason : int { EXPIRED = 0, CANCELED = 1, PLUNDERED = 2, UNIT_DESTROYED = 3, CITY_DESTROYED = 4, PLAYER_DESTROYED = 5, WAR_DECLARED = 6, DISABLED_BY_EFFECT = 7, };

} // namespace GameCore::Trade
