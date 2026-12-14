#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotionPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2325270
    static const char * GetPropertySql();
    // XP2 declaration 0x2325280
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

} // namespace xp2::GameCore::Definition
