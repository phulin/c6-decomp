#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionPrereqGovernorPromotionsPropertyBuilder : public CollectionPropertyBuilder<GovernorPromotionPrereqGovernorPromotionsPropertyBuilder, GovernorPromotionReferenceCollection> {
public:
    // XP2 declaration 0x22959c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22959d0
    static void AssignProperty(GameCore::Definition::GovernorPromotion * governorPromotion, GameCore::Definition::GovernorPromotionReferenceCollection && prereqGovernorPromotions);
};

} // namespace GameCore::Definition
