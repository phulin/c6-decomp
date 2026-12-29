#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x27993b0
inline bool IInstance::IsPlot(const GameCore::PlotCoord & kLocation) const {
    return kLocation.x >= 0 && kLocation.x < GetGridWidth() && kLocation.y >= 0 && kLocation.y < GetGridHeight();
}

} // namespace GameCore::Map
