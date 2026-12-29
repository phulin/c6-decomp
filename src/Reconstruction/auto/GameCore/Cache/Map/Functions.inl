#pragma once
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
namespace GameCore::Cache::Map {
inline int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (bWrap) {
        if (iCoord < 0) return iRange + iCoord % iRange;
        if (iCoord >= iRange) return iCoord % iRange;
    }
    return iCoord;
}
}
