#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Feature_UnitMovement; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using Feature_UnitMovementCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature_UnitMovement>;

} // namespace GameCore::Definition
