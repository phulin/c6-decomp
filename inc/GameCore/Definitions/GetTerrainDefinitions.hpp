#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Terrain; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain> & GetTerrainDefinitions();

} // namespace GameCore::Definitions
