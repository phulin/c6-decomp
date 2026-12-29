#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }

namespace GameCore::Map {

using PlotList = eastl::vector<GameCore::PlotCoord, eastl::allocator>;

} // namespace GameCore::Map

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {

using FloatCoord = GameCore::TPlotCoord2<FixedPointT<8> >;

} // namespace GameCore::Map

namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Map { class MapAnalysis; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Map {

class RegionCell {
    friend class MapAnalysis;
    GameCore::Map::FloatCoord m_hexCoord;
    GameCore::FixedPoint m_radius;
    eastl::vector<int, eastl::allocator> m_regionFaces;
    eastl::vector<int, eastl::allocator> m_linkedCells;
    eastl::vector<int, eastl::allocator> m_chokePointCells;
    bool m_isRegion;
    bool m_isChokePoint;
    bool m_hasBeenPruned;
public:
    // XP2 declaration 0x2cf4d20
    RegionCell();
    // XP2 declaration 0x2cf4d90
    ~RegionCell();
    RegionCell(const GameCore::Map::RegionCell &);
    GameCore::Map::RegionCell & operator=(const GameCore::Map::RegionCell &);
    // XP2 declaration 0x2cf4dc0
    RegionCell(GameCore::Map::RegionCell && rhs);
    // XP2 declaration 0x2cf4e50
    GameCore::Map::RegionCell & operator=(GameCore::Map::RegionCell && rhs);
    // XP2 declaration 0x2cfbce0
    const GameCore::Map::FloatCoord & Center() const;
    // XP2 declaration 0x2cfc6d0
    GameCore::FixedPoint Radius() const;
    // XP2 declaration 0x2cfbda0
    void Set(const GameCore::Map::FloatCoord & center, GameCore::FixedPoint radius, uint face);
    // XP2 declaration 0x2cfc6f0
    void ChangeRadius(GameCore::FixedPoint newRadius);
    // XP2 declaration 0x2cfbcf0
    void AddFace(uint face);
    // XP2 declaration 0x2cfbdf0
    void LinkTo(uint cell);
    // XP2 declaration 0x2cfc6c0
    uint Order() const;
    // XP2 declaration 0x2cfc720
    int GetLink(uint link) const;
    // XP2 declaration 0x2cf51c0
    void ChangeChokePoint(int from, int to);
    // XP2 declaration 0x2cf5270
    void RemoveLink(int link);
    // XP2 declaration 0x2cfc730
    void MakeRegionNode();
    // XP2 declaration 0x2cfc740
    void MakeChokePoint(int regionA, int regionB);
    // XP2 declaration 0x2cfc500
    bool IsRegion() const;
    // XP2 declaration 0x2cfc4f0
    bool IsChokePoint() const;
    // XP2 declaration 0x2cfc790
    void MarkPruned();
    // XP2 declaration 0x2cfc780
    bool HasBeenPruned() const;
    // XP2 declaration 0x2cf4ec0
    void Log(GameCore::Interfaces::ILogFile1 * log);
};

} // namespace GameCore::Map

namespace GameCore::Map { class RegionCell; }

namespace GameCore::Map {

using RegionGraph = eastl::vector<GameCore::Map::RegionCell, eastl::allocator>;

} // namespace GameCore::Map

namespace GameCore { struct PlotCoord; }

namespace GameCore::Map {

class MergeRegion {
    struct Edge;
    struct Tri;
    struct TempTri;
    struct Edge {
        int verts[2];
    };
    struct Tri {
        uint edges[3];
        int dualCell;
    };
    struct TempTri {
        uint edges[3];
        bool left[3];
        bool right[3];
    };
    const GameCore::Map::PlotList * m_pVerts;
    eastl::vector<int, eastl::allocator> m_vertIndices;
    eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator> m_edges;
    eastl::vector<GameCore::Map::MergeRegion::Tri, eastl::allocator> m_triangles;
    eastl::vector<GameCore::Map::MergeRegion::Edge, eastl::allocator> m_lrEdges;
    eastl::vector<GameCore::Map::MergeRegion::TempTri, eastl::allocator> m_lrTris;
public:
    // XP2 declaration 0x2cf1030
    MergeRegion(const GameCore::Map::PlotList & verts, int a, int b, int c);
    // XP2 declaration 0x2cf1ab0
    MergeRegion(const GameCore::Map::PlotList & verts, GameCore::Map::MergeRegion & left, GameCore::Map::MergeRegion & right);
    MergeRegion(const GameCore::Map::MergeRegion &);
    GameCore::Map::MergeRegion & operator=(const GameCore::Map::MergeRegion &);
    // XP2 declaration 0x2cf37d0
    MergeRegion(GameCore::Map::MergeRegion && rhs);
    // XP2 declaration 0x2cf3890
    GameCore::Map::MergeRegion & operator=(GameCore::Map::MergeRegion && rhs);
    // XP2 declaration 0x2cf3a80
    void PruneUnitFaces();
    // XP2 declaration 0x2cf3c50
    void LogRegion();
    // XP2 declaration 0x2cf3e70
    void CreateDualGraph(GameCore::Map::RegionGraph & graph);
    // XP2 declaration 0x2cf4440
    uint FindTriangleContainingPoint(const GameCore::Map::FloatCoord & point, GameCore::PlotCoord & endPointA, GameCore::PlotCoord & endPointB);
    // XP2 declaration 0x2cf4be0
    bool GetVerts(uint tri, GameCore::PlotCoord & endPointA, GameCore::PlotCoord & endPointB, GameCore::PlotCoord & endPointC);
private:
    // XP2 declaration 0x2cf2580
    bool MakeTriangle(GameCore::Map::MergeRegion & left, GameCore::Map::MergeRegion & right, eastl::fixed_vector<int, 16, true, eastl::allocator> & omitFromConsiderationScratch);
};

} // namespace GameCore::Map

namespace GameCore::Interfaces { class ILogFile1; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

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
    ~MapAnalysis();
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

}
namespace GameCore::Map {
inline const GameCore::Map::FloatCoord & RegionCell::Center() const {
    return m_hexCoord;
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint RegionCell::Radius() const {
    return m_radius;
}
}
namespace GameCore::Map {
inline void RegionCell::AddFace(uint face) {
    m_regionFaces.push_back(static_cast<int>(face));
}
}
namespace GameCore::Map {
inline void RegionCell::LinkTo(uint cell) {
    m_linkedCells.push_back(static_cast<int>(cell));
}
}
namespace GameCore::Map {
inline uint RegionCell::Order() const {
    return m_linkedCells.size();
}
}
namespace GameCore::Map {
inline int RegionCell::GetLink(uint link) const {
    return m_linkedCells[link];
}
}
namespace GameCore::Map {
inline void RegionCell::MakeRegionNode() {
    m_isRegion = true;
}
}
namespace GameCore::Map {
inline bool RegionCell::IsRegion() const {
    return m_isRegion;
}
}
namespace GameCore::Map {
inline bool RegionCell::IsChokePoint() const {
    return m_isChokePoint;
}
}
namespace GameCore::Map {
inline void RegionCell::MarkPruned() {
    m_hasBeenPruned = true;
}
}
namespace GameCore::Map {
inline bool RegionCell::HasBeenPruned() const {
    return m_hasBeenPruned;
}
}

namespace GameCore::Map {
inline void RegionCell::MakeChokePoint(int regionA, int regionB) {
    m_isChokePoint = true;
    m_chokePointCells.push_back(regionA);
    m_chokePointCells.push_back(regionB);
}
}
namespace GameCore::Map {
inline void RegionCell::ChangeRadius(GameCore::FixedPoint newRadius) {
    m_radius = m_radius < newRadius ? m_radius : newRadius;
}
}
namespace GameCore::Map {
inline void RegionCell::Set(const GameCore::Map::FloatCoord& center, GameCore::FixedPoint radius, uint face) {
    m_hexCoord = center;
    m_radius = radius;
    m_regionFaces.push_back(static_cast<int>(face));
}
}

namespace GameCore::Map {
inline const eastl::vector<GameCore::PlotCoord, eastl::allocator> & MapAnalysis::GetChokePoints() {
    return m_chokePoints;
}
}
namespace GameCore::Map {
inline const eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator> & MapAnalysis::GetChokePointLines() {
    return m_storedChokePoints;
}
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d00690
inline bool MapAnalysis::ChokePointLine::operator==(const ChokePointLine& rhs) const {
    return rhs.EndPointA == EndPointA && rhs.EndPointB == EndPointB;
}

} // namespace GameCore::Map

namespace GameCore::Interfaces { class ICore; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore { struct PlotCoord; }
struct HEXVec;

namespace GameCore::Map {

// XP2 declaration 0x2cf0c00
GameCore::PlotCoord CoordToPlot(const GameCore::Map::FloatCoord & coord, GameCore::Map::FloatCoord & delta, bool findCenter);
// XP2 declaration 0x2cf4330
GameCore::FixedPoint Cross(const GameCore::Map::FloatCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2cf4400
GameCore::FixedPoint Cross(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2cf9600
GameCore::FixedPoint DistToLineSq(const GameCore::PlotCoord & endA, const GameCore::PlotCoord & endB, const GameCore::Map::FloatCoord & point);
// XP2 declaration 0x2cf9310
GameCore::FixedPoint GetDistToCell(const GameCore::PlotCoord & curCell, const GameCore::PlotCoord & fromCell, const GameCore::Map::FloatCoord & fromCellDelta);
// XP2 declaration 0x2cf94b0
GameCore::FixedPoint GetHexDistToCellSq(const GameCore::PlotCoord & curCell, const GameCore::PlotCoord & fromCell, const GameCore::Map::FloatCoord & fromCellDelta);
// XP2 declaration 0x2cf8cd0
GameCore::PlotCoord HexVecIterate(HEXVec & curPos, const HEXVec & delta);
// XP2 declaration 0x2cf3900
bool IsInCircle(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b, const GameCore::PlotCoord & c, const GameCore::PlotCoord & d);
// XP2 declaration 0x2cf0bc0
bool VertOrderLeft(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2cf19a0
bool intersects(const GameCore::Map::FloatCoord & p1, const GameCore::Map::FloatCoord & p2, const GameCore::PlotCoord & q1, const GameCore::PlotCoord & q2);
// XP2 declaration 0x2cf12b0
bool onSegment(const GameCore::Map::FloatCoord & a, const GameCore::PlotCoord & x, const GameCore::PlotCoord & y);
// XP2 declaration 0x2cf14b0
bool onSegment(const GameCore::PlotCoord & a, const GameCore::Map::FloatCoord & x, const GameCore::Map::FloatCoord & y);
// XP2 declaration 0x2cf07f0
GameCore::PlotCoord operator-(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2cf0850
int orientation(const GameCore::Map::FloatCoord & a, const GameCore::Map::FloatCoord & b, const GameCore::PlotCoord & c);
// XP2 declaration 0x2cf0a30
int orientation(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b, const GameCore::Map::FloatCoord & c);

} // namespace GameCore::Map
