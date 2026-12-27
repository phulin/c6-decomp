#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

namespace GameCore::Map::River {

using PlotIndexPairVectorPtr = const eastl::vector<GameCore::PlotCoord, eastl::allocator> *;

} // namespace GameCore::Map::River
