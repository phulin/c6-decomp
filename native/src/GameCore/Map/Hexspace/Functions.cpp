#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/PlotCoord.hpp"

#include <algorithm>
#include <cstdlib>

namespace GameCore::Map::Hexspace {

// Linux XP2 RVA 0x2004ef0
int Distance(int iDX, int iDY) {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int sum = dx + dy;
    const int maximum = std::max(dx, dy);
    const bool oppositeSigns = (iDX ^ iDY) < 0;
    return oppositeSigns ? maximum : sum;
}

// Linux XP2 RVA 0x2166b00
int PlotXToX(const PlotCoord& kCoord) {
    if (kCoord.y < 0) {
        return kCoord.x - (kCoord.y - 1) / 2;
    }
    return kCoord.x - (kCoord.y >> 1);
}

// Linux XP2 RVA 0x1fe6c30
int PlotXToX(int iX, int iY) {
    if (iY < 0) {
        return iX - (iY - 1) / 2;
    }
    return iX - (iY >> 1);
}

// Linux XP2 RVA 0x2cfc410
int XToPlotX(const PlotCoord& kCoord) {
    if (kCoord.y < 0) {
        return kCoord.x + (kCoord.y - 1) / 2;
    }
    return kCoord.x + (kCoord.y >> 1);
}

// Linux XP2 RVA 0x1fe6c70
int XToPlotX(int iHexspaceX, int iHexspaceY) {
    if (iHexspaceY < 0) {
        return iHexspaceX + (iHexspaceY - 1) / 2;
    }
    return iHexspaceX + (iHexspaceY >> 1);
}

} // namespace GameCore::Map::Hexspace
