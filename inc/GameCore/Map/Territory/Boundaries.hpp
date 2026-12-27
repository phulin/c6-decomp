#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Territory {

struct Boundaries {
    int m_iNorthEdge;
    int m_iSouthEdge;
    int m_iEastEdge;
    int m_iWestEdge;
    // XP2 declaration 0x2d04540
    Boundaries();
};

} // namespace GameCore::Map::Territory
