#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/PlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotTerrainTypeMatches : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238ffc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435570
    virtual ~PlotTerrainTypeMatches();
    // XP2 declaration 0x254c600
    PlotTerrainTypeMatches();
private:
    GameCore::TerrainTypes m_eTerrainType;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
