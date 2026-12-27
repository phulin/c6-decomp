#pragma once

#include "Libraries.hpp"

namespace GameCore::Map {

enum class EdgeNeighborDir : int { NORTH = 0, NORTHEAST = 1, EAST = 2, SOUTHEAST = 3, SOUTH = 4, SOUTHWEST = 5, WEST = 6, NORTHWEST = 7, INVALID = -1, };

} // namespace GameCore::Map
