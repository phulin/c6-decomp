#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::River { class Instance; }

namespace GameCore::Map::River {

using RiverList = eastl::vector<GameCore::Map::River::Instance *, eastl::allocator>;

} // namespace GameCore::Map::River
