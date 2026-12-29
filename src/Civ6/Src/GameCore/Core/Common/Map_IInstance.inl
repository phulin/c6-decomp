#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include <algorithm>

namespace GameCore::Map {

// Linux XP2 RVA 0x2004e60
inline int IInstance::GetPlotDistance(int iX1, int iY1, int iX2, int iY2) const {
    int dy = iY2;
    const int start = Hexspace::PlotXToX(iX1, iY1);
    const int dx = Hexspace::PlotXToX(iX2, iY2) - start;
    dy -= iY1;
    const int direct = Hexspace::Distance(dx, dy);
    if (!IsWrapX()) return direct;
    const int width = GetGridWidth();
    const int left = Hexspace::Distance(dx - width, dy);
    const int right = Hexspace::Distance(dx + width, dy);
    return std::min(std::min(right, left), direct);
}

// Linux XP2 RVA 0x2003680
inline int IInstance::GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest) const {
    return GetPlotDistance(kSource.x, kSource.y, kDest.x, kDest.y);
}

} // namespace GameCore::Map
