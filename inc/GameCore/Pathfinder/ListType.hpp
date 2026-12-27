#pragma once

#include "Libraries.hpp"

namespace GameCore::Pathfinder {

enum class ListType : short { NO_CVASTARLIST = -1, CVASTARLIST_OPEN = 0, CVASTARLIST_CLOSED = 1, NUM_CVASTARLIST_TYPES = 2, };

} // namespace GameCore::Pathfinder
