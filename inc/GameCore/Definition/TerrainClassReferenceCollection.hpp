#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TerrainClass; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using TerrainClassReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>;

} // namespace GameCore::Definition
