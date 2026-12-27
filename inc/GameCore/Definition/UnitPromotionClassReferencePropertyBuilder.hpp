#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Unit; }
namespace GameCore::Definition { class UnitPromotionClass; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23244d0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

} // namespace GameCore::Definition
