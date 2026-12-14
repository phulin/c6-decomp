#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x22959f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a30
    static void AssignProperty(GameCore::Definition::GovernorPromotionCondition * governorPromotionCondition, const GameCore::Definition::Era * earliestGameEraReference);
};

} // namespace xp2::GameCore::Definition
