#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityYieldPerTerrainClassCitiesImprovement final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::ImprovementTypes m_Improvement;
    int m_Amount;
public:
    // XP2 declaration 0x23cf930
    static const char * GetTypeName();
    // XP2 declaration 0x23cf940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cf950
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cfa40
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23cfa60
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
