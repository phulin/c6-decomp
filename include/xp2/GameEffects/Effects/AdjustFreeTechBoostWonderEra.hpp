#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFreeTechBoostWonderEra : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c8c0
    static const char * GetTypeName();
    // XP2 declaration 0x234c8d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d20
    virtual ~AdjustFreeTechBoostWonderEra();
    // XP2 declaration 0x248bfe0
    AdjustFreeTechBoostWonderEra();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
