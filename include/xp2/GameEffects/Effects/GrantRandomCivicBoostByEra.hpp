#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantRandomCivicBoostByEra : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236c920
    static const char * GetTypeName();
    // XP2 declaration 0x236c930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24347e0
    virtual ~GrantRandomCivicBoostByEra();
    // XP2 declaration 0x24ed460
    GrantRandomCivicBoostByEra();
private:
    GameCore::EraTypes m_StartEra;  // 0x8
    GameCore::EraTypes m_EndEra;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
