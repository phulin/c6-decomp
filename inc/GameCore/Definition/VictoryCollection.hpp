#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Victory; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using VictoryCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory>;

} // namespace GameCore::Definition
