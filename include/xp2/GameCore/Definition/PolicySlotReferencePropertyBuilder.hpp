#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class PolicySlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::PolicySlotReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x229ab20
    static const char * GetPropertySql();
    // XP2 declaration 0x229ab30
    static void AssignProperty(GameCore::Definition::Policy * policy, const GameCore::Definition::GovernmentSlot * slotReference);
};

} // namespace xp2::GameCore::Definition
