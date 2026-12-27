#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityNationalParkTourism final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23cf000
    static const char * GetTypeName();
    // XP2 declaration 0x23cf010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf020
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cf0a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cf0c0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
