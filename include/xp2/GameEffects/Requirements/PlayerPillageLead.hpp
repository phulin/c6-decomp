#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerPillageLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c27d0
    static const char * GetTypeName();
    // XP2 declaration 0x23c27e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c2980
    // XP2 declaration 0x23c29e0
    virtual ~PlayerPillageLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_Ratio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
