#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/StartPosInfo.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0e820
void StartPositioner::DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance & region, bool major) {
    SubdivideRegion(region, major);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0cf00
StartPositioner::~StartPositioner() = default;

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2ccd700
int StartPositioner::GetOceanStartTile(int iIndex) const {
    return m_aOceanStartTiles[iIndex];
}

// Linux XP2 RVA 0x2ccd690
GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMajorStartRegions() {
    return m_MajorStartRegions;
}

// Linux XP2 RVA 0x2ccd6c0
GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMinorStartRegions() {
    return m_MinorStartRegions;
}

// Linux XP2 RVA 0x29fb750
const GameCore::Map::StartPositioner::StartPosMap & StartPositioner::GetStartPositions() const {
    return m_StartPositions;
}

} // namespace GameCore::Map
