#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::River { struct Flood; }

namespace GameCore::Map::River {

using FloodList = eastl::vector<GameCore::Map::River::Flood, eastl::allocator>;

} // namespace GameCore::Map::River
