#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TerrainCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>;

} // namespace GameCore::Definition
