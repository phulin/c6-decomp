#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

#include <array>
#include <vector>

namespace Simulation::Regions {

using Id = std::uint32_t;
using Int = std::int32_t;
constexpr Id none = 0xffffffffu;
using Cube = std::array<float, 3>;
}

namespace GameCore::Map::Region { struct Builder; }

namespace Simulation::Regions {

// Signed Q8 axial coordinates and distances. PlotCoord holds whole tiles.
struct Center {
    Int x = 0, y = 0;
    bool operator==(const Center&) const = default;
};

}

namespace GameCore::Map {

PlotCoord operator-(const PlotCoord& lhs, const PlotCoord& rhs);

struct RegionCell {
    Simulation::Regions::Center center{};
    Simulation::Regions::Int radius = 0;
    std::vector<Simulation::Regions::Int> faces{}, links{};
    std::vector<std::array<Simulation::Regions::Int, 2>> pairs{};
    bool region = false, choke = false, pruned = false;

    RegionCell();
    RegionCell(const RegionCell&) = default;
    RegionCell& operator=(const RegionCell&) = default;
    RegionCell(RegionCell&&) noexcept;
    RegionCell& operator=(RegionCell&&) noexcept;
    // Linux XP2 RVA 0x2cf4d90
    ~RegionCell() = default;
    void Set(Simulation::Regions::Center, Simulation::Regions::Int radius, Simulation::Regions::Id face);
    void AddFace(Simulation::Regions::Id);
    void LinkTo(Simulation::Regions::Id);
    void ChangeChokePoint(Simulation::Regions::Int from, Simulation::Regions::Int to);
    void RemoveLink(Simulation::Regions::Int);
    [[nodiscard]] const Simulation::Regions::Center& Center() const;
    [[nodiscard]] Simulation::Regions::Int Radius() const;
    void ChangeRadius(Simulation::Regions::Int);
    [[nodiscard]] Simulation::Regions::Id Order() const;
    [[nodiscard]] Simulation::Regions::Int GetLink(Simulation::Regions::Id) const;
    void MakeRegionNode();
    [[nodiscard]] bool IsRegion() const;
    void MakeChokePoint(Simulation::Regions::Int a, Simulation::Regions::Int b);
    [[nodiscard]] bool IsChokePoint() const;
    void MarkPruned();
    [[nodiscard]] bool HasBeenPruned() const;

public:
    // XP2 declaration 0x2cf4ec0
    void Log(GameCore::Interfaces::ILogFile1 * log);
};

} // namespace GameCore::Map

namespace Simulation::Regions {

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

}

namespace GameCore::Map {

struct MergeRegion {
    struct Edge {
        Simulation::Regions::Int a, b;
        bool operator==(const Edge&) const = default;
    };
    struct Triangle {
        std::array<Simulation::Regions::Int, 3> edges;
        Simulation::Regions::Id cell = Simulation::Regions::none;
    };
    struct BridgeFace {
        bool left;
        Simulation::Regions::Int edge, second, third;
    };

    const std::vector<Simulation::PlotCoord>* vertices;
    std::vector<Simulation::Regions::Int> indices{};
    std::vector<Edge> edges{};
    std::vector<Triangle> triangles{};
    std::vector<Edge> bridges{};
    std::vector<BridgeFace> joining{};

    using Verts = const std::vector<Simulation::PlotCoord>&;
    MergeRegion(Verts, Simulation::Regions::Int a, Simulation::Regions::Int b, Simulation::Regions::Int c);
    MergeRegion(const MergeRegion&) = default;
    MergeRegion& operator=(const MergeRegion&) = default;
    MergeRegion(MergeRegion&&) noexcept;
    MergeRegion& operator=(MergeRegion&&) noexcept;
    // Linux XP2 RVA 0x2cfc370
    ~MergeRegion() = default;
    MergeRegion(Verts, MergeRegion& left, MergeRegion& right);
    bool MakeTriangle(Verts, MergeRegion& left, MergeRegion& right);
    void PruneUnitFaces(Verts);
    bool GetVerts(Verts, Simulation::Regions::Id face, Simulation::PlotCoord&, Simulation::PlotCoord&, Simulation::PlotCoord&) const;
    Simulation::Regions::Id FindTriangleContainingPoint(Verts, Simulation::Regions::Center, Simulation::PlotCoord&, Simulation::PlotCoord&) const;
    void CreateDualGraph(Verts, bool ranged, std::vector<RegionCell>&);

public:
    // XP2 declaration 0x2cf3c50
    void LogRegion();
};

struct MapAnalysis {
    struct Line {
        Simulation::PlotCoord start{}, end{};
        Simulation::Regions::Id area = Simulation::Regions::none, landmass = Simulation::Regions::none, start_area = Simulation::Regions::none, end_area = Simulation::Regions::none;
        Simulation::Regions::Int chain = -1;
        bool marked = false;
        Line() = default;
        // Linux XP2 RVA 0x2d006d0
        Line(const Line&) = default;
        // Linux XP2 RVA 0x2d00840
        Line(Line&&) noexcept = default;
        Line& operator=(const Line&) = default;
        Line& operator=(Line&&) noexcept = default;
        Line(Simulation::PlotCoord a, Simulation::PlotCoord b);
        Line(const GameCore::Map::Region::Builder&, const IInstance::Plot&, const IInstance::Plot&, Simulation::Regions::Id, Simulation::Regions::Id);
        bool operator==(const Line&) const;
    };
    struct Chain {
        std::vector<std::vector<const Line*>> branches{};
        // Linux XP2 RVA 0x2cfebe0
        ~Chain() = default;
        bool InChain(const Line*) const;
    };

    bool initialized = false;
    std::vector<Simulation::PlotCoord> verts{};
    std::vector<MergeRegion> regions{};
    std::vector<Simulation::PlotCoord> points{};
    std::vector<Line> lines{};
    std::vector<Chain> chains{};
    std::vector<RegionCell> graph{};
    bool ranged = false;
    // The native logging interface changes graph processing when a file exists.
    bool graph_log_available = false;

    MapAnalysis();
    MapAnalysis(const MapAnalysis&) = default;
    MapAnalysis(MapAnalysis&&) noexcept = default;
    MapAnalysis& operator=(const MapAnalysis&) = default;
    MapAnalysis& operator=(MapAnalysis&&) noexcept = default;
    // Linux XP2 RVA 0x2cf5560
    ~MapAnalysis() = default;
    void Initialize();
    void Uninitialize();
    [[nodiscard]] const std::vector<Simulation::PlotCoord>& GetChokePoints() const;
    [[nodiscard]] const std::vector<Line>& GetChokePointLines() const;
    static Simulation::Regions::Int orientation(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::PlotCoord c);
    static bool onSegment(Simulation::PlotCoord p, Simulation::PlotCoord a, Simulation::PlotCoord b);
    static bool intersects(Simulation::PlotCoord a, Simulation::PlotCoord b, Simulation::PlotCoord c, Simulation::PlotCoord d);
    void AnalyzeWholeMap(const GameCore::Map::Region::Builder*);
    void MakeAndSortVerts(const GameCore::Map::Region::Builder&);
    void MakeRegions();
    void MergeRegionSinglePass(std::vector<MergeRegion>& work);
    void MergeRegions();
    void PruneInterior();
    void MakeDualGraph(const GameCore::Map::Region::Builder&);
    void SetRadii(const GameCore::Map::Region::Builder&);
    void RemoveGraphCell(Simulation::Regions::Int index);
    void PruneOrphans();
    bool PruneLeaves();
    bool PruneSmallRegions();
    void MarkRegions();
    void FindChokePoints();
    void CleanGraph();
    bool MergeCells(Simulation::Regions::Int from, Simulation::Regions::Int to, Simulation::Regions::Int choke);
    bool MergeGraphRegions();
    void IdentifyChokePoints(const GameCore::Map::Region::Builder&);
    void MarkMapCells(const GameCore::Map::Region::Builder&, Simulation::PlotCoord a, Simulation::PlotCoord b);

public:
    // XP2 declaration 0x2cf7a30
    void LogRegions();
};

} // namespace GameCore::Map
