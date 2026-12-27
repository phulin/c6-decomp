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

class AdjustTradeRouteYieldForDomestic final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::FixedPoint m_Amount;
    bool m_Intercontinental;
public:
    // XP2 declaration 0x2354c00
    static const char * GetTypeName();
    // XP2 declaration 0x2354c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2354c20
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354d10
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2354d60
    virtual bool Remove(GameEffects::PlayerReference object);
};

} // namespace GameEffects::Effects
