#pragma once

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

// Map_Utility.h:208, inlined in GetPlotCoord.
inline __attribute__((always_inline)) bool IsPlot(int x, int y, int width, int height) {
    return x >= 0 && x < width && y >= 0 && y < height;
}

// Map_Utility.h:226, inlined in both XP2 sight queries.
inline __attribute__((always_inline)) PlotCoord GetPlotCoord(
    int x, int y, int dx, int dy, int width, int height, bool wrapX, bool wrapY) {
    x = Hexspace::PlotXToX(x, y) + dx;
    y += dy;
    x = CoordRange(Hexspace::XToPlotX(x, y), width, wrapX);
    y = CoordRange(y, height, wrapY);
    return IsPlot(x, y, width, height) ? PlotCoord(x, y) : PlotCoord();
}

} // namespace GameCore::Map
