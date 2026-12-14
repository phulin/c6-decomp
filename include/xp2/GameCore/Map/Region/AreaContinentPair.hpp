#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Region {

class AreaContinentPair {
public:
    // XP2 declaration 0x2d09710
    AreaContinentPair();
    // XP2 declaration 0x2d097a0
    AreaContinentPair(GameCore::Map::Region::AreaContinentPair &&);
private:
    GameCore::IDType iArea;  // 0x0
    GameCore::ContinentTypes eContinent;  // 0x4
    xp2::Type<"HEXVec_i"> hiCentroid;  // 0x8
    unsigned int nPlots;  // 0x14
};

} // namespace xp2::GameCore::Map::Region
