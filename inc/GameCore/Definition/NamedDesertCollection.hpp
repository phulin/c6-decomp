#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedDesert; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NamedDesertCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedDesert>;

} // namespace GameCore::Definition
