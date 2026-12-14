#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class UnitPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::UnitPromotionClassReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x23244c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23244d0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

} // namespace xp2::GameCore::Definition
