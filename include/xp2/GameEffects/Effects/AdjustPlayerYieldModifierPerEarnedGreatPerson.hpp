#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerYieldModifierPerEarnedGreatPerson : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2352af0
    static const char * GetTypeName();
    // XP2 declaration 0x2352b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432740
    virtual ~AdjustPlayerYieldModifierPerEarnedGreatPerson();
    // XP2 declaration 0x24a60d0
    AdjustPlayerYieldModifierPerEarnedGreatPerson();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
