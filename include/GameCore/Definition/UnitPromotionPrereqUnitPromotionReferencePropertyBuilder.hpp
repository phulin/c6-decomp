#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqUnitPromotionReferencePropertyBuilder : public ScalerPropertyBuilder<UnitPromotionPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325670
    static const char * GetPropertySql();
    // XP2 declaration 0x2325680
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * unitPromotionReference);
};

} // namespace GameCore::Definition
