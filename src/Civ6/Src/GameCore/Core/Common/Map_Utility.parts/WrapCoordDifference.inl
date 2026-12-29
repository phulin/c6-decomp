#pragma once

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2167b50
inline int WrapCoordDifference(int iDiff, uint uiRange, bool bWrap) {
    if (!bWrap) return iDiff;
    const int half = uiRange / 2;
    if (iDiff > half) return iDiff - uiRange;
    if (iDiff < -half) return iDiff + uiRange;
    return iDiff;
}

} // namespace GameCore::Map
