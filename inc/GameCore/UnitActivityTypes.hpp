#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore {

enum class UnitActivityTypes : uint { NO_ACTIVITY = static_cast<uint>(-1), ACTIVITY_AWAKE = 1797587246, ACTIVITY_HOLD = 75236491, ACTIVITY_SLEEP = 38434027, ACTIVITY_HEAL = static_cast<uint>(-1298237662), ACTIVITY_SENTRY = static_cast<uint>(-793848223), ACTIVITY_INTERCEPT = 1609677791, ACTIVITY_OPERATION = 1225574625, ACTIVITY_JUMP = static_cast<uint>(-1140519014), };

} // namespace GameCore
