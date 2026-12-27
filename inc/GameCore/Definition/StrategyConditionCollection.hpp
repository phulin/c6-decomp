#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class StrategyCondition; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using StrategyConditionCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::StrategyCondition>;

} // namespace GameCore::Definition
