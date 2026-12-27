#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCitySiegeProtection final : public GameEffects::Effects::CityEffect {
    bool b_Protected;
public:
    // XP2 declaration 0x23a3b40
    static const char * GetTypeName();
    // XP2 declaration 0x23a3b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3b60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a3bc0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3be0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
