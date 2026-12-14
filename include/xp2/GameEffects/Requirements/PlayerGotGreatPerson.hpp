#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerGotGreatPerson : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23bb0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23bb240
    // XP2 declaration 0x23bb2a0
    virtual ~PlayerGotGreatPerson();
private:
    float m_GreatPersonRatio;  // 0x88
    int m_MinimumDelta;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnGreatPersonGainedHandle;  // 0x90
};

} // namespace xp2::GameEffects::Requirements
