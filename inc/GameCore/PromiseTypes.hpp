#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore {

enum class PromiseTypes : uint { PROMISE_DONT_SETTLE_NEAR_ME = static_cast<uint>(-86028203), PROMISE_KEEP_TROOPS_AWAY_FROM_ME = 1176542209, PROMISE_DONT_SPY_ON_ME = static_cast<uint>(-1030182756), PROMISE_DONT_DIG_UP_MY_ARTIFACTS = 323465375, PROMISE_DONT_CONVERT_MY_CITIES = static_cast<uint>(-279009087), PLEDGE_KEEP_TROOPS_AWAY_FROM_ME = static_cast<uint>(-1672109864), INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_PAID_FOR_PEACE = static_cast<uint>(-955995285), INCURSION_AGENDA_WITH_SHIELD_OR_ON_IT_AT_WAR_BONUS_APPLIED = static_cast<uint>(-2067420174), INCURSION_LIBERATED_CITY = 1651276340, NO_PROMISE = static_cast<uint>(-1), };

} // namespace GameCore
