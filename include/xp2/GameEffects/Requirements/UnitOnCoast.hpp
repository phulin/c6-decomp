#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class UnitOnCoast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2397fc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2398100
    // XP2 declaration 0x2398160
    virtual ~UnitOnCoast();
private:
    bool m_bWater;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitMovedEventHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
