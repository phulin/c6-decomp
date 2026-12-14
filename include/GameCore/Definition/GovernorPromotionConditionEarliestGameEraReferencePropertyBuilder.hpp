#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder : public ScalerPropertyBuilder<GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::GovernorPromotionCondition * governorPromotionCondition, const GameCore::Definition::Era * earliestGameEraReference);
};

} // namespace GameCore::Definition
