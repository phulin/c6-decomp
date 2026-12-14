#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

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
    RegionCell(const RegionCell&) = default;
    RegionCell& operator=(const RegionCell&) = default;
    RegionCell(RegionCell&&) noexcept;
    RegionCell& operator=(RegionCell&&) noexcept;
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

public:
    // XP2 declaration 0x2cf4d90
    void Destruct();
    // XP2 declaration 0x2cf4ec0
    void Log(GameCore::Interfaces::ILogFile1 * log);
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

    const std::vector<PlotCoord>* vertices;
    std::vector<Int> indices{};
    std::vector<Edge> edges{};
    std::vector<Triangle> triangles{};
    std::vector<Edge> bridges{};
    std::vector<BridgeFace> joining{};

    using Verts = const std::vector<PlotCoord>&;
    MergeRegion(Verts, Int a, Int b, Int c);
    MergeRegion(const MergeRegion&) = default;
    MergeRegion& operator=(const MergeRegion&) = default;
    MergeRegion(MergeRegion&&) noexcept;
    MergeRegion& operator=(MergeRegion&&) noexcept;
    MergeRegion(Verts, MergeRegion& left, MergeRegion& right);
    bool MakeTriangle(Verts, MergeRegion& left, MergeRegion& right);
    void PruneUnitFaces(Verts);
    bool GetVerts(Verts, Id face, PlotCoord&, PlotCoord&, PlotCoord&) const;
    Id FindTriangleContainingPoint(Verts, Center, PlotCoord&, PlotCoord&) const;
    void CreateDualGraph(Verts, bool ranged, std::vector<RegionCell>&);

public:
    // XP2 declaration 0x2cf3c50
    void LogRegion();
    // XP2 declaration 0x2cfc370
    void Destruct();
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


    public:
        // XP2 declaration 0x2d006d0
        static void Construct(const Analysis::Line &);
        // XP2 declaration 0x2d00840
        static void Construct(Analysis::Line &&);
    };
    struct Chain {
        std::vector<std::vector<const Line*>> branches{};
        bool InChain(const Line*) const;


    public:
        // XP2 declaration 0x2cfebe0
        void Destruct();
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

public:
    // XP2 declaration 0x2cf5560
    void Destruct();
    // XP2 declaration 0x2cf7a30
    void LogRegions();
};

} // namespace c6::regions
