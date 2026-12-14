#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

class ExplorationInfo {
public:
    // XP2 declaration 0x21ac7e0
    ExplorationInfo(unsigned int cells);
private:
    unsigned int NumCells;  // 0x0
    unsigned int CellsRevealed;  // 0x4
    unsigned int CellsVisible;  // 0x8
};

} // namespace xp2::GameCore::AI
