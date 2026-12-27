#pragma once

#include "Libraries.hpp"

namespace GameCore::Events::TurnRequest {

enum class RequestSubTypes : unsigned int { NONE = static_cast<unsigned int>(-1225125244), AUTOMATION = 1024687662, DIPLOMACY = static_cast<unsigned int>(-59564507), UNIT_NEEDS_ORDERS = 83914202, APP_UI = static_cast<unsigned int>(-703889836), MESSAGE_UNREADY = 177856364, UserForced = 1913349224, TurnTimerExpired = 1174530761, };

} // namespace GameCore::Events::TurnRequest
