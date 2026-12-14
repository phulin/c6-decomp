#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantCombatAdjacency : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236a090
    static const char * GetTypeName();
    // XP2 declaration 0x236a0a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434430
    virtual ~GrantCombatAdjacency();
    // XP2 declaration 0x24e4460
    GrantCombatAdjacency();
private:
    bool m_Enable;  // 0x8
};

} // namespace xp2::GameEffects::Effects
