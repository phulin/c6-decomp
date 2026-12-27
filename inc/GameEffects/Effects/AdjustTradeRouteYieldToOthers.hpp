#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustTradeRouteYieldToOthers final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
    bool m_bDomestic;
public:
    // XP2 declaration 0x23a8d40
    static const char * GetTypeName();
    // XP2 declaration 0x23a8d50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a8d60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a8e50
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a8ec0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
