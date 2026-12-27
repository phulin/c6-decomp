#pragma once

#include "Libraries.hpp"

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Player {

using ImprovementPlotVec = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::Player
