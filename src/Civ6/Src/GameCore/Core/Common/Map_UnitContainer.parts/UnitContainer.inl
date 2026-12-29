#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x213d060
inline const ComponentIDFixedVector& UnitContainer::GetUnits(const PlotCoord& p, uint layer) const {
    return GetUnits(p.x, p.y, layer);
}

// Linux XP2 RVA 0x2424230
inline const ComponentIDFixedVector& UnitContainer::GetUnitsByIndex(const PlotCoord& p, int index) const {
    return GetUnitsByIndex(p.x, p.y, index);
}

// Linux XP2 RVA 0x21a3c30
inline const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::LayeredPlotCoord & kLayeredLocation) const {
    return GetUnits(kLayeredLocation.x, kLayeredLocation.y, kLayeredLocation.hLayerID);
}

// Linux XP2 RVA 0x21ac9c0
inline const GameCore::Map::ComponentIDFixedVector & UnitContainer::GetUnits(const GameCore::PlotCoord & p, const GameCore::Map::SparseComponentIDGrid * layer) const {
    return GetUnits(p.x, p.y, layer);
}

} // namespace GameCore::Map
