#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Map; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using MapCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Map>;

} // namespace GameCore::Definition
