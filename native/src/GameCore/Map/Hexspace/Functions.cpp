#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Map::Hexspace {

// Linux XP2 RVA 0x2166b00
int PlotXToX(const PlotCoord& kCoord) {
    if (kCoord.y < 0) {
        return kCoord.x - (kCoord.y - 1) / 2;
    }
    return kCoord.x - (kCoord.y >> 1);
}

} // namespace GameCore::Map::Hexspace
