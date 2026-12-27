#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ProposalBlocker; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ProposalBlockerCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalBlocker>;

} // namespace GameCore::Definition
