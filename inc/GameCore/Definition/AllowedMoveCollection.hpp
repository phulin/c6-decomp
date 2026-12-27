#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class AllowedMove; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using AllowedMoveCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AllowedMove>;

} // namespace GameCore::Definition
