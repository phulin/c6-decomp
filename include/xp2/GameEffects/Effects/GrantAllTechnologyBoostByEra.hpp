#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantAllTechnologyBoostByEra : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2369ac0
    static const char * GetTypeName();
    // XP2 declaration 0x2369ad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434370
    virtual ~GrantAllTechnologyBoostByEra();
    // XP2 declaration 0x24e2460
    GrantAllTechnologyBoostByEra();
private:
    GameCore::EraTypes m_StartEra;  // 0x8
    GameCore::EraTypes m_EndEra;  // 0xc
};

} // namespace xp2::GameEffects::Effects
