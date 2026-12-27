#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BuildingCondition; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using BuildingConditionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BuildingCondition>;

} // namespace GameCore::Definition
