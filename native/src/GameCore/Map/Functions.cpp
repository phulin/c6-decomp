#include "GameCore/Map/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "HEXVec.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a474d0
const GameCore::Map::Instance & GetInstance() {
    const auto* map = Context::Globals::GetMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a474e0
const GameCore::Map::Instance & Get() {
    const auto* map = Context::Globals::GetMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a47570
GameCore::Map::Instance & EditInstance() {
    auto* map = Context::Globals::EditMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a47580
GameCore::Map::Instance & Edit() {
    auto* map = Context::Globals::EditMap();
    if (!map) throw std::logic_error("no current map");
    return *map;
}

// Linux XP2 RVA 0x2a4f700
void UninitializeUtilities() {}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x243bb00
int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (!bWrap) return iCoord;
    // XP2 adds the range even for a negative multiple with a zero remainder.
    if (iCoord < 0) return iCoord % iRange + iRange;
    return iCoord >= iRange ? iCoord % iRange : iCoord;
}

// Linux XP2 RVA 0x2167b50
int WrapCoordDifference(int iDiff, uint uiRange, bool bWrap) {
    if (!bWrap) return iDiff;
    const int half = uiRange / 2;
    if (iDiff > half) return iDiff - uiRange;
    if (iDiff < -half) return iDiff + uiRange;
    return iDiff;
}

} // namespace GameCore::Map
