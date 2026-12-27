#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class StartingBuilding; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using StartingBuildingCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::StartingBuilding>;

} // namespace GameCore::Definition
