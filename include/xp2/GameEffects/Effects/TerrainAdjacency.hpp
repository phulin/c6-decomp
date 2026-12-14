#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class TerrainAdjacency : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23af240
    static const char * GetTypeName();
    // XP2 declaration 0x23af250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436ea0
    // XP2 declaration 0x2436ed0
    virtual ~TerrainAdjacency();
    // XP2 declaration 0x25a35a0
    TerrainAdjacency();
private:
    GameCore::DistrictTypes m_District;  // 0x8
    GameCore::TerrainTypes m_Terrain;  // 0xc
    GameCore::YieldTypes m_Yield;  // 0x10
    int m_TilesRequired;  // 0x14
    int m_Amount;  // 0x18
    GameCore::LocalizationString m_Description;  // 0x20
};

} // namespace xp2::GameEffects::Effects
