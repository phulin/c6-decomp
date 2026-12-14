#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Effects/CityEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlotPurchaseCostTerrain : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x23d5fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24381a0
    virtual ~AdjustPlotPurchaseCostTerrain();
    // XP2 declaration 0x2608ca0
    AdjustPlotPurchaseCostTerrain();
private:
    int m_Amount;  // 0x8
    GameCore::TerrainTypes m_TerrainType;  // 0xc
};

} // namespace xp2::GameEffects::Effects
