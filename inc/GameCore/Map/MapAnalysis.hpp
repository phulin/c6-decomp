#pragma once

#include "Libraries.hpp"

namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/IDType.hpp"
#include "GameCore/Map/FloatCoord.hpp"
#include "GameCore/Map/MergeRegion.hpp"
#include "GameCore/Map/PlotList.hpp"
#include "GameCore/Map/RegionCell.hpp"
#include "GameCore/Map/RegionGraph.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

namespace GameCore::Map {

class MapAnalysis {
    struct ChokePointLine;
    struct ChokePointChain;
    struct ChokePointLine {
        GameCore::PlotCoord EndPointA;
        GameCore::PlotCoord EndPointB;
        GameCore::IDType AreaId;
        GameCore::IDType LandmassId;
        GameCore::IDType EndPointA_AreaId;
        GameCore::IDType EndPointB_AreaId;
        GameCore::IDType ChokepointID;
        bool IsInChain;
        // XP2 declaration 0x2d00690
        bool operator==(const GameCore::Map::MapAnalysis::ChokePointLine & rhs) const;
        // XP2 declaration 0x2cf53a0
        ChokePointLine(const GameCore::Map::Plot::Instance & endA, const GameCore::Map::Plot::Instance & endB, GameCore::IDType area, GameCore::IDType landmass);
    };
    struct ChokePointChain {
        GameCore::IDType AreaDivided;
        int Score;
        eastl::vector<eastl::vector<const GameCore::Map::MapAnalysis::ChokePointLine *, eastl::allocator>, eastl::allocator> ChokePointChains;
        // XP2 declaration 0x2cf5410
        bool InChain(const GameCore::Map::MapAnalysis::ChokePointLine * line) const;
    };
public:
    static const int AI_MAP_ANALYSIS = -1796322637;
private:
    bool m_isInitialized;
    GameCore::Map::PlotList m_verts;
    eastl::vector<GameCore::Map::MergeRegion, eastl::allocator> m_regions;
    eastl::vector<GameCore::PlotCoord, eastl::allocator> m_chokePoints;
    eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator> m_storedChokePoints;
    eastl::vector<GameCore::Map::MapAnalysis::ChokePointChain, eastl::allocator> m_chokePointChains;
    GameCore::Map::RegionGraph m_graph;
public:
    // XP2 declaration 0x2cf54a0
    MapAnalysis();
    // XP2 declaration 0x2cf5560
    ~MapAnalysis() = default;
    // XP2 declaration 0x2cf55b0
    void Initialize();
    // XP2 declaration 0x2cf55c0
    void Uninitialize();
    // XP2 declaration 0x2cf5610
    void AnalyzeWholeMap();
    // XP2 declaration 0x2d07170
    const eastl::vector<GameCore::PlotCoord, eastl::allocator> & GetChokePoints();
    // XP2 declaration 0x2d063a0
    const eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator> & GetChokePointLines();
    eastl::vector<GameCore::Map::MapAnalysis::ChokePointChain, eastl::allocator> & GetChokePointChains();
    // XP2 declaration 0x2cf0810
    static int orientation(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b, const GameCore::PlotCoord & c);
    // XP2 declaration 0x2cf1890
    static bool intersects(const GameCore::PlotCoord & p1, const GameCore::PlotCoord & p2, const GameCore::PlotCoord & q1, const GameCore::PlotCoord & q2);
    // XP2 declaration 0x2cf1230
    static bool onSegment(const GameCore::PlotCoord & a, const GameCore::PlotCoord & x, const GameCore::PlotCoord & y);
private:
    // XP2 declaration 0x2cf6d00
    void MakeAndSortVerts();
    // XP2 declaration 0x2cf6e50
    void MakeRegions();
    // XP2 declaration 0x2cf6f80
    void MergeRegions();
    // XP2 declaration 0x2cf7000
    void PruneInterior();
    // XP2 declaration 0x2cf7020
    void MakeDualGraph();
    // XP2 declaration 0x2cf72f0
    void IdentifyChokePoints();
    // XP2 declaration 0x2cf7a30
    void LogRegions();
    // XP2 declaration 0x2cf78f0
    void MergeRegionSinglePass(eastl::vector<GameCore::Map::MergeRegion, eastl::allocator> & scratchSpace);
    // XP2 declaration 0x2cf9850
    bool MergeCells(int removeRegion, int mergeRegion, int chokePoint);
    // XP2 declaration 0x2cf99a0
    void RemoveGraphCell(int i);
    // XP2 declaration 0x2cf7b00
    void PruneOrphans();
    // XP2 declaration 0x2cf7b60
    void SetRadii();
    // XP2 declaration 0x2cf7ec0
    bool PruneLeaves();
    // XP2 declaration 0x2cf7fb0
    bool PruneSmallRegions();
    // XP2 declaration 0x2cf8080
    void MarkRegions();
    // XP2 declaration 0x2cf83d0
    void FindChokePoints();
    // XP2 declaration 0x2cf8740
    void CleanGraph();
    // XP2 declaration 0x2cf87b0
    bool MergeGraphRegions(GameCore::Interfaces::ILogFile1 * log);
    // XP2 declaration 0x2cf8d40
    void MarkMapCells(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b, GameCore::Interfaces::ILogFile1 * log, const GameCore::Map::FloatCoord & center, uint tri);
};

} // namespace GameCore::Map
