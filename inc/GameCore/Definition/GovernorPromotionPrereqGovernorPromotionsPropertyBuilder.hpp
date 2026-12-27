#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class GovernorPromotion; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GovernorPromotionReferenceCollection.hpp"

namespace GameCore::Definition {

class GovernorPromotionPrereqGovernorPromotionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion> > {
public:
    // XP2 declaration 0x22959c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22959d0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
};

} // namespace GameCore::Definition
