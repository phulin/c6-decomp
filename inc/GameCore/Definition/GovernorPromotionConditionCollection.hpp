#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernorPromotionCondition; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernorPromotionConditionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotionCondition>;

} // namespace GameCore::Definition
