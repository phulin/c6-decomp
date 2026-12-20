#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/PlotCoord.hpp"

#include <algorithm>
#include <cstdlib>

namespace GameCore::Map::Hexspace {

// Linux XP2 RVA 0x2004ef0
int Distance(int iDX, int iDY) {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    return (iDX ^ iDY) < 0 ? std::max(dx, dy) : dx + dy;
}

// Linux XP2 RVA 0x2166b00
int PlotXToX(const PlotCoord& kCoord) {
    return kCoord.x - (kCoord.y < 0 ? (kCoord.y - 1) / 2 : kCoord.y / 2);
}

// Linux XP2 RVA 0x1fe6c30
int PlotXToX(int iX, int iY) {
    return iX - (iY < 0 ? (iY - 1) / 2 : iY / 2);
}

// Linux XP2 RVA 0x2cfc410
int XToPlotX(const PlotCoord& kCoord) {
    return kCoord.x + (kCoord.y < 0 ? (kCoord.y - 1) / 2 : kCoord.y / 2);
}

// Linux XP2 RVA 0x1fe6c70
int XToPlotX(int iHexspaceX, int iHexspaceY) {
    return iHexspaceX + (iHexspaceY < 0 ? (iHexspaceY - 1) / 2 : iHexspaceY / 2);
}

} // namespace GameCore::Map::Hexspace
