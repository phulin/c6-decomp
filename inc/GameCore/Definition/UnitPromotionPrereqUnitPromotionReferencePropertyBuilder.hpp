#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class UnitPromotion; }
namespace GameCore::Definition { class UnitPromotionPrereq; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class UnitPromotionPrereqUnitPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325670
    static const char * GetPropertySql();
    // XP2 declaration 0x2325680
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * unitPromotionReference);
};

} // namespace GameCore::Definition
