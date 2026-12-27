#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustTerrainYieldFromAdjacentImprovements final : public GameEffects::Effects::CityEffect {
    GameCore::TerrainTypes m_Terrain;
    GameCore::ImprovementTypes m_Improvement;
    GameCore::YieldTypes m_Yield;
    int m_Amount;
public:
    // XP2 declaration 0x23d6e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d6e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d6e30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6f60
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23d6f80
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
