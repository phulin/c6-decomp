#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernorPromotion; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using GovernorPromotionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>;

} // namespace GameCore::Definition
