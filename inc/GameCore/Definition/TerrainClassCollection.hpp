#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TerrainClass; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TerrainClassCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TerrainClass>;

} // namespace GameCore::Definition
