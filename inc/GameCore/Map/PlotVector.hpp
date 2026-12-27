#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

namespace GameCore::Map {

using PlotVector = eastl::vector<GameCore::Map::Plot::Instance, eastl::allocator>;

} // namespace GameCore::Map
