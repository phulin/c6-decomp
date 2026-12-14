#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::WorldBuilder::Rivers {

class RiverLocation {
public:
    // XP2 declaration 0x2d723c0
    RiverLocation(GameCore::WorldBuilder::Rivers::RiverID riverID);
    // XP2 declaration 0x2d72440
    RiverLocation(int iPlot, GameCore::DirectionTypes eEdge);
private:
    int m_iPlotID;  // 0x0
    GameCore::DirectionTypes m_eEdge;  // 0x4
};

} // namespace xp2::GameCore::WorldBuilder::Rivers
