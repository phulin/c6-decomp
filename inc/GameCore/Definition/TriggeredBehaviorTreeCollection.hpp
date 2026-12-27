#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TriggeredBehaviorTree; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TriggeredBehaviorTreeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TriggeredBehaviorTree>;

} // namespace GameCore::Definition
