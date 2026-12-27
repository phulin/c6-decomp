#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::AI {

struct ExplorationInfo {
    uint NumCells;
    uint CellsRevealed;
    uint CellsVisible;
    // XP2 declaration 0x21ac7e0
    ExplorationInfo(uint cells = 0);
};

} // namespace GameCore::AI
