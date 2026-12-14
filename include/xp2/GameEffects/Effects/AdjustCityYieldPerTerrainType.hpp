#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustCityYieldPerTerrainType : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2349840
    static const char * GetTypeName();
    // XP2 declaration 0x2349850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431760
    virtual ~AdjustCityYieldPerTerrainType();
    // XP2 declaration 0x247f2d0
    AdjustCityYieldPerTerrainType();
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    GameCore::TerrainTypes m_Terrain;  // 0xc
    GameCore::FixedPoint m_Amount;  // 0x10
};

} // namespace xp2::GameEffects::Effects
