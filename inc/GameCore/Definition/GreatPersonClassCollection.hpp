#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GreatPersonClass; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GreatPersonClassCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>;

} // namespace GameCore::Definition
