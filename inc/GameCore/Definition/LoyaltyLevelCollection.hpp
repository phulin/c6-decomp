#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class LoyaltyLevel; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using LoyaltyLevelCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::LoyaltyLevel>;

} // namespace GameCore::Definition
