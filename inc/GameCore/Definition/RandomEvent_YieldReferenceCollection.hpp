#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent_Yield; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using RandomEvent_YieldReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield>;

} // namespace GameCore::Definition
