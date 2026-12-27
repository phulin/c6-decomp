#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityPreventMeleeAttackOuterDefenses final : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23cf250
    static const char * GetTypeName();
    // XP2 declaration 0x23cf260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf270
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cf280
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cf290
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
