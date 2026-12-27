#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit::Movement {

struct PlotEntryWithTurns {
    int plotIndex;
    int turns;
    PlotEntryWithTurns();
    // XP2 declaration 0x2807bb0
    PlotEntryWithTurns(int iPlot, int iTurns);
};

} // namespace GameCore::Unit::Movement
