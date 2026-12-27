#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class War; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using WarCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::War>;

} // namespace GameCore::Definition
