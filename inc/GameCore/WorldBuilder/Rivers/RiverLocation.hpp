#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder::Rivers { class RiverID; }

#include "GameCore/DirectionTypes.hpp"

namespace GameCore::WorldBuilder::Rivers {

struct RiverLocation {
    int m_iPlotID;
    GameCore::DirectionTypes m_eEdge;
    RiverLocation();
    // XP2 declaration 0x2d723c0
    RiverLocation(GameCore::WorldBuilder::Rivers::RiverID riverID);
    // XP2 declaration 0x2d72440
    RiverLocation(int iPlot, GameCore::DirectionTypes eEdge);
};

} // namespace GameCore::WorldBuilder::Rivers
