#pragma once

#include "GameCore/Map/Hexspace/Functions.inl"
#include "GameCore/Map/IInstance.hpp"
#include "HEXVec_i.hpp"

namespace GameCore::Map {

// XP2 inlines the hex overload at 0x2d1ac91 (lines 63–64).
inline __attribute__((always_inline)) const Plot::Instance* IInstance::GetPlot(const HEXVec_i& kLocation) const {
    const PlotCoord loc(Hexspace::XToPlotX(kLocation.i, kLocation.j), kLocation.j);
    return GetPlot(loc);
}

} // namespace GameCore::Map
