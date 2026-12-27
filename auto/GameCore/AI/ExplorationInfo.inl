#pragma once
#include "GameCore/AI/ExplorationInfo.hpp"
namespace GameCore::AI {
inline ExplorationInfo::ExplorationInfo(uint cells) {
    NumCells = cells;
    CellsRevealed = 0;
    CellsVisible = 0;
}
}
