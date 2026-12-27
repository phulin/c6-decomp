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

class AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_YieldType;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x2348330
    static const char * GetTypeName();
    // XP2 declaration 0x2348340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2348350
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2348410
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2348460
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
