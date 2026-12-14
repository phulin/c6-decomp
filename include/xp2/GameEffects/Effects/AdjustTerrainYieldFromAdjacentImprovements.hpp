#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustTerrainYieldFromAdjacentImprovements : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d6e10
    static const char * GetTypeName();
    // XP2 declaration 0x23d6e20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438360
    virtual ~AdjustTerrainYieldFromAdjacentImprovements();
    // XP2 declaration 0x260d7e0
    AdjustTerrainYieldFromAdjacentImprovements();
private:
    GameCore::TerrainTypes m_Terrain;  // 0x8
    GameCore::ImprovementTypes m_Improvement;  // 0xc
    GameCore::YieldTypes m_Yield;  // 0x10
    int m_Amount;  // 0x14
};

} // namespace xp2::GameEffects::Effects
