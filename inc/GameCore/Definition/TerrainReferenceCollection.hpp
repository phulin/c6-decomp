#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using TerrainReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>;

} // namespace GameCore::Definition
