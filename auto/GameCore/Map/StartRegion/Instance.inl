#pragma once
#include "GameCore/Map/StartRegion/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/StartRegion/Instance.inl"
inline void GameCore::Map::StartRegion::Instance::SetUsed(bool bNewValue) {
    this->m_bUsed = bNewValue;
}
inline void GameCore::Map::StartRegion::Instance::SetChoppedNorthEdge(bool bNewValue) {
    this->m_bChoppedNorth = bNewValue;
}
inline void GameCore::Map::StartRegion::Instance::SetChoppedSouthEdge(bool bNewValue) {
    this->m_bChoppedSouth = bNewValue;
}
inline void GameCore::Map::StartRegion::Instance::SetChoppedEastEdge(bool bNewValue) {
    this->m_bChoppedEast = bNewValue;
}
inline void GameCore::Map::StartRegion::Instance::SetChoppedWestEdge(bool bNewValue) {
    this->m_bChoppedWest = bNewValue;
}
namespace GameCore::Map {
inline int StartRegion::Instance::GetLandmassID() const {
    return m_iLandmassID;
}
}
namespace GameCore::Map {
inline int StartRegion::Instance::GetNumDivisions() const {
    return m_iNumDivisions;
}
}
namespace GameCore::Map {
inline void StartRegion::Instance::ChangeNumDivisions(int iDelta) {
    m_iNumDivisions += iDelta;
}
}
inline void GameCore::Map::StartRegion::Instance::SetFertility(unsigned int uiFertility) {
    this->m_uiFertility = uiFertility;
}
namespace GameCore::Map {
inline GameCore::ContinentTypes StartRegion::Instance::GetContinentType() const {
    return m_eContinentType;
}
}
namespace GameCore::Map::StartRegion {
inline void Instance::Initialize(int iID, bool bWater) {
    m_iID = iID;
    m_iLandmassID = iID;
    m_iNumPlots = 0;
    m_eContinentType = static_cast<ContinentTypes>(-1);
    m_uiFertility = m_iNumDivisions = 0;
    m_bUsed = m_bChoppedNorth = m_bChoppedSouth = m_bChoppedEast = m_bChoppedWest = false;
}
}
namespace GameCore::Map::StartRegion {
inline Instance::~Instance() = default;
}
