#pragma once

#include "Libraries.hpp"

#include "GameCore/ContinentTypes.hpp"
#include "GameCore/IDType.hpp"
#include "HEXVec_i.hpp"
#include "uint.hpp"

namespace GameCore::Map::Region {

struct AreaContinentPair {
    GameCore::IDType iArea;
    GameCore::ContinentTypes eContinent;
    HEXVec_i hiCentroid;
    uint nPlots;
};

} // namespace GameCore::Map::Region
