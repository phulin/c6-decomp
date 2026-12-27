#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "fastdelegate/FastDelegate5.hpp"

namespace GameCore::Pathfinder {

using AHeuristicDelegate = fastdelegate::FastDelegate5<int, int, int, int, FixedPointT<8>, int>;

} // namespace GameCore::Pathfinder
