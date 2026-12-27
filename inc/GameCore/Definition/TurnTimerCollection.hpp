#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class TurnTimer; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using TurnTimerCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TurnTimer>;

} // namespace GameCore::Definition
