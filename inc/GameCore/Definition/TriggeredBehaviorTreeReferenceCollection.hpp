#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TriggeredBehaviorTree; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using TriggeredBehaviorTreeReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TriggeredBehaviorTree>;

} // namespace GameCore::Definition
