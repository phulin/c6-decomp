#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder : public ScalerPropertyBuilder<UnitPromotionPrereqPrereqUnitPromotionReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * prereqUnitPromotionReference);
};

} // namespace GameCore::Definition
