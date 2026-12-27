#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class BarbarianTribe; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using BarbarianTribeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BarbarianTribe>;

} // namespace GameCore::Definition
