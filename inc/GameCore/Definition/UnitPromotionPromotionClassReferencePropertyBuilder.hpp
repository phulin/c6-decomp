#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitPromotion; }
namespace GameCore::Definition { class UnitPromotionClass; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPromotionClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325270
    static const char * GetPropertySql();
    // XP2 declaration 0x2325280
    static void AssignProperty(GameCore::Definition::UnitPromotion * unitPromotion, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};

} // namespace GameCore::Definition
