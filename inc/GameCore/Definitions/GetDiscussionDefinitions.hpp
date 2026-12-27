#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Discussion; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion> & GetDiscussionDefinitions();

} // namespace GameCore::Definitions
