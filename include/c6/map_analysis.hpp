#pragma once

#include "c6/geometry.hpp"

#include <array>
#include <vector>

namespace c6::regions {

using Id = std::uint32_t;
using Int = std::int32_t;
constexpr Id none = 0xffffffffu;
using Cube = std::array<float, 3>;
struct Builder;

// Signed Q8 axial coordinates and distances. PlotCoord holds whole tiles.
struct Center {
    Int x = 0, y = 0;
    bool operator==(const Center&) const = default;
};

struct RegionCell {
    regions::Center center{};
    Int radius = 0;
    std::vector<Int> faces{}, links{};
    std::vector<std::array<Int, 2>> pairs{};
    bool region = false, choke = false, pruned = false;

    RegionCell();
    void Set(regions::Center, Int radius, Id face);
    void AddFace(Id);
    void LinkTo(Id);
    void ChangeChokePoint(Int from, Int to);
    void RemoveLink(Int);
    [[nodiscard]] const regions::Center& Center() const;
    [[nodiscard]] Int Radius() const;
    void ChangeRadius(Int);
    [[nodiscard]] Id Order() const;
    [[nodiscard]] Int GetLink(Id) const;
    void MakeRegionNode();
    [[nodiscard]] bool IsRegion() const;
    void MakeChokePoint(Int a, Int b);
    [[nodiscard]] bool IsChokePoint() const;
    void MarkPruned();
    [[nodiscard]] bool HasBeenPruned() const;

#if 0 // XP2 scaffold
// GameCore::Map::RegionCell
public:
    // XP2 declaration 0x2cf4d90
    ~RegionCell();
    // No separate body
    RegionCell(const GameCore::Map::RegionCell &);
    // No separate body
    GameCore::Map::RegionCell & operator=(const GameCore::Map::RegionCell &);
    // XP2 declaration 0x2cf4dc0  stock constructor
    RegionCell(GameCore::Map::RegionCell && rhs);
    // XP2 declaration 0x2cf4e50
    GameCore::Map::RegionCell & operator=(GameCore::Map::RegionCell && rhs);
    // XP2 declaration 0x2cf4ec0
    void Log(GameCore::Interfaces::ILogFile1 * log);
#endif // XP2 scaffold
};

bool VertOrderLeft(PlotCoord, PlotCoord);
float HexMagnitudeSq(PlotCoord);
float HexDotProduct(PlotCoord, PlotCoord);
bool IsInCircle(PlotCoord, PlotCoord, PlotCoord, PlotCoord);
bool CircumCircleStd(PlotCoord, PlotCoord, PlotCoord, Center&, Int& radius);
bool CircumCircleRanged(PlotCoord, PlotCoord, PlotCoord, Center&, Int& radius);
PlotCoord CoordToPlot(Center, Center& offset, bool nearest);
Int GetDistToCell(PlotCoord, PlotCoord, Center offset);
Int GetHexDistToCellSq(PlotCoord, PlotCoord, Center offset);
Int DistToLineSq(PlotCoord, PlotCoord, Center);
Int Cross(PlotCoord, PlotCoord);
Int Cross(Center, PlotCoord);
Int orientation(Center, Center, PlotCoord);
Int orientation(PlotCoord, PlotCoord, Center);
bool onSegment(Center, PlotCoord, PlotCoord);
bool onSegment(PlotCoord, Center, Center);
bool intersects(Center, Center, PlotCoord, PlotCoord);
PlotCoord HexVecIterate(Cube&, const Cube&);

struct MergeRegion {
    struct Edge {
        Int a, b;
        bool operator==(const Edge&) const = default;
    };
    struct Triangle {
        std::array<Int, 3> edges;
        Id cell = none;
    };
    struct BridgeFace {
        bool left;
        Int edge, second, third;
    };

    std::vector<Int> indices{};
    std::vector<Edge> edges{};
    std::vector<Triangle> triangles{};
    std::vector<Edge> bridges{};
    std::vector<BridgeFace> joining{};

    using Verts = const std::vector<PlotCoord>&;
    MergeRegion(Verts, Int a, Int b, Int c);
    MergeRegion(Verts, MergeRegion& left, MergeRegion& right);
    bool MakeTriangle(Verts, MergeRegion& left, MergeRegion& right);
    void PruneUnitFaces(Verts);
    bool GetVerts(Verts, Id face, PlotCoord&, PlotCoord&, PlotCoord&) const;
    Id FindTriangleContainingPoint(Verts, Center, PlotCoord&, PlotCoord&) const;
    void CreateDualGraph(Verts, bool ranged, std::vector<RegionCell>&);

#if 0 // XP2 scaffold
// GameCore::Map::MergeRegion
public:
    // XP2 declaration 0x2cfc370
    ~MergeRegion();
    // No separate body
    MergeRegion(const GameCore::Map::MergeRegion &);
    // No separate body
    GameCore::Map::MergeRegion & operator=(const GameCore::Map::MergeRegion &);
    // XP2 declaration 0x2cf37d0  stock constructor
    MergeRegion(GameCore::Map::MergeRegion && rhs);
    // XP2 declaration 0x2cf3890
    GameCore::Map::MergeRegion & operator=(GameCore::Map::MergeRegion && rhs);
    // XP2 declaration 0x2cf3c50
    void LogRegion();
#endif // XP2 scaffold
};

struct Analysis {
    struct Line {
        PlotCoord start{}, end{};
        Id area = none, landmass = none, start_area = none, end_area = none;
        Int chain = -1;
        bool marked = false;
        Line() = default;
        Line(PlotCoord a, PlotCoord b) : start(a), end(b) {}
        Line(const Builder&, const Map::Plot&, const Map::Plot&, Id, Id);
        bool operator==(const Line&) const;

#if 0 // XP2 scaffold
// GameCore::Map::MapAnalysis::ChokePointLine
public:
    // XP2 declaration 0x2d006d0
    Line(const GameCore::Map::MapAnalysis::ChokePointLine &);
    // XP2 declaration 0x2d00840
    Line(GameCore::Map::MapAnalysis::ChokePointLine &&);
#endif // XP2 scaffold
    };
    struct Chain {
        std::vector<std::vector<const Line*>> branches{};
        bool InChain(const Line*) const;

#if 0 // XP2 scaffold
// GameCore::Map::MapAnalysis::ChokePointChain
public:
    // XP2 declaration 0x2cfebe0
    ~Chain();
#endif // XP2 scaffold
    };

    bool initialized = false;
    std::vector<PlotCoord> verts{};
    std::vector<MergeRegion> regions{};
    std::vector<PlotCoord> points{};
    std::vector<Line> lines{};
    std::vector<Chain> chains{};
    std::vector<RegionCell> graph{};
    bool ranged = false;
    // The native logging interface changes graph processing when a file exists.
    bool graph_log_available = false;

    Analysis();
    void Initialize();
    void Uninitialize();
    [[nodiscard]] const std::vector<PlotCoord>& GetChokePoints() const;
    [[nodiscard]] const std::vector<Line>& GetChokePointLines() const;
    static Int orientation(PlotCoord a, PlotCoord b, PlotCoord c);
    static bool onSegment(PlotCoord p, PlotCoord a, PlotCoord b);
    static bool intersects(PlotCoord a, PlotCoord b, PlotCoord c, PlotCoord d);
    void AnalyzeWholeMap(const Builder*);
    void MakeAndSortVerts(const Builder&);
    void MakeRegions();
    void MergeRegionSinglePass(std::vector<MergeRegion>& work);
    void MergeRegions();
    void PruneInterior();
    void MakeDualGraph(const Builder&);
    void SetRadii(const Builder&);
    void RemoveGraphCell(Int index);
    void PruneOrphans();
    bool PruneLeaves();
    bool PruneSmallRegions();
    void MarkRegions();
    void FindChokePoints();
    void CleanGraph();
    bool MergeCells(Int from, Int to, Int choke);
    bool MergeGraphRegions();
    void IdentifyChokePoints(const Builder&);
    void MarkMapCells(const Builder&, PlotCoord a, PlotCoord b);

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::MapAnalysis
public:
    // XP2 declaration 0x2cf5560
    ~Analysis();
    // No separate body
    eastl::vector<c6::regions::Analysis::ChokePointChain, eastl::allocator> & GetChokePointChains();
private:
    // XP2 declaration 0x2cf7a30
    void LogRegions();
#endif // XP2 scaffold
};

} // namespace c6::regions

#if 0 // XP2 scaffold
// GameCore::Map::MergeRegion::Edge
namespace GameCore::Map {
struct MergeRegion::Edge {
public:
    int verts[2];  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::MergeRegion::TempTri
namespace GameCore::Map {
struct MergeRegion::TempTri {
public:
    uint edges[3];  // offset 0x0
    bool left[3];  // offset 0xc
    bool right[3];  // offset 0xf
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::MergeRegion::Tri
namespace GameCore::Map {
struct MergeRegion::Tri {
public:
    uint edges[3];  // offset 0x0
    int dualCell;  // offset 0xc
};
}
#endif // XP2 scaffold
