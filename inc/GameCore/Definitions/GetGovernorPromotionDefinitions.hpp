#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernorPromotion; }

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"

namespace GameCore::Definitions {

const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion> & GetGovernorPromotionDefinitions();

} // namespace GameCore::Definitions
