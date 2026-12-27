#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernmentTier; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernmentTierCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernmentTier>;

} // namespace GameCore::Definition
