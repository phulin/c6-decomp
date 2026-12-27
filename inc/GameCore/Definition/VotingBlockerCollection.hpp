#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class VotingBlocker; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using VotingBlockerCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::VotingBlocker>;

} // namespace GameCore::Definition
