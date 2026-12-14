#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class MapAnalysis {
public:
    class ChokePointChain;
    class ChokePointLine;
    // XP2 declaration 0x2cf5560
    ~MapAnalysis();
private:
    // XP2 declaration 0x2cf7a30
    void LogRegions();
    xp2::Type<"const int"> AI_MAP_ANALYSIS;
    bool m_isInitialized;  // 0x0
    GameCore::Map::PlotList m_verts;  // 0x8
    xp2::Type<"eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>"> m_regions;  // 0x28
    xp2::Type<"eastl::vector<GameCore::PlotCoord, eastl::allocator>"> m_chokePoints;  // 0x48
    xp2::Type<"eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator>"> m_storedChokePoints;  // 0x68
    xp2::Type<"eastl::vector<GameCore::Map::MapAnalysis::ChokePointChain, eastl::allocator>"> m_chokePointChains;  // 0x88
    GameCore::Map::RegionGraph m_graph;  // 0xa8
};

class MapAnalysis::ChokePointChain {
public:
    // XP2 declaration 0x2cfebe0
    ~ChokePointChain();
private:
    GameCore::IDType AreaDivided;  // 0x0
    int Score;  // 0x4
    xp2::Type<"eastl::vector<eastl::vector<const GameCore::Map::MapAnalysis::ChokePointLine *, eastl::allocator>, eastl::allocator>"> ChokePointChains;  // 0x8
};

class MapAnalysis::ChokePointLine {
public:
    // XP2 declaration 0x2d006d0
    ChokePointLine(const MapAnalysis::ChokePointLine &);
    // XP2 declaration 0x2d00840
    ChokePointLine(MapAnalysis::ChokePointLine &&);
private:
    GameCore::PlotCoord EndPointA;  // 0x0
    GameCore::PlotCoord EndPointB;  // 0x8
    GameCore::IDType AreaId;  // 0x10
    GameCore::IDType LandmassId;  // 0x14
    GameCore::IDType EndPointA_AreaId;  // 0x18
    GameCore::IDType EndPointB_AreaId;  // 0x1c
    GameCore::IDType ChokepointID;  // 0x20
    bool IsInChain;  // 0x24
};

} // namespace xp2::GameCore::Map
