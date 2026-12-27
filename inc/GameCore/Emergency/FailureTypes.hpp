#pragma once

#include "Libraries.hpp"

namespace GameCore::Emergency {

enum FailureTypes { NO_FAILURE = -1, CITY_ORIGINAL_OWNER = 0, CITY_PREVIOUS_OWNER = 1, CITY_GIFTED = 2, CITY_DESTROYED = 3, TARGET_DEFEATED = 4, NUM_FAILURETYPES = 5, };

} // namespace GameCore::Emergency
