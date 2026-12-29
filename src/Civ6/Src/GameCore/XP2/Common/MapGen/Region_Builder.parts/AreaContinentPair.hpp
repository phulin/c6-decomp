#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::Region {

struct AreaContinentPair {
    GameCore::IDType iArea;
    GameCore::ContinentTypes eContinent;
    HEXVec_i hiCentroid;
    uint nPlots;
};

} // namespace GameCore::Map::Region
