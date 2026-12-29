#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"

namespace GameCore::Map::StartRegion {

class Instance {
protected:
    int m_iID;
    int m_iLandmassID;
    int m_iNumPlots;
    GameCore::ContinentTypes m_eContinentType;
    unsigned int m_uiFertility;
    int m_iNumDivisions;
    GameCore::Map::Area::Boundaries m_Boundaries;
    bool m_bUsed;
    bool m_bChoppedNorth;
    bool m_bChoppedSouth;
    bool m_bChoppedEast;
    bool m_bChoppedWest;
public:
    // XP2 declaration 0x2d03db0
    Instance();
    // XP2 declaration 0x2d03de0
    ~Instance();
    // XP2 declaration 0x2d03df0
    void Initialize(int iID, bool bWater);
    int GetID() const;
    void SetID(int);
    // XP2 declaration 0x2ccd6f0
    int GetLandmassID() const;
    // XP2 declaration 0x2d13020
    void SetLandmassID(int iID);
    int GetPlotCount() const;
    // XP2 declaration 0x2d03e10
    void ChangePlotCount(int iChange);
    // XP2 declaration 0x2d03e20
    GameCore::ContinentTypes GetContinentType() const;
    // XP2 declaration 0x2d03e30
    void SetContinentType(const GameCore::ContinentTypes eContinent);
    // XP2 declaration 0x2d03e40
    unsigned int GetFertility() const;
    // XP2 declaration 0x2d03e50
    void SetFertility(unsigned int uiFertility);
    // XP2 declaration 0x2d12f90
    int GetNumDivisions() const;
    // XP2 declaration 0x2d13040
    void ChangeNumDivisions(int iDelta);
    // XP2 declaration 0x2d12f00
    void SetNumDivisions(int iNewValue);
    // XP2 declaration 0x2ccd6e0
    const GameCore::Map::Area::Boundaries & GetBoundaries() const;
    // XP2 declaration 0x2d03e60
    void SetBoundaries(const GameCore::Map::Area::Boundaries & newBoundaries);
    bool HasBeenUsed() const;
    // XP2 declaration 0x2d12ef0
    void SetUsed(bool bNewValue);
    // XP2 declaration 0x2d13150
    bool WasChoppedNorthEdge() const;
    // XP2 declaration 0x2d13160
    bool WasChoppedSouthEdge() const;
    // XP2 declaration 0x2d13170
    bool WasChoppedEastEdge() const;
    // XP2 declaration 0x2d13180
    bool WasChoppedWestEdge() const;
    // XP2 declaration 0x2d130a0
    void SetChoppedNorthEdge(bool bNewValue);
    // XP2 declaration 0x2d130b0
    void SetChoppedSouthEdge(bool bNewValue);
    // XP2 declaration 0x2d130c0
    void SetChoppedEastEdge(bool bNewValue);
    // XP2 declaration 0x2d130d0
    void SetChoppedWestEdge(bool bNewValue);
    int GetTimesChopped() const;
};

} // namespace GameCore::Map::StartRegion

namespace GameCore::Map::StartRegion { class Instance; }

namespace GameCore::Map::StartRegion {

using StartRegionVector = eastl::vector<GameCore::Map::StartRegion::Instance, eastl::allocator>;

} // namespace GameCore::Map::StartRegion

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
