#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitPromotion; }

#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

using UnitPromotionReferenceCollection = GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitPromotion>;

} // namespace GameCore::Definition
