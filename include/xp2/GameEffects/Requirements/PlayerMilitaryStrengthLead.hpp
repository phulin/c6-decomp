#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerMilitaryStrengthLead : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2387ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2387ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23880e0
    // XP2 declaration 0x2388140
    virtual ~PlayerMilitaryStrengthLead();
private:
    int m_MinimumDelta;  // 0x88
    float m_StrengthRatio;  // 0x8c
    GameCore::DomainTypes m_MilitaryType;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnTurnStartedHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
