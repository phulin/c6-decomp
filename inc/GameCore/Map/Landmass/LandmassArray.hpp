#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Landmass { class Instance; }

#include "RecycledIDContainer.hpp"

namespace GameCore::Map::Landmass {

using LandmassArray = RecycledIDContainer<GameCore::Map::Landmass::Instance, 8, 16>;

} // namespace GameCore::Map::Landmass
