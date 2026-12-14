#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class NaturalWonderRelic : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x236fca0
    static const char * GetTypeName();
    // XP2 declaration 0x236fcb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434b60
    virtual ~NaturalWonderRelic();
    // XP2 declaration 0x24f5110
    NaturalWonderRelic();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
