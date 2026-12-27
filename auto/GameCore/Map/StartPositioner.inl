#pragma once
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/StartRegion/Instance.inl"
#include "EASTL/sort.h"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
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
namespace GameCore::Map {
inline void StartPositioner::ComputeNumMajorDivisionsNeeded(int iMajorRegionsNeeded) {
    while (!m_MajorStartRegions.empty() && GetNumDivisionsPlanned(true) < iMajorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12040
        eastl::sort(m_MajorStartRegions.begin(), m_MajorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MajorStartRegions[0].ChangeNumDivisions(1);
    }
}
}
namespace GameCore::Map {
inline void StartPositioner::ComputeNumMinorDivisionsNeeded(int iMinorRegionsNeeded) {
    while (!m_MinorStartRegions.empty() && GetNumDivisionsPlanned(false) < iMinorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12940
        eastl::sort(m_MinorStartRegions.begin(), m_MinorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MinorStartRegions[0].ChangeNumDivisions(1);
    }
}
}
