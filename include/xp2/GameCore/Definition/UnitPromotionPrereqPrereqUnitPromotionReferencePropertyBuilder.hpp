#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2325640
    static const char * GetPropertySql();
    // XP2 declaration 0x2325650
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
};

} // namespace xp2::GameCore::Definition
