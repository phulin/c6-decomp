#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class PolicySlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::PolicySlotReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229ab20
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab30
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference);
};

} // namespace GameCore::Definition
