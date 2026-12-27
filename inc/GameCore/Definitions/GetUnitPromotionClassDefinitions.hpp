#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitPromotionClass; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> & GetUnitPromotionClassDefinitions();

} // namespace GameCore::Definitions
