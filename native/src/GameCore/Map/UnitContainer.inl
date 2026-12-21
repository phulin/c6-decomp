#pragma once

#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x213d060
inline const ComponentIDFixedVector& UnitContainer::GetUnits(const PlotCoord& p, uint layer) const {
    return GetUnits(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2424230
inline const ComponentIDFixedVector& UnitContainer::GetUnitsByIndex(const PlotCoord& p, int index) const {
    return GetUnitsByIndex(p.x, p.y, index);
}

} // namespace GameCore::Map
