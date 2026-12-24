#pragma once

#include "GameCore/Unit/Movement/PlotEntry.hpp"

namespace GameCore::Unit::Movement {

// Linux XP2 RVA 0x26b1000
inline PlotEntry::PlotEntry(int iPlot) : plotIndex(iPlot) {}

} // namespace GameCore::Unit::Movement
