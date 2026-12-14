#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotTerrainClassMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238fe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435550
    virtual ~PlotTerrainClassMatches();
    // XP2 declaration 0x254bdf0
    PlotTerrainClassMatches();
private:
    GameCore::TerrainClassTypes m_eTerrainClass;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
