#pragma once
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.parts/Instance.inl"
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
