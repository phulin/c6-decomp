#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityYieldPerFlood final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x23cf6f0
    static const char * GetTypeName();
    // XP2 declaration 0x23cf700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf710
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cf7d0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cf7f0
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
