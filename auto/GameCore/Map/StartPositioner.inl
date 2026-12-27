#pragma once
#include "GameCore/Map/StartPositioner.hpp"
namespace GameCore::Map {
inline int StartPositioner::GetOceanStartTile(int iIndex) const {
    return m_aOceanStartTiles[iIndex];
}
}
namespace GameCore::Map {
inline GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMajorStartRegions() {
    return m_MajorStartRegions;
}
}
namespace GameCore::Map {
inline GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMinorStartRegions() {
    return m_MinorStartRegions;
}
}
namespace GameCore::Map {
inline const GameCore::Map::StartPositioner::StartPosMap & StartPositioner::GetStartPositions() const {
    return m_StartPositions;
}
}
