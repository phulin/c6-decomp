#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder : public ScalerPropertyBuilder<UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325640
    static const char * GetPropertySql();
    // XP2 declaration 0x2325650
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
};

} // namespace GameCore::Definition
