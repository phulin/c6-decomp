#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Season; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using SeasonCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Season>;

} // namespace GameCore::Definition
