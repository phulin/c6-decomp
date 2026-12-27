#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

namespace GameCore::WorldBuilder::Map {

using EdgeIndices = std::vector<GameCore::PlotCoord, std::allocator<GameCore::PlotCoord> >;

} // namespace GameCore::WorldBuilder::Map
