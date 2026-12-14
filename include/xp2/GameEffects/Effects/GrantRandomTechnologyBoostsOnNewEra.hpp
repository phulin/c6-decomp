#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantRandomTechnologyBoostsOnNewEra : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236ce10
    static const char * GetTypeName();
    // XP2 declaration 0x236ce20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434840
    virtual ~GrantRandomTechnologyBoostsOnNewEra();
    // XP2 declaration 0x24ee480
    GrantRandomTechnologyBoostsOnNewEra();
private:
    int m_Amount;  // 0x8
    bool m_ApplyImmediately;  // 0xc
};

} // namespace xp2::GameEffects::Effects
