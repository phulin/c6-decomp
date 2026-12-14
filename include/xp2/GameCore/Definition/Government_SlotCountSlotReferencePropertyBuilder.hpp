#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Government_SlotCountSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2294e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2294ed0
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::GovernmentSlot * slotReference);
};

} // namespace xp2::GameCore::Definition
