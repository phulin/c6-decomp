#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCitySettlerConsumePop final : public GameEffects::Effects::CityEffect {
    bool b_Consume;
public:
    // XP2 declaration 0x23a3a80
    static const char * GetTypeName();
    // XP2 declaration 0x23a3a90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a3aa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a3b00
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a3b20
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
