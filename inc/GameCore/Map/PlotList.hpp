#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

namespace GameCore::Map {

using PlotList = eastl::vector<GameCore::PlotCoord, eastl::allocator>;

} // namespace GameCore::Map
