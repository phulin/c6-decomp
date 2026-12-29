#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Hexspace {

// Linux XP2 RVA 0x2cfc410
inline int XToPlotX(const PlotCoord& kCoord) {
    if (kCoord.y < 0) {
        return kCoord.x + (kCoord.y - 1) / 2;
    }
    return kCoord.x + (kCoord.y >> 1);
}

// Linux XP2 RVA 0x1fe6c70
inline int XToPlotX(int iHexspaceX, int iHexspaceY) {
    if (iHexspaceY < 0) {
        return iHexspaceX + (iHexspaceY - 1) / 2;
    }
    return iHexspaceX + (iHexspaceY >> 1);
}

} // namespace GameCore::Map::Hexspace
