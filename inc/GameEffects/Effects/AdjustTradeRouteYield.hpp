#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustTradeRouteYield final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x2354a80
    static const char * GetTypeName();
    // XP2 declaration 0x2354a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2354aa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354b60
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2354bb0
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
