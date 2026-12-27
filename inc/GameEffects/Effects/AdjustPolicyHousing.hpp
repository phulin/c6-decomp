#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustPolicyHousing final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2353400
    static const char * GetTypeName();
    // XP2 declaration 0x2353410
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2353420
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23534a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23534c0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
