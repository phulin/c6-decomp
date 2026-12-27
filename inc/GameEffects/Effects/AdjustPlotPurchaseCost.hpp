#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustPlotPurchaseCost final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2352df0
    static const char * GetTypeName();
    // XP2 declaration 0x2352e00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352e10
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2352e90
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2352eb0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
