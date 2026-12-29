#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::Map::Region {
inline bool Chokepoint::Contains(const GameCore::PlotCoord & test) const {
    for (const GameCore::PlotCoord & it : m_chokepoints) {
        if (it == test) return true;
    }
    return false;
}
}
namespace GameCore::Map::Region {
inline void Chokepoint::Reset() { Uninitialize(); }
}
namespace GameCore::Map {
inline GameCore::IDType Region::Chokepoint::GetID() const {
    return m_id;
}
}
namespace GameCore::Map {
inline uint Region::Chokepoint::NumRegions() const {
    return m_joinedAreas.size();
}
}
namespace GameCore::Map::Region {
inline GameCore::IDType Chokepoint::GetFront() const {
    return m_joinedAreas[0];
}
}
namespace GameCore::Map::Region {
inline GameCore::IDType Chokepoint::GetBack() const {
    return m_joinedAreas[1];
}
}
