#pragma once

#include "GameCore/Map/Region/Chokepoint.hpp"
#include "Types/Vector.inl"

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
