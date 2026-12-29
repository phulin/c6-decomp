#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x21a3ee0
inline GameCore::PlotCoord IInstance::GetPlotXY(int iIndex) const {
    const int x = iIndex % GetGridWidth();
    const int width = GetGridWidth();
    const int y = iIndex / width;
    return PlotCoord(x, y);
}

} // namespace GameCore::Map
