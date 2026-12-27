#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class GrantCityYieldBuildingCreated final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    int m_BuildingProductionPercent;
    bool m_bIncludeWonder;
public:
    // XP2 declaration 0x2369de0
    static const char * GetTypeName();
    // XP2 declaration 0x2369df0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369e00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2369ef0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2369f30
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
