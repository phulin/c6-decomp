#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
namespace GameCore::AI {
inline ExplorationInfo::ExplorationInfo(uint cells) {
    NumCells = cells;
    CellsRevealed = 0;
    CellsVisible = 0;
}
}
