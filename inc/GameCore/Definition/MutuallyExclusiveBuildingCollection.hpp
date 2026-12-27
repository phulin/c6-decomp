#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MutuallyExclusiveBuilding; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using MutuallyExclusiveBuildingCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::MutuallyExclusiveBuilding>;

} // namespace GameCore::Definition
