#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

using PlotCoordVector = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI
