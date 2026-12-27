#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class StrategyCondition; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using StrategyConditionReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition>;

} // namespace GameCore::Definition
