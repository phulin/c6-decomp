#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustPolicyAmenity final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2353320
    static const char * GetTypeName();
    // XP2 declaration 0x2353330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2353340
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23533c0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23533e0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
