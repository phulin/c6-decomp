#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Area { class Instance; }

#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Area {

using AreaArray = RecycledIDContainer<GameCore::Map::Area::Instance, 8, 16>;

} // namespace GameCore::Map::Area
