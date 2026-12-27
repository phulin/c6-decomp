#pragma once

#include "Libraries.hpp"

namespace GameCore::AI {

enum class CityDisposition : int { OCCUPY = 0, LIBERATE_PREVIOUS_OWNER = 1, LIBERATE_ORIGINAL_OWNER = 2, RAZE = 3, REJECT = 4, };

} // namespace GameCore::AI
