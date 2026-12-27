#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class ProposalType; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using ProposalTypeCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ProposalType>;

} // namespace GameCore::Definition
