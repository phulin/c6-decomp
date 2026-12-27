#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustUnitMaxLevel final : public GameEffects::Effects::CityEffect {
    int m_Amount;
public:
    // XP2 declaration 0x2359600
    static const char * GetTypeName();
    // XP2 declaration 0x2359610
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2359620
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23596a0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23596c0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
