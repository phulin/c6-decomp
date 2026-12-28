#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/StartRegion/Instance.inl"
#include "au/GameCore/Map/StartRegion/Instance.cpp.h"

// Linux XP2 RVA 0x2d03e40
unsigned int GameCore::Map::StartRegion::Instance::GetFertility() const {
    return m_uiFertility;
}

// Linux XP2 RVA 0x2d03e50
void GameCore::Map::StartRegion::Instance::SetFertility(unsigned int uiFertility) {
    this->m_uiFertility = uiFertility;
}











namespace GameCore::Map::StartRegion {


} // namespace GameCore::Map::StartRegion

namespace GameCore::Map {



// Linux XP2 RVA 0x2d03e10
void StartRegion::Instance::ChangePlotCount(int iChange) {
    if (iChange) m_iNumPlots += iChange;
}

// Linux XP2 RVA 0x2d03e20
GameCore::ContinentTypes StartRegion::Instance::GetContinentType() const {
    return m_eContinentType;
}

// Linux XP2 RVA 0x2d03e30
void StartRegion::Instance::SetContinentType(const GameCore::ContinentTypes eContinent) {
    m_eContinentType = eContinent;
}





// Linux XP2 RVA 0x2d03e60
void StartRegion::Instance::SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

} // namespace GameCore::Map

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2d03db0
Instance::Instance()
    : m_iID(-1), m_iLandmassID(-1), m_iNumPlots(0), m_eContinentType(static_cast<ContinentTypes>(-1)),
      m_uiFertility(0), m_iNumDivisions(0), m_bUsed(false), m_bChoppedNorth(false),
      m_bChoppedSouth(false), m_bChoppedEast(false), m_bChoppedWest(false) {}

// Linux XP2 RVA 0x2d03df0
void Instance::Initialize(int iID, bool bWater) {
    m_iID = iID;
    m_iLandmassID = iID;
    m_iNumPlots = 0;
    m_eContinentType = static_cast<ContinentTypes>(-1);
    m_uiFertility = m_iNumDivisions = 0;
    m_bUsed = m_bChoppedNorth = m_bChoppedSouth = m_bChoppedEast = m_bChoppedWest = false;
}

} // namespace GameCore::Map::StartRegion

namespace GameCore::Map::StartRegion {
Instance::~Instance() = default;
}
