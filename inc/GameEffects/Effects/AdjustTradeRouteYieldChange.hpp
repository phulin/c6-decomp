#pragma once

#include "Libraries.hpp"

namespace GameCore::Trade { class Route; }
namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/TradeRouteEffect.hpp"

namespace GameEffects::Effects {

class AdjustTradeRouteYieldChange final : public GameEffects::Effects::TradeRouteEffect {
    bool m_AffectOrigin;
    bool m_AffectDestination;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x23a88e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a88f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a89b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a8ae0
    virtual bool Apply(GameCore::Trade::Route & route);
    // XP2 declaration 0x23a8b50
    virtual bool Remove(GameCore::Trade::Route & route);
};

} // namespace GameEffects::Effects
