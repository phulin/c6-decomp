#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

namespace GameCore::Pathfinder {

struct PackedCoord {
    unsigned short m_data;
    PackedCoord();
    // XP2 declaration 0x2a52b30
    PackedCoord(unsigned int x, unsigned int y);
    // XP2 declaration 0x2a52ee0
    unsigned int GetX();
    // XP2 declaration 0x2a52ef0
    unsigned int GetY();
    // XP2 declaration 0x2a525a0
    GameCore::PlotCoord GetCoord();
};

} // namespace GameCore::Pathfinder
