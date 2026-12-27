#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Territory { class Instance; }

#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Territory {

using TerritoryArray = RecycledIDContainer<GameCore::Map::Territory::Instance, 8, 16>;

} // namespace GameCore::Map::Territory
