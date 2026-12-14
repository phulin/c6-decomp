#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitInEmergencyTargetTerritory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c9ea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c9f80
    // XP2 declaration 0x23c9fe0
    virtual ~UnitInEmergencyTargetTerritory();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
