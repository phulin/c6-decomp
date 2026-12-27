#pragma once

#include "Libraries.hpp"

#include "GameCore/ContinentTypes.hpp"

namespace GameCore::Map::Terrain {

struct LandmassContinentPair {
    int m_iLandmassID;
    GameCore::ContinentTypes m_eContinentType;
};

} // namespace GameCore::Map::Terrain
