#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class PlayerAdjustEnvoysNonSpecialty : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236fdb0
    static const char * GetTypeName();
    // XP2 declaration 0x236fdc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434b80
    virtual ~PlayerAdjustEnvoysNonSpecialty();
    // XP2 declaration 0x24f5670
    PlayerAdjustEnvoysNonSpecialty();
private:
    int m_iAmount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
