#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class MutuallyExclusiveBuilding; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using MutuallyExclusiveBuildingReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>;

} // namespace GameCore::Definition
