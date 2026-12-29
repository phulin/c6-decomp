#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GovernmentSlot; }
namespace GameCore::Definition { class Policy; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class PolicySlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::PolicySlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229ab20
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab30
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference);
};

} // namespace GameCore::Definition
