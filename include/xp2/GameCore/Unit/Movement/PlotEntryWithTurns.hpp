#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Movement {

class PlotEntryWithTurns {
public:
    // XP2 declaration 0x2807bb0
    PlotEntryWithTurns(int iPlot, int iTurns);
private:
    int plotIndex;  // 0x0
    int turns;  // 0x4
};

} // namespace xp2::GameCore::Unit::Movement
