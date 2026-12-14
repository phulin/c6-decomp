#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYieldForInternational : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2354db0
    static const char * GetTypeName();
    // XP2 declaration 0x2354dc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b10
    virtual ~AdjustTradeRouteYieldForInternational();
    // XP2 declaration 0x24af070
    AdjustTradeRouteYieldForInternational();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
    bool m_Intercontinental;  // 0x10
};

} // namespace xp2::GameEffects::Effects
