#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d071d0
inline const GameCore::PlotCoord & Chokepoint::GetStart() const {
    return m_endPoints[0];
}

// Linux XP2 RVA 0x2d071e0
inline const GameCore::PlotCoord & Chokepoint::GetEnd() const {
    return m_endPoints[1];
}

} // namespace GameCore::Map::Region
