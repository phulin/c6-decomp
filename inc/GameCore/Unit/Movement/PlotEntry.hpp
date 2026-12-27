#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit::Movement {

struct PlotEntry {
    int plotIndex;
    PlotEntry();
    // XP2 declaration 0x26b1000
    PlotEntry(int iPlot);
};

} // namespace GameCore::Unit::Movement
