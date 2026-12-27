#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/CityReference.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

class AdjustCityYieldPerTerrainType final : public GameEffects::Effects::CityEffect {
    GameCore::YieldTypes m_Yield;
    GameCore::TerrainTypes m_Terrain;
    GameCore::FixedPoint m_Amount;
public:
    // XP2 declaration 0x2349840
    static const char * GetTypeName();
    // XP2 declaration 0x2349850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2349860
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2349950
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2349990
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
