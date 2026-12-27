#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitPromotion; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitPromotionCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotion>;

} // namespace GameCore::Definition
