#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityTradeRouteYieldForInternational final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x23481b0
    static const char * GetTypeName();
    // XP2 declaration 0x23481c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23481d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2348290
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23482e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
