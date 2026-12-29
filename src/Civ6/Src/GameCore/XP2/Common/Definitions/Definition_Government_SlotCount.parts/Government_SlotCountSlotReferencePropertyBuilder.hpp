#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class GovernmentSlot; }
namespace GameCore::Definition { class Government_SlotCount; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Government_SlotCountSlotReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Government_SlotCountSlotReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2294e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2294ed0
    static void AssignProperty(GameCore::Definition::Government_SlotCount * government_SlotCount, const GameCore::Definition::GovernmentSlot * slotReference);
};

} // namespace GameCore::Definition
