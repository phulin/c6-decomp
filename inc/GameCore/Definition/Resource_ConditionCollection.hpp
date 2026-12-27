#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Resource_Condition; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using Resource_ConditionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource_Condition>;

} // namespace GameCore::Definition
