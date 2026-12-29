#pragma once

#include "Reconstruction/inc/GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x243bb00
inline int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (!bWrap) return iCoord;
    // XP2 adds the range even for a negative multiple with a zero remainder.
    if (iCoord < 0) return iCoord % iRange + iRange;
    return iCoord >= iRange ? iCoord % iRange : iCoord;
}

} // namespace GameCore::Map
