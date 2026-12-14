#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Region {

class ContinentMarking {
public:
    // XP2 declaration 0x2d08f50
    ContinentMarking();
    // XP2 declaration 0x2d08ff0
    ContinentMarking(GameCore::Map::Region::ContinentMarking &&);
private:
    GameCore::PlotCoord Centroid;  // 0x0
    int NumPlots;  // 0x8
    GameCore::ContinentTypes ContinentType;  // 0xc
};

} // namespace xp2::GameCore::Map::Region
