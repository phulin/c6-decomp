#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantCityYieldUnitCreated final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    int m_UnitProductionPercent;
public:
    // XP2 declaration 0x2369f70
    static const char * GetTypeName();
    // XP2 declaration 0x2369f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369f90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236a050
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236a070
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
