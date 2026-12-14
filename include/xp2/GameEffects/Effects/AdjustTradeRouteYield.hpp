#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/PlayerEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2354a80
    static const char * GetTypeName();
    // XP2 declaration 0x2354a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ad0
    virtual ~AdjustTradeRouteYield();
    // XP2 declaration 0x24ae510
    AdjustTradeRouteYield();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    GameCore::FixedPoint m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
