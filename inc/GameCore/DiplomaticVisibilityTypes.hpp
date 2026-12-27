#pragma once

#include "Libraries.hpp"

namespace GameCore {

enum class DiplomaticVisibilityTypes : int { NO_VISIBILITY = -1, VISIBILITY_NONE = 0, VISIBILITY_LIMITED = 1, VISIBILITY_FULL = 2, VISIBILITY_SECRET = 3, VISIBILITY_TOP_SECRET = 4, NUM_VISIBILITY_TYPES = 5, };

} // namespace GameCore
