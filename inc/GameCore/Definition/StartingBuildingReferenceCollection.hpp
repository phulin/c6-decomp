#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class StartingBuilding; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using StartingBuildingReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>;

} // namespace GameCore::Definition
