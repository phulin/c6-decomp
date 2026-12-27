#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent_Terrain; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using RandomEvent_TerrainCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Terrain>;

} // namespace GameCore::Definition
