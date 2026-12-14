#include "GameCore/AI/ExplorationInfo.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21ac7e0
ExplorationInfo::ExplorationInfo(unsigned int cells) {
    NumCells = cells;
    CellsRevealed = 0;
    CellsVisible = 0;
}

} // namespace GameCore::AI
