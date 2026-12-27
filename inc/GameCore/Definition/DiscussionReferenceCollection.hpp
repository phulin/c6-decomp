#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Discussion; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using DiscussionReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Discussion>;

} // namespace GameCore::Definition
