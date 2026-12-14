#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFreeCivicBoostWonderEra : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c6e0
    static const char * GetTypeName();
    // XP2 declaration 0x234c6f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431ce0
    virtual ~AdjustFreeCivicBoostWonderEra();
    // XP2 declaration 0x248b520
    AdjustFreeCivicBoostWonderEra();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
