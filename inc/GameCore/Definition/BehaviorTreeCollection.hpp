#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BehaviorTree; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using BehaviorTreeCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::BehaviorTree>;

} // namespace GameCore::Definition
