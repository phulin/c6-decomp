#pragma once

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x2c48240
inline int GetPlotDistance(const GameCore::PlotCoord& kSource, const GameCore::PlotCoord& kDest,
                           int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    return GetPlotDistance(kSource.x, kSource.y, kDest.x, kDest.y,
                           iMapWidth, iMapHeight, bWrapX, bWrapY);
}

// Linux XP2 RVA 0x2c48300
inline int GetPlotDistance(int iX1, int iY1, int iX2, int iY2,
                           int iMapWidth, int, bool bWrapX, bool) {
    const int iHexX1 = Hexspace::PlotXToX(iX1, iY1);
    const int iHexX2 = Hexspace::PlotXToX(iX2, iY2);
    const int iDX = iHexX2 - iHexX1;
    const int iDY = iY2 - iY1;
    int iDistance = Hexspace::Distance(iDX, iDY);
    if (bWrapX) {
        const int iWrappedDistanceL = Hexspace::Distance(iDX - iMapWidth, iDY);
        int iWrappedDistanceR = Hexspace::Distance(iDX + iMapWidth, iDY);
        if (iWrappedDistanceL < iWrappedDistanceR) iWrappedDistanceR = iWrappedDistanceL;
        if (iDistance > iWrappedDistanceR) iDistance = iWrappedDistanceR;
    }
    return iDistance;
}

} // namespace GameCore::Map
