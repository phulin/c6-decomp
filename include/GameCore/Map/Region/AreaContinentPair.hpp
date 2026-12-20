#pragma once

#include "Hex/GridPolicy_Base.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Map::Region {

class AreaContinentPair {
public:
    // XP2 declaration 0x2d09710
    AreaContinentPair();
    // XP2 declaration 0x2d097a0
    AreaContinentPair(GameCore::Map::Region::AreaContinentPair &&);
    AreaContinentPair(const AreaContinentPair&) = default;
    GameCore::IDType iArea;  // 0x0
    GameCore::ContinentTypes eContinent;  // 0x4
    HEXVec_i hiCentroid;  // 0x8
    unsigned int nPlots;  // 0x14
};

} // namespace GameCore::Map::Region
