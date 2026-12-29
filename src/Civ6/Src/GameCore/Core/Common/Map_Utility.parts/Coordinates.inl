#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include <cstdlib>

namespace GameCore::Map::Hexspace {

// Linux XP2 RVA 0x2004ef0
inline int Distance(int iDX, int iDY) {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int sum = dx + dy;
    const int maximum = dx < dy ? dy : dx;
    const bool oppositeSigns = (iDX ^ iDY) < 0;
    return oppositeSigns ? maximum : sum;
}

// Linux XP2 RVA 0x1fe6c30
inline int PlotXToX(int iX, int iY) {
    if (iY < 0) {
        return iX - (iY - 1) / 2;
    }
    return iX - (iY >> 1);
}

} // namespace GameCore::Map::Hexspace
