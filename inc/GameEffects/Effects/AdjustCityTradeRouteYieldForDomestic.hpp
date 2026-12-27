#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityTradeRouteYieldForDomestic final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_YieldType;
    int m_Amount;
public:
    // XP2 declaration 0x2348030
    static const char * GetTypeName();
    // XP2 declaration 0x2348040
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2348050
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2348110
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2348160
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
