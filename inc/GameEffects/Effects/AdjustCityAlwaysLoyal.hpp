#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityAlwaysLoyal final : public GameEffects::Effects::CityEffect {
    bool b_AlwaysLoyal;
public:
    // XP2 declaration 0x23a28e0
    static const char * GetTypeName();
    // XP2 declaration 0x23a28f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a2900
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a2960
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a2980
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
