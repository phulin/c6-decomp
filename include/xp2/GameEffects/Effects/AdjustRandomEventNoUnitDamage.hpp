#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustRandomEventNoUnitDamage : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x23d63d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d63e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438220
    virtual ~AdjustRandomEventNoUnitDamage();
    // XP2 declaration 0x260a220
    AdjustRandomEventNoUnitDamage();
private:
    GameCore::RandomEventTypes m_Event;  // 0x8
    bool m_NoDamage;  // 0xc
};

} // namespace xp2::GameEffects::Effects
