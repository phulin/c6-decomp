#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRandomEventModifiedDamageOpposingPlayer : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d62b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d62c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438200
    virtual ~AdjustRandomEventModifiedDamageOpposingPlayer();
    // XP2 declaration 0x2609cc0
    AdjustRandomEventModifiedDamageOpposingPlayer();
private:
    GameCore::RandomEventTypes m_Event;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
