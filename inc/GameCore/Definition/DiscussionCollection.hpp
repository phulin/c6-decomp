#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Discussion; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using DiscussionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>;

} // namespace GameCore::Definition
