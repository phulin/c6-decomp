#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerTourismLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23c34a0
    static const char * GetTypeName();
    // XP2 declaration 0x23c34b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c3650
    // XP2 declaration 0x23c36b0
    virtual ~PlayerTourismLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_Ratio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStartHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
