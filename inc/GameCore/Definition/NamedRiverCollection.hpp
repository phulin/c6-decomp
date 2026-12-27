#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class NamedRiver; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using NamedRiverCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::NamedRiver>;

} // namespace GameCore::Definition
