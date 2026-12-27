#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class GovernorPromotionCondition; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionConditionEarliestGameEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22959f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a30
    static void AssignProperty(GameCore::Definition::GovernorPromotionCondition * governorPromotionCondition, const GameCore::Definition::Era * earliestGameEraReference);
};

} // namespace GameCore::Definition
