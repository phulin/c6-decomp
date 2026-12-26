#pragma once

#include "GameCore/PlotCoord.hpp"
#include "GameCore/TPlotCoord2.inl"

namespace GameCore {

// Linux XP2 RVA 0x1fe6b30
inline PlotCoord::PlotCoord(int iX, int iY) : TPlotCoord2(iX, iY) {}

} // namespace GameCore
