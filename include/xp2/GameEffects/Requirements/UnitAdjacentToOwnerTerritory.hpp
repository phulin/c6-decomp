#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitAdjacentToOwnerTerritory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2395ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2395fd0
    // XP2 declaration 0x2396030
    virtual ~UnitAdjacentToOwnerTerritory();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
