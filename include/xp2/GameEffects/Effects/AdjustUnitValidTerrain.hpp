#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/UnitEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitValidTerrain : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x23a9cd0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436660
    virtual ~AdjustUnitValidTerrain();
    // XP2 declaration 0x2596e50
    AdjustUnitValidTerrain();
private:
    GameCore::TerrainTypes m_Terrain;  // 0x8
    bool m_Valid;  // 0xc
};

} // namespace xp2::GameEffects::Effects
