#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class StartPositioner {
public:
    // XP2 declaration 0x2d0cf00
    ~StartPositioner();
    // XP2 declaration 0x2d0f550
    GameCore::Map::StartPosInfo GetStartPosInfo(int iPlot) const;
    // XP2 declaration 0x2d0f5b0
    GameCore::Map::StartPosType GetStartPosType(int iPlot) const;
    // XP2 declaration 0x2d0f750
    bool RestoreVisualState();
private:
    GameCore::Map::Instance * m_map;  // 0x0
    GameCore::ContinentStartInfoList m_ContinentInfo;  // 0x8
    GameCore::Map::StartRegion::StartRegionVector m_MajorStartRegions;  // 0x28
    GameCore::Map::StartRegion::StartRegionVector m_MinorStartRegions;  // 0x48
    int m_iNumMajorCivs;  // 0x68
    int m_iNumMinorCivs;  // 0x6c
    xp2::Type<"GameCore::Map::StartPositioner::StartPosMap"> m_StartPositions;  // 0x70
    xp2::Type<"eastl::vector<int, eastl::allocator>"> m_aOceanStartTiles;  // 0xa0
};

} // namespace xp2::GameCore::Map
