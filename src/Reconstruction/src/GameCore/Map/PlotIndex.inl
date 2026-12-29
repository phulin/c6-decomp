#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include <algorithm>
#include <cstdlib>

namespace GameCore::Map {

// Linux XP2 RVA 0x20a8e50
inline int IInstance::GetPlotIndex(const GameCore::PlotCoord & kCoord) const {
    const int row = kCoord.y;
    const int index = row * GetGridWidth();
    return index + kCoord.x;
}

// Linux XP2 RVA 0x2143600
inline int IInstance::GetPlotIndexFromDelta(GameCore::PlotCoord kLoc, int iDX, int iDY) const {
    const int hx = Hexspace::PlotXToX(kLoc.x, kLoc.y) + iDX;
    const int y = kLoc.y + iDY;
    const int x = Hexspace::XToPlotX(hx, y);
    return IsPlot(x, y) ? GetPlotIndex(x, y) : -1;
}

// Linux XP2 RVA 0x2143560
inline int IInstance::GetPlotIndexFromDeltaWithRangeCheck(GameCore::PlotCoord kLoc, int iDX, int iDY, int iRange) const {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int distance = (iDX ^ iDY) >= 0 ? dx + dy : std::max(dx, dy);
    if (distance > iRange) return -1;
    return GetPlotIndexFromDelta(kLoc, iDX, iDY);
}

} // namespace GameCore::Map
