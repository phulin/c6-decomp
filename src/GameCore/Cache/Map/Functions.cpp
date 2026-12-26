#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"

namespace GameCore::Cache::Map {

// Linux XP2 RVA 0x278b120
int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (bWrap) {
        if (iCoord < 0) return iRange + iCoord % iRange;
        if (iCoord >= iRange) return iCoord % iRange;
    }
    return iCoord;
}

// Linux XP2 RVA 0x27c3b10
GameCore::Cache::Map::Instance & EditInstance() { return GameCore::Cache::Context::EditMap(); }

} // namespace GameCore::Cache::Map
