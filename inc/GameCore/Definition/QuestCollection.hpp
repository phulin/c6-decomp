#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Quest; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using QuestCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest>;

} // namespace GameCore::Definition
