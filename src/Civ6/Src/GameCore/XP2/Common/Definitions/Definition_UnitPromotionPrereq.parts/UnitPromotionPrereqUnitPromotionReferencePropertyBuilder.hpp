#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class UnitPromotion; }
namespace GameCore::Definition { class UnitPromotionPrereq; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class UnitPromotionPrereqUnitPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionPrereqUnitPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2325670
    static const char * GetPropertySql();
    // XP2 declaration 0x2325680
    static void AssignProperty(GameCore::Definition::UnitPromotionPrereq * unitPromotionPrereq, const GameCore::Definition::UnitPromotion * unitPromotionReference);
};

} // namespace GameCore::Definition
