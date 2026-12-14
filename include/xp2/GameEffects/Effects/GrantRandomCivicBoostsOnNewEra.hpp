#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantRandomCivicBoostsOnNewEra : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236cb10
    static const char * GetTypeName();
    // XP2 declaration 0x236cb20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434800
    virtual ~GrantRandomCivicBoostsOnNewEra();
    // XP2 declaration 0x24ed9c0
    GrantRandomCivicBoostsOnNewEra();
private:
    int m_Amount;  // 0x8
    bool m_ApplyImmediately;  // 0xc
};

} // namespace xp2::GameEffects::Effects
