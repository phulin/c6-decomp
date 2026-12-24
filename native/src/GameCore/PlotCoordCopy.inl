#pragma once

#include "GameCore/PlotCoord.hpp"
#include "GameCore/TPlotCoord2.inl"

namespace GameCore {

// Linux XP2 RVA 0x1fe4d10
inline PlotCoord::PlotCoord(const PlotCoord& rhs) : TPlotCoord2(rhs.x, rhs.y) {}

} // namespace GameCore
