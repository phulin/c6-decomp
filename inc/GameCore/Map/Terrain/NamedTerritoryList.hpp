#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Terrain { class NamedTerritory; }

namespace GameCore::Map::Terrain {

using NamedTerritoryList = eastl::vector<GameCore::Map::Terrain::NamedTerritory, eastl::allocator>;

} // namespace GameCore::Map::Terrain
