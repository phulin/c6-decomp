#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GovernorPromotion; }
namespace GameCore::Definition { class GovernorPromotionModifier; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorPromotionModifierGovernorPromotionReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295a50
    static const char * GetPropertySql();
    // XP2 declaration 0x2295a90
    static void AssignProperty(GameCore::Definition::GovernorPromotionModifier * governorPromotionModifier, const GameCore::Definition::GovernorPromotion * governorPromotionReference);
};

} // namespace GameCore::Definition
