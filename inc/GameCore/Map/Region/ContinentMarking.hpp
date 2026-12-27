#pragma once

#include "Libraries.hpp"

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Map::Region {

struct ContinentMarking {
    GameCore::PlotCoord Centroid;
    int NumPlots;
    GameCore::ContinentTypes ContinentType;
    // XP2 declaration 0x2d08f50
    ContinentMarking();
};

} // namespace GameCore::Map::Region
