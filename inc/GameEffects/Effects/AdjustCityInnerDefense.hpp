#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityInnerDefense final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2347170
    static const char * GetTypeName();
    // XP2 declaration 0x2347180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2347190
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2347210
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2347230
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
