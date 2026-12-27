#pragma once

#include "Libraries.hpp"

namespace GameCore {

enum class OrderTypes : int { NO_ORDER = -1, ORDER_TRAIN = 0, ORDER_CONSTRUCT = 1, ORDER_ZONE = 2, ORDER_ADVANCE = 3, ORDER_BUY_PLOT = 4, ORDER_ADD_CITZEN = 5, ORDER_SWAP_TILE_OWNER = 6, ORDER_REMOVE = 7, ORDER_SWAP_ENTRY = 8, ORDER_MOVE_ENTRY = 9, };

} // namespace GameCore
