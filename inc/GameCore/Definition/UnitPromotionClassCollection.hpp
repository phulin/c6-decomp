#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitPromotionClass; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definition {

using UnitPromotionClassCollection = GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>;

} // namespace GameCore::Definition
