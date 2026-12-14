#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustAllGreatWorksTourismModifier : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23cd2d0
    static const char * GetTypeName();
    // XP2 declaration 0x23cd2e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24373a0
    virtual ~AdjustAllGreatWorksTourismModifier();
    // XP2 declaration 0x25e43e0
    AdjustAllGreatWorksTourismModifier();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
