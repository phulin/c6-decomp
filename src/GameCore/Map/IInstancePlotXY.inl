#pragma once

#include "GameCore/Map/IInstance.inl"
#include "GameCore/PlotCoordXY.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x21a3ee0
inline GameCore::PlotCoord IInstance::GetPlotXY(int iIndex) const {
    const int x = iIndex % GetGridWidth();
    const int width = GetGridWidth();
    const int y = iIndex / width;
    return PlotCoord(x, y);
}

} // namespace GameCore::Map
