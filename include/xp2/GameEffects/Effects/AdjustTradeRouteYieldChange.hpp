#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/TradeRouteEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTradeRouteYieldChange : public GameEffects::Effects::TradeRouteEffect {
public:
    // XP2 declaration 0x23a88e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a88f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436430
    virtual ~AdjustTradeRouteYieldChange();
    // XP2 declaration 0x2592770
    AdjustTradeRouteYieldChange();
private:
    bool m_AffectOrigin;  // 0x8
    bool m_AffectDestination;  // 0x9
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
