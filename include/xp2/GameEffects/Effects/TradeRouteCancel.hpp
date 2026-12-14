#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/TradeRouteEffect.hpp"

namespace xp2::GameEffects::Effects {

class TradeRouteCancel : public GameEffects::Effects::TradeRouteEffect {
public:
    // XP2 declaration 0x23af610
    static const char * GetTypeName();
    // XP2 declaration 0x23af620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23af630
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23af640
    virtual bool Apply(GameCore::Trade::Route & route);
    // XP2 declaration 0x23af6a0
    virtual bool Remove(GameCore::Trade::Route & route);
    // XP2 declaration 0x2436ef0
    virtual ~TradeRouteCancel();
    // XP2 declaration 0x25a3b00
    TradeRouteCancel();
private:
    bool m_AffectOrigin;  // 0x8
    bool m_AffectDestination;  // 0x9
    GameCore::YieldTypes m_Yield;  // 0xc
    int m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
