#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Region {

struct ContinentMarking {
    GameCore::PlotCoord Centroid;
    int NumPlots;
    GameCore::ContinentTypes ContinentType;
    // XP2 declaration 0x2d08f50
    ContinentMarking();
};

} // namespace GameCore::Map::Region
