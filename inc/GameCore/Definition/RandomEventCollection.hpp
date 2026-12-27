#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class RandomEvent; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using RandomEventCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>;

} // namespace GameCore::Definition
