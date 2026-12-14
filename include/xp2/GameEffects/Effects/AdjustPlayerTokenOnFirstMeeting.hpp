#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerTokenOnFirstMeeting : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2350ab0
    static const char * GetTypeName();
    // XP2 declaration 0x2350ac0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432410
    virtual ~AdjustPlayerTokenOnFirstMeeting();
    // XP2 declaration 0x249dac0
    AdjustPlayerTokenOnFirstMeeting();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
