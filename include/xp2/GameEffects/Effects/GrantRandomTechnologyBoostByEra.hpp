#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantRandomTechnologyBoostByEra : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236cc20
    static const char * GetTypeName();
    // XP2 declaration 0x236cc30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434820
    virtual ~GrantRandomTechnologyBoostByEra();
    // XP2 declaration 0x24edf20
    GrantRandomTechnologyBoostByEra();
private:
    GameCore::EraTypes m_StartEra;  // 0x8
    GameCore::EraTypes m_EndEra;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
