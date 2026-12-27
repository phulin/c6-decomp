#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent_Terrain; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using RandomEvent_TerrainReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain>;

} // namespace GameCore::Definition
