#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedSea; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NamedSeaCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedSea>;

} // namespace GameCore::Definition
