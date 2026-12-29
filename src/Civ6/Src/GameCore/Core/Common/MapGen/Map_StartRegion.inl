#pragma once

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

namespace GameCore::Map::StartRegion {

// Linux XP2 RVA 0x2ccd6e0
inline const GameCore::Map::Area::Boundaries & Instance::GetBoundaries() const {
    return m_Boundaries;
}

// Linux XP2 RVA 0x2d13150
inline bool Instance::WasChoppedNorthEdge() const {
    return m_bChoppedNorth;
}

// Linux XP2 RVA 0x2d13160
inline bool Instance::WasChoppedSouthEdge() const {
    return m_bChoppedSouth;
}

// Linux XP2 RVA 0x2d13170
inline bool Instance::WasChoppedEastEdge() const {
    return m_bChoppedEast;
}

// Linux XP2 RVA 0x2d13180
inline bool Instance::WasChoppedWestEdge() const {
    return m_bChoppedWest;
}

// Linux XP2 RVA 0x2d12f00
inline void Instance::SetNumDivisions(int iNewValue) {
    m_iNumDivisions = iNewValue;
}

// Linux XP2 RVA 0x2d13020
inline void Instance::SetLandmassID(int iID) {
    m_iLandmassID = iID;
}

} // namespace GameCore::Map::StartRegion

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
