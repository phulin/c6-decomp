#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerIncomeLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2385970
    static const char * GetTypeName();
    // XP2 declaration 0x2385980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2385b20
    // XP2 declaration 0x2385b80
    virtual ~PlayerIncomeLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_YieldRatio;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnStartHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
