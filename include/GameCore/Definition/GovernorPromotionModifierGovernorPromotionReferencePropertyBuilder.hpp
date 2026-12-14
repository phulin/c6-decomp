#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2295a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a90
    static void AssignProperty(GameCore::Definition::GovernorPromotionModifier * governorPromotionModifier, const GameCore::Definition::GovernorPromotion * governorPromotionReference);
};

} // namespace GameCore::Definition
