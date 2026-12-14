#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPromotionClassReferencePropertyBuilder : public ScalerPropertyBuilder<UnitPromotionPromotionClassReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

} // namespace GameCore::Definition
