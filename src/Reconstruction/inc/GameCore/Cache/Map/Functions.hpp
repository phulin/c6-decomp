#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Map {

// XP2 declaration 0x278b120
int CoordRange(int iCoord, int iRange, bool bWrap);
// XP2 declaration 0x27c3b10
GameCore::Cache::Map::Instance & EditInstance();
// XP2 declaration 0x278a4a0
GameCore::PlotCoord GetAdjacentPlotCoord(const GameCore::PlotCoord & kCoord, GameCore::DirectionTypes eDirection, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x27c3b00
const GameCore::Cache::Map::Instance & GetInstance();

} // namespace GameCore::Cache::Map

namespace GameCore::Cache::Map {
inline int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (bWrap) {
        if (iCoord < 0) return iRange + iCoord % iRange;
        if (iCoord >= iRange) return iCoord % iRange;
    }
    return iCoord;
}
}
