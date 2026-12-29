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

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
