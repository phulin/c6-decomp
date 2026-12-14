#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustImprovementValidTerrain : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d1bd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d1be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437b20
    virtual ~AdjustImprovementValidTerrain();
    // XP2 declaration 0x25f7930
    AdjustImprovementValidTerrain();
private:
    GameCore::TerrainTypes m_TerrainType;  // 0x8
    GameCore::ImprovementTypes m_ImprovementType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
