#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlotAdjacentTerrainTypeMatches : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x23c4c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c4e90
    // XP2 declaration 0x23c4ef0
    virtual ~PlotAdjacentTerrainTypeMatches();
private:
    GameCore::TerrainTypes m_eTerrainType;  // 0xa4
    xp2::Type<"GameCore::Message::Handle"> m_PlotAnnexedHandle;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
