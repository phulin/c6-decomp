#pragma once

#include "GameCore/PlotCoord.hpp"
#include "GameCore/TPlotCoord2.inl"

namespace GameCore {

// Linux XP2 RVA 0x2d084f0
inline PlotCoord::PlotCoord(const FGXInt2& i2) : TPlotCoord2(i2.i, i2.j) {}

// Linux XP2 RVA 0x1fe2340
inline bool PlotCoord::IsValid() const {
    return x > INVALID_COORD && y > INVALID_COORD;
}

} // namespace GameCore
