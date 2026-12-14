#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionClassReferencePropertyBuilder : public ScalerPropertyBuilder<UnitPromotionClassReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

} // namespace GameCore::Definition
