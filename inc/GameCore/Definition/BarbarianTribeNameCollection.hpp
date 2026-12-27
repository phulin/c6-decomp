#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BarbarianTribeName; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using BarbarianTribeNameCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribeName>;

} // namespace GameCore::Definition
