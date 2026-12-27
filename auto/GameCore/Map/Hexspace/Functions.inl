#pragma once
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
namespace GameCore::Map::Hexspace {
inline int PlotXToX(const PlotCoord& kCoord) {
    if (kCoord.y < 0) {
        return kCoord.x - (kCoord.y - 1) / 2;
    }
    return kCoord.x - (kCoord.y >> 1);
}
}
