#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFreeCivicBoostFirstTradingPostEachCiv : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c5f0
    static const char * GetTypeName();
    // XP2 declaration 0x234c600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431cc0
    virtual ~AdjustFreeCivicBoostFirstTradingPostEachCiv();
    // XP2 declaration 0x248afc0
    AdjustFreeCivicBoostFirstTradingPostEachCiv();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
