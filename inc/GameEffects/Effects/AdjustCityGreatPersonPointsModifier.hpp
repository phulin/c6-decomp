#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityGreatPersonPointsModifier final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x23a2e30
    static const char * GetTypeName();
    // XP2 declaration 0x23a2e40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a2e50
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23a2ed0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23a2ef0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
