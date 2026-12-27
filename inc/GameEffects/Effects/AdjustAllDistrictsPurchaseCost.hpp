#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustAllDistrictsPurchaseCost final : public GameEffects::Effects::CityEffect {
    int m_iAmount;
public:
    // XP2 declaration 0x23cd130
    static const char * GetTypeName();
    // XP2 declaration 0x23cd140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cd150
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cd1d0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cd250
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
