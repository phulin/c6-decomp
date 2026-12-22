#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/StartRegion/Instance.hpp"

// Linux XP2 RVA 0x2d03e40
unsigned int GameCore::Map::StartRegion::Instance::GetFertility() const {
    return m_uiFertility;
}

// Linux XP2 RVA 0x2d03e50
void GameCore::Map::StartRegion::Instance::SetFertility(unsigned int uiFertility) {
    this->m_uiFertility = uiFertility;
}

// Linux XP2 RVA 0x2d12ef0
void GameCore::Map::StartRegion::Instance::SetUsed(bool bNewValue) {
    this->m_bUsed = bNewValue;
}

// Linux XP2 RVA 0x2d130a0
void GameCore::Map::StartRegion::Instance::SetChoppedNorthEdge(bool bNewValue) {
    this->m_bChoppedNorth = bNewValue;
}

// Linux XP2 RVA 0x2d130b0
void GameCore::Map::StartRegion::Instance::SetChoppedSouthEdge(bool bNewValue) {
    this->m_bChoppedSouth = bNewValue;
}

// Linux XP2 RVA 0x2d130c0
void GameCore::Map::StartRegion::Instance::SetChoppedEastEdge(bool bNewValue) {
    this->m_bChoppedEast = bNewValue;
}

// Linux XP2 RVA 0x2d130d0
void GameCore::Map::StartRegion::Instance::SetChoppedWestEdge(bool bNewValue) {
    this->m_bChoppedWest = bNewValue;
}

// Linux XP2 RVA 0x2d13150
bool GameCore::Map::StartRegion::Instance::WasChoppedNorthEdge() const {
    return m_bChoppedNorth;
}

// Linux XP2 RVA 0x2d13160
bool GameCore::Map::StartRegion::Instance::WasChoppedSouthEdge() const {
    return m_bChoppedSouth;
}

// Linux XP2 RVA 0x2d13170
bool GameCore::Map::StartRegion::Instance::WasChoppedEastEdge() const {
    return m_bChoppedEast;
}

// Linux XP2 RVA 0x2d13180
bool GameCore::Map::StartRegion::Instance::WasChoppedWestEdge() const {
    return m_bChoppedWest;
}

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2d03de0
Instance::~Instance() = default;

} // namespace GameCore::Map::StartRegion

namespace GameCore::Map {

// Linux XP2 RVA 0x2ccd6f0
int StartRegion::Instance::GetLandmassID() const {
    return m_iLandmassID;
}

// Linux XP2 RVA 0x2d13020
void StartRegion::Instance::SetLandmassID(int iID) {
    m_iLandmassID = iID;
}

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

// Linux XP2 RVA 0x2d12f90
int StartRegion::Instance::GetNumDivisions() const {
    return m_iNumDivisions;
}

// Linux XP2 RVA 0x2d13040
void StartRegion::Instance::ChangeNumDivisions(int iDelta) {
    m_iNumDivisions += iDelta;
}

// Linux XP2 RVA 0x2d12f00
void StartRegion::Instance::SetNumDivisions(int iNewValue) {
    m_iNumDivisions = iNewValue;
}

// Linux XP2 RVA 0x2ccd6e0
const GameCore::Map::Area::Boundaries & StartRegion::Instance::GetBoundaries() const {
    return m_Boundaries;
}

// Linux XP2 RVA 0x2d03e60
void StartRegion::Instance::SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries) {
    m_Boundaries = newBoundaries;
}

} // namespace GameCore::Map

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2d03db0
Instance::Instance()
    : m_iID(-1), m_iLandmassID(-1), m_iNumPlots(0), m_eContinentType(ContinentTypes{-1}),
      m_uiFertility(0), m_iNumDivisions(0), m_bUsed(false), m_bChoppedNorth(false),
      m_bChoppedSouth(false), m_bChoppedEast(false), m_bChoppedWest(false) {}

// Linux XP2 RVA 0x2d03df0
void Instance::Initialize(int iID, bool bWater) {
    m_iID = iID;
    m_iLandmassID = iID;
    m_iNumPlots = 0;
    m_eContinentType = ContinentTypes{-1};
    m_uiFertility = m_iNumDivisions = 0;
    m_bUsed = m_bChoppedNorth = m_bChoppedSouth = m_bChoppedEast = m_bChoppedWest = false;
}

} // namespace GameCore::Map::StartRegion
