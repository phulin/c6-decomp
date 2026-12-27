#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Continent { class Instance; }

namespace GameCore::Map::Continent {

using ContVector = eastl::vector<GameCore::Map::Continent::Instance, eastl::allocator>;

} // namespace GameCore::Map::Continent
