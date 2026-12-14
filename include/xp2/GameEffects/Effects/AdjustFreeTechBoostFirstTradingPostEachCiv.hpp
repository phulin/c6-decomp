#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustFreeTechBoostFirstTradingPostEachCiv : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x234c7d0
    static const char * GetTypeName();
    // XP2 declaration 0x234c7e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431d00
    virtual ~AdjustFreeTechBoostFirstTradingPostEachCiv();
    // XP2 declaration 0x248ba80
    AdjustFreeTechBoostFirstTradingPostEachCiv();
private:
    int m_Amount;  // 0x8
};

} // namespace xp2::GameEffects::Effects
