#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Region { class Instance; }

#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Region {

using RegionArray = RecycledIDContainer<GameCore::Map::Region::Instance, 8, 16>;

} // namespace GameCore::Map::Region
