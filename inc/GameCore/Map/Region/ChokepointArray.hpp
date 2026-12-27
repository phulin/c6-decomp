#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Region { class Chokepoint; }

#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Region {

using ChokepointArray = RecycledIDContainer<GameCore::Map::Region::Chokepoint, 8, 16>;

} // namespace GameCore::Map::Region
