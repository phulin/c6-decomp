#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Area {

struct Boundaries {
    int m_iNorthEdge;
    int m_iSouthEdge;
    int m_iEastEdge;
    int m_iWestEdge;
    // XP2 declaration 0x2cec430
    Boundaries() noexcept;
};

} // namespace GameCore::Map::Area
