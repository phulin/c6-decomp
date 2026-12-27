#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Quest; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Quest> & GetQuestDefinitions();

} // namespace GameCore::Definitions
