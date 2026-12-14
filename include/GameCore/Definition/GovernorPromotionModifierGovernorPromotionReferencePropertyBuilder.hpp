#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder : public ScalerPropertyBuilder<GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GovernorPromotionModifier * governorPromotionModifier, const GameCore::Definition::GovernorPromotion * governorPromotionReference);
};

} // namespace GameCore::Definition
