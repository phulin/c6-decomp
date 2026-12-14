#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYieldForDomestic : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2354c00
    static const char * GetTypeName();
    // XP2 declaration 0x2354c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432af0
    virtual ~AdjustTradeRouteYieldForDomestic();
    // XP2 declaration 0x24aeac0
    AdjustTradeRouteYieldForDomestic();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
    bool m_Intercontinental;  // 0x10
};

} // namespace xp2::GameEffects::Effects
