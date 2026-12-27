#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent_Yield; }

#include "GameCore/Definition/DefinitionCollection.hpp"

namespace GameCore::Definition {

using RandomEvent_YieldCollection = GameCore::Definition::DefinitionCollection<GameCore::Definition::RandomEvent_Yield>;

} // namespace GameCore::Definition
