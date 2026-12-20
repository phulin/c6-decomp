#include "Math/Scalar.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace Simulation;
using namespace Simulation::Regions;
namespace init = Simulation::Initialization;
namespace py = Simulation::PlotYield;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void records() {
    check(Math::count_bits_set(0) == 0 && Math::count_bits_set(~0u) == 32 &&
          Math::count_bits_set(0x80000001u) == 2 && Math::count_bits_set(0x55555555u) == 16,
          "32-bit area mask population");
    GameCore::Map::Region::Instance r;
    check(r.GetPlotCount() == 0 && r.GetArea() == none && !r.chokepoint &&
          r.links.capacity() >= 4 && r.continent == -1, "new instance");
    r.ChangePlotCount(-3);
    r.SetArea(0x80000001u);
    r.JoinTo(9);
    r.JoinTo(4);
    r.JoinTo(9);
    r.Initialize(55);
    auto copy = r;
    copy.BreakLinkTo(9);
    check(copy.links.size() == 1 && copy.GetLink(0) == 4 && r.links.size() == 2 &&
          copy.GetID() == 55 && copy.GetArea() == r.GetArea() && copy.GetPlotCount() == -3,
          "region copy owns independent links");
    r.Uninitialize();
    check(r.GetID() == 55 && r.GetArea() == 0x80000001u && r.GetPlotCount() == -3 &&
          r.links.size() == 2 && r.GetLink(1) == 4, "initialize only writes ID");
    r.links = {3, 9, 4, 9, 7};
    r.BreakLinkTo(9);
    r.BreakLinkTo(42);
    check(r.links == std::vector<Id>{3, 4, 7}, "erase every matching link in order");

    Simulation::Map::LiveCityMap map(5, 3, false, false);
    GameCore::Map::Region::Container pool(map);
    const auto& read = pool;
    pool.Initialize();
    check(&read.map == &map && pool.instances.Capacity() >= 16 &&
          !read.GetCount() && !pool.Get(-1) && read.begin() == read.end() && pool.begin() == pool.end(), "reserve and empty");
    auto* a = pool.Add();
    auto* b = pool.Add();
    a->ChangePlotCount(2);
    b->ChangePlotCount(1);
    check(a->id == 0x10000 && b->id == 0x20001 && pool.Get(1) == b && read.Get(0) == a &&
          pool.GetCount() == 2 && pool.GetCountOfSize(2, false) == 1 &&
          pool.GetCountOfSize(2, true) == 1, "sequential IDs and inclusive counts");
    auto it = pool.begin();
    check(&*it == a && &*++it == b && ++it == pool.end(), "live regions in slot order");
    pool.Remove(0);
    pool.Remove(0);
    auto live = read.begin();
    check(&*live == b && ++live == read.end(), "const iterator skips vacancy");
    check(!pool.Get(0) && pool.GetCount() == 1, "freed slot");
    a = pool.Add();
    check(a->id == 0x30000 && read.Get(0x10000) == a && a->GetPlotCount() == 0,
          "low word lookup on reuse");
    auto* p = pool.AddChokepoint();
    check(p->id == 0x10000 && !p->initialized && read.GetChokepoint(0) == p &&
          pool.GetChokepoint(0x10000) == p &&
          &pool.EditChokepoints() == &read.GetChokepoints(), "independent pools");
    p->Initialize(p->id, {0, 0}, {3, 0});
    a->JoinTo(p->id);
    check(a->IsChokepoint(pool, {1, 0}) && !a->IsChokepoint(pool, {0, 0}) &&
          !b->IsChokepoint(pool, {1, 0}), "only linked interiors match");
    pool.RemoveChokepoint(0);
    check(!pool.GetChokepoint(0) && pool.AddChokepoint()->id == 0x20000, "reuse chokepoint");
    pool.Clear();
    check(!pool.GetCount() && !pool.GetChokepoint(0) && pool.Add()->id == 0x10000 &&
          pool.AddChokepoint()->id == 0x10000, "clear resets both sequences");
    pool.Uninitialize();
    check(!pool.GetCount() && !read.GetChokepoint(0), "release");
}

void lines() {
    std::array<Cube, 3> v{{{.5f, .5f, -1}, {-.5f, -.5f, 1}, {.1f, .5f, -.6f}}};
    RoundArray(v, v);
    check(v[0] == Cube{0, 1, -1} && v[1] == Cube{0, -1, 1} &&
          v[2] == Cube{0, 1, -1} && Round({.3f, .3f, -.6f}) == Cube{0, 0, 0},
          "round and correct first greatest error");
    GameCore::Map::Region::Chokepoint p;
    check(!p.initialized && p.id == none && p.points.empty(), "new chokepoint");
    p.SetID(5);
    check(p.GetID() == 5 && !p.initialized, "ID alone");
    p.Initialize(6, {4, 0}, {0, 0});
    check(p.initialized && p.GetID() == 6 && p.GetStart() == PlotCoord{4, 0} &&
          p.GetEnd() == PlotCoord{0, 0} && !p.Contains({4, 0}) && p.Contains({2, 0}) &&
          p.points == std::vector<PlotCoord>{{1, 0}, {2, 0}, {3, 0}}, "canonical interior order");
    check(p.JoinRegion(8) && p.JoinRegion(8) && p.NumRegions() == 1 &&
          p.JoinRegion(3) && !p.JoinRegion(3) && !p.JoinRegion(4) &&
          p.GetFront() == 8 && p.GetBack() == 3 && p.NumRegions() == 2,
          "full check precedes duplicate check");
    p.Initialize(7, {0, 0}, {3, 0});
    check(p.points.size() == 3 && p.NumRegions() == 2, "reinitialize leaves links and interiors");
    p.Uninitialize();
    check(!p.initialized && p.GetID() == none && p.endpoints.empty() &&
          p.points.empty() && !p.NumRegions(), "clear all lists");
    p.Initialize(8, {1, 1}, {1, 1});
    check(p.points.empty(), "zero length");
    p.Initialize(9, {2, 4}, {0, 0});
    check(p.points == std::vector<PlotCoord>{{0, 1}, {1, 2}, {1, 3}}, "equal axial x");
    p.JoinRegion(8);
    p.Reset();
    check(!p.initialized && p.GetID() == none && !p.NumRegions() &&
          p.endpoints.empty() && p.points.empty(), "reset releases the entire chokepoint");
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Simulation::Movement::Reporter {
    void Send(Simulation::Movement::Event) override {}
    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return 0; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Id) override { throw std::runtime_error("setup"); }
    bool CanTrain(Id, Int) override { return false; }
    bool CanConstruct(Id, Int) override { return false; }
    Int PurchaseCost(Id, Simulation::Religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, Simulation::Religion::FaithItem, Int) override {}
    void Notify(Int, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(GameCore::City::Religion&, Int, Int) override {}
    void ReportReligion(const GameCore::City::Religion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Int, bool) const override {
        return 0;
    }
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay{true}, map_rng;
    Simulation::Map::LiveCityMap map;
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    GameCore::Map::Improvement::Builder build{cities, yields};
    Wonders::World land{build};
    GameCore::Map::Region::Container regions{map};
    GameCore::Map::Region::Builder b{land, regions};
    std::vector<std::pair<Int, Int>> writes{};

    Fixture(int width, int height, bool wrap = false) : map(width, height, wrap, false) {
        cities.plots.resize(map.GetPlotCount());
        defs.terrains.resize(2);
        defs.terrains[1].water = true;
        for (auto& tile : build.tiles) tile.area = 33;
        for (auto& p : yields.plots) p.terrain = 0;
        b.set_continent_type = [&](const GameCore::Map::IInstance::Plot& p, Int type) {
            writes.emplace_back(p.index, type);
            yields.plots.at(p.index).continent = type;
        };
    }
};

void cells() {
    GameCore::Map::RegionCell cell;
    check(!cell.Order() && !cell.IsRegion() && !cell.IsChokePoint() && !cell.HasBeenPruned() &&
          cell.Center() == Center{} && cell.Radius() == 0, "default graph cell");
    cell.Set({1, -5}, 256, 4);
    cell.AddFace(4);
    cell.Set({257, 59}, 170, 7);
    cell.ChangeRadius(190);
    check(cell.faces == std::vector<Int>{4, 4, 7} && cell.Center() == Center{257, 59} &&
          cell.Radius() == 170, "append faces and replace position");
    cell.ChangeRadius(-3);
    cell.MakeRegionNode();
    cell.MarkPruned();
    cell.LinkTo(5);
    cell.LinkTo(3);
    cell.LinkTo(3);
    cell.LinkTo(1);
    check(cell.Radius() == -3 && cell.IsRegion() && cell.HasBeenPruned() &&
          cell.Order() == 4 && cell.GetLink(0) == 5, "radius only decreases, links repeat");
    cell.MakeChokePoint(3, 4);
    cell.MakeChokePoint(4, 3);
    cell.MakeChokePoint(4, 6);
    cell.MakeChokePoint(5, 4);
    cell.ChangeChokePoint(4, 3);
    check(cell.IsChokePoint() && cell.pairs == decltype(cell.pairs){{3, 4}, {4, 3}, {3, 6}, {5, 3}},
          "retarget either side without collapsing a pair");
    cell.MakeChokePoint(5, 1);
    cell.RemoveLink(3);
    check(cell.links == std::vector<Int>{4, 1} && cell.pairs == decltype(cell.pairs){{4, 1}},
          "erase consecutive links and pairs and compact indices");
    const auto* faces = cell.faces.data();
    GameCore::Map::RegionCell moved{std::move(cell)};
    check(moved.faces.data() == faces && moved.links == std::vector<Int>{4, 1} &&
          moved.pairs == decltype(moved.pairs){{4, 1}} && moved.IsChokePoint() &&
          moved.HasBeenPruned() && moved.IsRegion() && moved.Center() == Center{257, 59} &&
          moved.Radius() == -3, "move retains cell graph storage, flags and signed coordinates");
    cell = std::move(moved);
    auto& alias = cell;
    check(&(cell = std::move(alias)) == &cell && cell.faces.data() == faces &&
          cell.links.size() == 2 && cell.pairs.size() == 1, "cell move assignment and self-move");
    cell.RemoveLink(1);
    check(cell.pairs.empty() && cell.IsChokePoint(), "removal does not reset the flag");
}

GameCore::Map::MapAnalysis path_graph(std::initializer_list<Int> radii) {
    GameCore::Map::MapAnalysis a;
    for (auto radius : radii) {
        Int i = a.graph.size();
        a.graph.emplace_back().Set({i * 1024, 0}, radius, i);
        if (i) {
            a.graph[i - 1].LinkTo(i);
            a.graph[i].LinkTo(i - 1);
        }
    }
    return a;
}

void graph() {
    auto a = path_graph({768, 512, 256});
    a.graph.emplace_back();
    a.PruneOrphans();
    check(a.graph.size() == 3 && a.PruneLeaves() && a.graph.size() == 2 &&
          a.PruneLeaves() && !a.PruneLeaves() && a.graph[0].Radius() == 768,
          "one forward leaf sweep and repeated passes");
    a = path_graph({384, 384});
    check(!a.PruneLeaves() && !a.PruneSmallRegions(), "equal radius and exact threshold");
    a.graph[0].ChangeRadius(383);
    check(a.PruneSmallRegions() && a.graph.size() == 1, "strict 1.5 radius cutoff");
    a = path_graph({1000, 512, 512, 512});
    a.MarkRegions();
    check(a.graph[0].region && !a.graph[1].region && !a.graph[2].region && a.graph[3].region,
          "degree two cutoff is strict");
    a.FindChokePoints();
    check(a.graph[2].pairs == decltype(a.graph[2].pairs){{0, 3}} &&
          a.graph[2].links == std::vector<Int>{1, 3, 0} && a.graph[0].GetLink(1) == 2,
          "last tied interior wins over equal end");
    a.CleanGraph();
    check(a.graph.size() == 3 && a.graph[1].pairs[0] == std::array<Int, 2>{0, 2} &&
          a.graph[1].links == std::vector<Int>{2, 0}, "contract pass-through nodes");
    a.RemoveGraphCell(0);
    check(a.graph[0].links == std::vector<Int>{1} && a.graph[0].pairs.empty(),
          "reindex links after graph removal");
    a = path_graph({100, 700, 701, 1200});
    a.graph[2].center.x = 1100;
    a.MarkRegions();
    check(!a.graph[1].region && a.graph[2].region, "covered and isolated degree-two maxima");

    a = path_graph({600, 550, 650});
    a.graph[1].MakeChokePoint(0, 2);
    check(a.MergeGraphRegions() && a.graph.size() == 1 && a.graph[0].radius == 650 &&
          !a.MergeGraphRegions(), "remove smaller region and its emptied choke");
    a = path_graph({1000, 500, 1000});
    a.graph[1].MakeChokePoint(0, 2);
    check(a.MergeGraphRegions() && a.graph.size() == 3 && a.graph[1].HasBeenPruned() &&
          !a.MergeGraphRegions(), "narrow choke marked without merging");
    a = path_graph({600, 600});
    a.graph[1].MakeChokePoint(0, 1);
    check(a.MergeGraphRegions() && a.graph.size() == 1 && a.graph[0].center.x == 0,
          "tie retains first region when second endpoint is the choke");
    a = path_graph({100, 200, 300, 400, 500});
    a.graph[2].MakeChokePoint(1, 3);
    a.graph[2].MakeChokePoint(1, 4);
    check(!a.MergeCells(1, 3, 2) && a.graph[0].links == std::vector<Int>{2} &&
          a.graph[1].pairs[0] == std::array<Int, 2>{2, 3}, "rewire links and retain second pair");
    check(a.MergeCells(2, 3, 1) && a.graph.size() == 2, "remove last pair");
}

void metric() {
    check(HexMagnitudeSq({1, -1}) == 3 && HexMagnitudeSq({1, 1}) == 9 &&
          HexDotProduct({1, 0}, {0, 1}) == 1.5f, "triangulation metric");
    check(IsInCircle({0, 0}, {4, 0}, {0, 4}, {1, 1}) &&
          !IsInCircle({0, 0}, {4, 0}, {0, 4}, {4, 0}), "strict incircle determinant");
    Center p;
    Int radius;
    check(CircumCircleStd({0, 0}, {4, 0}, {0, 4}, p, radius) &&
          p == Center{341, 341} && radius == 1024, "Q8 circumcenter truncation");
    check(!CircumCircleStd({0, 0}, {0, 1}, {0, 2}, p, radius) &&
          !CircumCircleRanged({3, 9}, {3, 1}, {3, 2}, p, radius), "collinear triples");
    check(CircumCircleRanged({200, 80}, {204, 80}, {200, 84}, p, radius) &&
          p == Center{200 * 256 + 341, 80 * 256 + 341} && radius == 1024,
          "ranged circumcenter adds translation after division");
    Center offset;
    check(CoordToPlot({-1, -1}, offset, false) == PlotCoord{-2, -1} && offset == Center{255, 255} &&
          CoordToPlot({190, 0}, offset, true) == PlotCoord{1, 0} && offset == Center{-66, 0} &&
          CoordToPlot({0, 450}, offset, true) == PlotCoord{1, 2} && offset == Center{0, -62} &&
          CoordToPlot({221, 213}, offset, true) == PlotCoord{1, 1} && offset == Center{-35, -43},
          "plot conversion and signed fractional offset");
    check(GetHexDistToCellSq({2, 1}, {1, 0}, {}) == 768 &&
          GetDistToCell({3, 2}, {1, 2}, {128, 0}) == 384 &&
          DistToLineSq({0, 0}, {3, 0}, {256, 256}) == 192, "distance and projected line metric");
    check(Cross(PlotCoord{1, 0}, {0, 2}) == 1024 && Cross(Center{128, 0}, {0, 2}) == 512,
          "cross products use doubled projected x");
    Center a{0, 0}, b{512, 0};
    PlotCoord c{1, -1}, d{1, 1};
    check(orientation(a, b, c) == 1 && orientation(a, b, d) == 2 &&
          orientation(c, d, a) == 2 && orientation(c, d, b) == 1 &&
          intersects(a, b, c, d) && !intersects(a, b, {4, 1}, {4, -1}), "mixed intersections");
    check(onSegment(b, {0, 0}, {2, 0}) && onSegment({2, 0}, a, b) &&
          !onSegment(a, {0, 0}, {2, 0}) && !onSegment({0, 0}, a, b),
          "second endpoint tests y twice in mixed overloads");
    Fixture f(5, 5);
    auto& analysis = f.b.analysis;
    analysis.graph.emplace_back().Set({256, 512}, 1000, 0);
    f.yields.plots[13].impassable = true;
    analysis.SetRadii(f.b);
    check(analysis.graph[0].radius == 256, "shrink to adjacent obstacle");
}

void triangulation() {
    check(VertOrderLeft({1, 3}, {2, 0}) && VertOrderLeft({3, 4}, {3, 1}) &&
          !VertOrderLeft({3, 3}, {3, 1}), "grid x, even rows then odd rows");
    Fixture f(7, 5);
    for (auto i : {0, 3, 22, 25}) f.yields.plots[i].terrain = 1;
    auto& a = f.b.analysis;
    a.MakeAndSortVerts(f.b);
    check(a.verts == std::vector<PlotCoord>{{0, 0}, {0, 3}, {3, 0}, {3, 3}},
          "sort in grid space before axial conversion");
    a.MakeRegions();
    check(a.regions.size() == 2 && a.regions[0].indices == std::vector<Int>{0, 1} &&
          a.regions[1].indices == std::vector<Int>{2, 3}, "remainder one uses two pairs");
    GameCore::Map::MergeRegion left(a.verts, 0, 1, -1), right(a.verts, 2, 3, -1);
    GameCore::Map::MergeRegion stage(a.verts, 0, -1, -1);
    stage.bridges.push_back({0, 0});
    check(stage.MakeTriangle(a.verts, left, right) && stage.bridges.back() == GameCore::Map::MergeRegion::Edge{1, 0} &&
          stage.MakeTriangle(a.verts, left, right) && !stage.MakeTriangle(a.verts, left, right),
          "left then right bridge and no remaining upper vertex");
    GameCore::Map::MergeRegion merged(a.verts, left, right);
    check(merged.triangles.size() == 2 && merged.edges.size() == 5 &&
          merged.triangles[1].edges == std::array<Int, 3>{4, 3, 2}, "adjust right and bridge indices");
    merged.bridges.push_back({7, 8});
    merged.joining.push_back({true, 9, 10, 11});
    const auto* edge_data = merged.edges.data();
    GameCore::Map::MergeRegion moved(std::move(merged));
    check(moved.vertices == &a.verts && moved.edges.data() == edge_data &&
          moved.indices.size() == 4 && moved.triangles.size() == 2 &&
          moved.bridges.back() == GameCore::Map::MergeRegion::Edge{7, 8} && moved.joining.back().third == 11,
          "merge move retains vertex source and all five buffers");
    merged = std::move(moved);
    auto& alias = merged;
    check(&(merged = std::move(alias)) == &merged && merged.edges.data() == edge_data &&
          merged.joining.back().second == 10, "merge move assignment and self-move");
    std::vector<GameCore::Map::MergeRegion> work;
    a.MergeRegionSinglePass(work);
    check(a.regions.size() == 1 && work.size() == 2 && a.regions[0].edges == merged.edges,
          "swap output into live regions");
    a.PruneInterior();
    check(a.regions.front().triangles.size() == 2, "keep broad triangles");
    auto& m = a.regions.front();
    PlotCoord x, y, z;
    check(m.GetVerts(a.verts, 0, x, y, z) && x == PlotCoord{0, 0} && y == PlotCoord{0, 3} &&
          z == PlotCoord{3, 0} && !m.GetVerts(a.verts, none, x, y, z), "recover face vertices");
    check(m.FindTriangleContainingPoint(a.verts, {256, 1}, x, y) == 0 &&
          x == PlotCoord{0, 0} && y == x &&
          m.FindTriangleContainingPoint(a.verts, {0, -300}, x, y) == none, "nearest third edge outputs");
    std::vector<GameCore::Map::RegionCell> cells;
    m.CreateDualGraph(a.verts, false, cells);
    check(cells.size() == 2 && cells[0].GetLink(0) == 1 && cells[1].GetLink(0) == 0 &&
          cells[1].center == Center{512, 512}, "dual graph across shared diagonal");
    a.MakeDualGraph(f.b);
    check(a.graph.size() == 2 && a.graph.front().IsChokePoint(), "equal endpoint radius picks first");
    a.IdentifyChokePoints(f.b);
    check(a.lines.size() == 1 && !a.points.empty(), "walk selected triangle edge");
    f.b.Initialize();
    auto saved = a.lines;
    f.b.Calculate();
    check(a.lines == saved && f.b.container.GetChokepoint(0), "builder runs analysis without override");
    a.graph_log_available = true;
    a.AnalyzeWholeMap(&f.b);
    check(a.graph.empty() && a.points.empty() && a.lines == saved,
          "log-file branch merges graph, retaining earlier lines");
    a.AnalyzeWholeMap(nullptr);
    check(a.graph.empty() && a.verts.empty() && a.regions.empty() && a.lines == saved,
          "null map still clears transient state");
    Fixture large(107, 1);
    a.AnalyzeWholeMap(&large.b);
    check(a.ranged && a.regions.empty(), "ranged selection on empty wide map");

    a.verts = {{0, 0}, {0, 1}, {1, 0}, {2, 0}, {2, 1}, {3, 0}, {4, 0}, {4, 1}};
    GameCore::Map::MergeRegion small(a.verts, 0, 1, 2);
    check(small.triangles.size() == 1, "noncollinear triple creates one face");
    small.PruneUnitFaces(a.verts);
    check(small.triangles.empty(), "unit face removal");
    a.MakeRegions();
    check(a.regions.size() == 3 && a.regions.back().indices.size() == 2, "trailing pair");
    a.MergeRegions();
    check(a.regions.size() == 1 && a.regions[0].indices.size() == 8, "odd merge passes");
}

void marking() {
    check(GameCore::Map::operator-({INT32_MIN, INT32_MAX}, {1, -1}) == PlotCoord{INT32_MAX, INT32_MIN},
          "map subtraction wraps both components");
    Fixture f(5, 1);
    auto& a = f.b.analysis;
    f.build.tiles[0].area = 99;
    f.cities.plots[1].landmass = 17;
    GameCore::Map::MapAnalysis::Line line(f.b, *f.map.GetPlot(0), *f.map.GetPlot(4), 33, 17);
    check(line.start_area == 99 && line.end_area == 33 && line.area == 33 && line.landmass == 17 &&
          line.chain == -1 && !line.marked && line == GameCore::Map::MapAnalysis::Line{{0, 0}, {4, 0}} &&
          line != GameCore::Map::MapAnalysis::Line{{4, 0}, {0, 0}}, "ordered line identity ignores metadata");
    GameCore::Map::MapAnalysis::Chain chain{{{}, {&line}}};
    auto copy = line;
    check(chain.InChain(&line) && !chain.InChain(&copy), "chain tests pointer identity");
    Cube p{1, 2, 5};
    check(HexVecIterate(p, {.5f, .5f, 1}) == PlotCoord{1, 3} && p == Cube{1.5f, 2.5f, -4},
          "continuous cube retained separately from rounded output");
    f.build.tiles[2].area = 15;
    a.MarkMapCells(f.b, {4, 0}, {0, 0});
    check(a.lines.empty() && a.points == std::vector<PlotCoord>{{1, 0}, {2, 0}, {3, 0}, {4, 0}},
          "keep visited points including end even on area mismatch");
    f.build.tiles[2].area = 33;
    a.MarkMapCells(f.b, {4, 0}, {0, 0});
    a.MarkMapCells(f.b, {4, 0}, {0, 0});
    a.MarkMapCells(f.b, {0, 0}, {4, 0});
    check(a.lines.size() == 2 && a.points.size() == 4 && a.lines[0].landmass == 17 &&
          a.lines[1] == line, "distinct endpoint orders and shared point set");
    a.Initialize();
    a.chains.push_back(chain);
    a.graph.emplace_back();
    a.verts = {{0, 0}, {2, 0}};
    a.MakeRegions();
    a.Uninitialize();
    check(!a.initialized && a.chains.empty() && a.points.empty() && a.lines.empty() &&
          a.graph.empty() && a.regions.empty() && a.verts.empty(), "clear all analysis vectors");
}

void path() {
    GameCore::Map::MapAnalysis a;
    check(!a.initialized && a.verts.empty() && a.regions.empty() && a.graph.empty() &&
          a.points.empty() && a.lines.empty() && a.chains.empty(), "new analyzer");
    a.Initialize();
    a.points = {{2, 0}};
    a.lines = {{{1, 0}, {3, 0}}};
    check(a.initialized && a.GetChokePoints().size() == 1 &&
          a.GetChokePointLines()[0].start == PlotCoord{1, 0}, "analysis access");
    a.Uninitialize();
    check(!a.initialized && a.points.empty() && a.lines.empty(), "clear analysis");
    check(GameCore::Map::MapAnalysis::orientation({0, 0}, {2, 0}, {1, 1}) == 2 &&
          GameCore::Map::MapAnalysis::orientation({0, 0}, {2, 0}, {1, -1}) == 1 &&
          GameCore::Map::MapAnalysis::orientation({0, 0}, {2, 0}, {3, 0}) == 0 &&
          GameCore::Map::MapAnalysis::onSegment({1, 0}, {0, 0}, {2, 0}) &&
          !GameCore::Map::MapAnalysis::onSegment({0, 0}, {0, 0}, {2, 0}) &&
          GameCore::Map::MapAnalysis::intersects({0, 0}, {2, 0}, {1, -1}, {1, 1}) &&
          !GameCore::Map::MapAnalysis::intersects({0, 0}, {2, 0}, {2, 0}, {2, 2}), "strict intersections");
    Fixture f(5, 3, true);
    auto& b = f.b;
    check(!b.finder && !b.initialized && b.owners.size() == 15, "new builder");
    b.Initialize();
    auto* finder = b.finder.get();
    finder->SetWrap(false, true);
    b.Initialize();
    check(b.initialized && b.analysis.initialized && finder == b.finder.get() &&
          finder->force_reset && finder->path.grid.wrap_x && !finder->path.grid.wrap_y, "reuse");
    finder->path.destination = {1, 2};
    check(b.PathDest({1, 2}) && !b.PathDest({1, 0}) && !b.PathDest({2, 2}), "destination");
    finder->path.grid.height = 2;
    b.Initialize();
    check(b.finder->GetHeight() == 3 && !b.finder->force_reset, "replace wrong dimensions");
    b.current = b.container.Add();
    auto& left = b.finder->normal({1, 1});
    auto& center = b.finder->normal({2, 1});
    check(b.RegionValid(nullptr, left) && b.JoinRegion(left, 1) && !b.owners[6] &&
          b.JoinRegion(left, 3) && b.owners[6] == b.current && b.current->GetArea() == 33 &&
          b.current->GetPlotCount() == 1 && !b.RegionValid(&center, left), "closed event only");
    f.yields.plots[7].impassable = true;
    check(!b.RegionValid(nullptr, center), "impassable");
    f.yields.plots[7].impassable = false;
    f.yields.plots[7].terrain = 1;
    check(!b.RegionValid(&left, center), "water");
    f.yields.plots[7].terrain = 0;
    b.analysis.points = {{2, 1}};
    auto* line = b.container.AddChokepoint();
    line->Initialize(line->id, {2, 0}, {3, 2});
    check(b.RegionValid(&left, center) && line->GetFront() == b.current->id &&
          b.current->GetLink(0) == line->id, "entry creates reciprocal links");
    check(!b.RegionValid(&center, b.finder->normal({3, 1})), "cannot exit across line");
    b.Uninitialize();
    check(!b.finder && !b.current && !b.initialized && !b.analysis.initialized, "release finder");
}

void calculate() {
    Fixture f(5, 3, true);
    auto& b = f.b;
    b.Initialize();
    for (int i = 0; i < 15; ++i) f.yields.plots[i].terrain = (i < 5 || i >= 10);
    b.analyze_whole_map = [](GameCore::Map::MapAnalysis& a) {
        a.lines = {{{2, 0}, {3, 2}}};
        a.points = {{2, 1}};
    };
    b.Calculate();
    auto* line = b.container.GetChokepoint(0);
    check(b.container.GetCount() == 2 && b.container.Get(0)->GetPlotCount() == 3 &&
          b.container.Get(1)->GetPlotCount() == 2 && b.owners[7] == b.container.Get(0) &&
          line->NumRegions() == 2 && line->GetBack() == b.container.Get(1)->id &&
          b.container.Get(1)->IsChokepoint(b.container, {2, 1}) &&
          b.finder->path.grid.wrap_x, "no seam traversal, two sides and restored wrap");
    f.yields.plots[8].impassable = true;
    b.Recalculate();
    check(!b.owners[8] && !b.owners[0] && b.container.GetCount() == 2 &&
          b.container.Get(0)->links.empty() && b.container.GetChokepoint(0)->NumRegions() == 1,
          "retain one-sided point but remove region links");
    b.analyze_whole_map = [](GameCore::Map::MapAnalysis& a) { a.points.clear(); a.lines.clear(); };
    f.yields.plots[8].impassable = false;
    b.Recalculate();
    check(b.container.GetCount() == 1 && b.container.Get(0)->plots == 5, "land connected again");
}

void marks() {
    Fixture f(5, 3, true);
    auto& b = f.b;
    using S = GameCore::Map::Region::RegionSplitter;
    S s(b);
    check(s.marks.size() == 15 && s.queue.size() == 15 && s.CountMark(s.scratch, S::blank) == 15 &&
          s.CountMark(s.work, S::blank) == 15 && s.ToHexFromGrid({0, 2}) == PlotCoord{-1, 2} &&
          s.ToHexFromGrid({0, -3}) == PlotCoord{2, -3},
          "grid allocation and axial conversion");
    f.build.tiles[7].area = 44;
    f.yields.plots[7].impassable = true;
    f.yields.plots[0].terrain = 1;
    f.yields.plots[1].impassable = true;
    check(s.MarkPassableAreaTiles(33, s.marks, 8) == 12 && s.marks[7].mMark == S::blank &&
          s.MarkPassableAreaTiles_Padded(33, s.work, 9) == 15 && s.work[7].mMark == 9,
          "padded pass includes occupied area and enclosed land");
    f.yields.plots[7].terrain = 1;
    check(s.MarkPassableAreaTiles_Padded(33, s.work, 10) == 14, "no water padding");
    PlotCoord hex;
    check(s.FindMark(hex, s.marks, 8) && hex == PlotCoord{2, 0} &&
          !s.FindMark(hex, s.marks, 7) && s.CountMark(s.marks, 8) == 12 &&
          s.CountMark(s.marks, 264) == 0, "row-major mark scans");
    s.CopyMarkGrid(s.work, s.marks);
    check(std::ranges::equal(s.work, s.marks, {}, &S::MarkData::mMark, &S::MarkData::mMark), "copy mark grid");
    for (int i : {0, 1, 2}) f.yields.plots[i].continent = 73;
    check(s.MarkContinentTiles(73, s.marks, 3) == 1 && s.marks[2].mMark == 3,
          "only passable continent land");
    std::array<Int, 3> types{73, 90, 73};
    check(s.MarkContinentListTiles(s.work, types) == 6 && s.work[0].mMark == 2 &&
          s.work[1].mMark == 2 && s.work[2].mMark == 2, "every listed match counts including duplicates");

    s.SetFloodfillSeedLocation(0, {0, 0}, s.scratch, 0);
    check(s.queue[0] == PlotCoord{0, 0} && s.scratch[0].mMark == 0, "queue seed and mark");
    check(s.ExecuteFloodfill(s.scratch, 1, S::blank) == 15 &&
          s.queue[1] == PlotCoord{0, 1} && s.queue[2] == PlotCoord{-1, 0} &&
          s.queue[3] == PlotCoord{1, 0} && s.CountMark(s.scratch, 0) == 15,
          "wrapped breadth-first traversal retains unwrapped seed coordinates");
    s.scratch[0] = S::blank;
    check(s.AppendFloodfillSeedLocationsFromMarkBoundary(0, 0, S::blank, s.scratch, 7) == 4 &&
          s.queue[0] == PlotCoord{1, 0} && s.queue[1] == PlotCoord{4, 0},
          "seed boundaries in plot order");
    s.work.SetAll(S::ground);
    std::array<S::ContinentData, 2> data;
    check(!data[0].seed.i && !data[0].seed.j && !data[0].seed.k, "seed defaults to origin");
    data[1].seed = HEXVec_i(2, 0);
    data[1].count = 7;
    auto copied = data[1];
    auto moved = std::move(copied);
    check(moved.count == 7 && moved.seed.i == 2 && moved.seed.k == -2 && copied.seed.k == -2,
          "seed transfer copies cube coordinates");
    s.FloodfillFromSingularPoints(s.work, data);
    check(data[0].count + data[1].count == 15 && s.work[1].mMark == 0 && s.work[2].mMark == 1,
          "earlier seed wins ties");
}

void split() {
    Fixture f(9, 3);
    auto& b = f.b;
    GameCore::Map::Region::RegionSplitter s(b);
    GameCore::Map::Region::RegionSplitter::Markings output;
    std::array<Int, 4> types{71, 72, 73, 74};
    s.marks[0] = s.marks[10] = s.marks[11] = 4;
    s.BuildContinentFromMark(output, types, s.marks, 4);
    check(output.size() == 1 && output[0].NumPlots == 3 && int(output[0].ContinentType) == 71 &&
          output[0].Centroid == PlotCoord{1, 0} && f.writes.back() == std::pair{11, 71},
          "grid centroid and ordered writes");
    s.BuildContinentFromArea(output, 2, types);
    check(output.size() == 1, "no empty continent");
    for (Int i = 0; i < 27; ++i) f.build.tiles[i].area = i / 9 == 1 ? 33 : 22;
    s.BuildContinentFromArea(output, 22, types);
    check(output.size() == 2 && output[1].NumPlots == 18 && b.continent(26) == 72,
          "single area assignment");
    s.SplitAreaIntoContinents(output, 22, 2, 0, types);
    check(output.size() == 3 && output[2].NumPlots == 18, "disconnected fallback");
    for (auto& p : f.yields.plots) p.continent = -1;
    output.clear();
    s.SplitAreaIntoContinents(output, 33, 0, 0, types);
    check(output.empty(), "no splits");
    s.SplitAreaIntoContinents(output, 33, 2, 2, types);
    check(output.size() == 1 && output[0].NumPlots == 9, "duplicate last seed ends narrow split");
    for (auto& p : f.yields.plots) p.continent = -1;
    f.yields.plots[0].continent = 71;
    f.yields.plots[8].continent = 72;
    std::array<GameCore::Map::Region::AreaContinentPair, 3> islands;
    check(!islands[0].hiCentroid.k && !islands[0].hiCentroid.i, "area centroid starts at origin");
    for (unsigned i = 0; i < islands.size(); ++i) {
        islands[i].iArea = i + 1;
        islands[i].eContinent = GameCore::ContinentTypes(4);
        islands[i].hiCentroid = HEXVec_i(std::array{4, 7, 9}[i], 0);
        islands[i].nPlots = 9;
    }
    auto island = std::move(islands[1]);
    check(island.iArea == 2 && island.nPlots == 9 && island.hiCentroid.k == -7 &&
          int(island.eContinent) == 4, "area transfer preserves all fields");
    output.clear();
    for (int i = 0; i < 2; ++i) {
        GameCore::Map::Region::ContinentMarking mark;
        check(mark.Centroid == PlotCoord::Default() && !mark.NumPlots, "empty mark");
        mark.Centroid.set(i * 8, 0);
        mark.NumPlots = 1;
        mark.ContinentType = GameCore::ContinentTypes(71 + i);
        output.push_back(std::move(mark));
    }
    check(output[1].Centroid.x == 8 && output[1].NumPlots == 1, "mark transfer");
    s.AssignAreasToContinents(islands, output);
    check(int(islands[0].eContinent) == 71 && int(islands[1].eContinent) == 72 && int(islands[2].eContinent) == -1,
          "centroid assignment with earlier continent tie");
    f.yields.plots[1].terrain = f.yields.plots[2].terrain = 1;
    f.cities.plots[2].landmass = 42;
    f.cities.landmass_sizes[42] = 2;
    f.yields.plots[6].impassable = true;
    s.FillRemainingLandTiles(types);
    check(b.continent(1) == -1 && b.continent(2) == 71 && b.continent(6) == 72 &&
          b.continent(8) == 72, "final fill reaches lakes and impassable land");
}

void continents() {
    AreaSplits a(1, 15, 50), b(2, 10, 50);
    check(a.splits == 1 && a < b && !(b < a), "sort by largest quotient first");
    a.splits = 2;
    check(b < a, "split updates weight");
    GameCore::Map::Region::RegionSplitter::ContinentData small, large;
    small.count = 2;
    large.count = 3;
    check(GameCore::Map::Region::RegionSplitter::SmallerContinent(small, large) &&
          !GameCore::Map::Region::RegionSplitter::SmallerContinent(large, large), "strict size order");
    Fixture equal(6, 1);
    equal.b.areas = {{7, 2, false}, {8, 2, false}, {9, 2, false}};
    for (Int i = 0; i < 6; ++i) equal.build.tiles[i].area = 7 + i / 2;
    check(equal.b.BuildContinents(2, 1, std::array{12, 13}) == 2 &&
          equal.b.continent(0) == 12 && equal.b.continent(2) == 13 &&
          equal.b.continent(4) == 13, "equal-size order and trimming");
    Fixture f(9, 5);
    auto& builder = f.b;
    std::array<Int, 4> types{54, 31, 11, 55};
    builder.areas = {{10, 9, true}};
    check(builder.BuildContinents(1, 0, types) == 0 && f.writes.empty(), "no land");
    for (Int i = 0; i < 45; ++i) {
        f.build.tiles[i].area = i < 9 ? 10 : i < 36 ? 33 : 44;
        if (i < 9) f.yields.plots[i].terrain = 1;
    }
    builder.areas = {{10, 9, true}, {33, 27, false}, {44, 9, false}};
    check(builder.BuildContinents(0, 0, types) == 0 && f.writes.empty(), "trim to zero");
    check(builder.BuildContinents(1, 9, types) == 1 && f.writes.size() == 36 &&
          f.writes.front() == std::pair{9, 54} && f.writes.back() == std::pair{44, 54},
          "threshold and remaining island");
    f.writes.clear();
    for (auto& tile : f.yields.plots) tile.continent = -1;
    check(builder.BuildContinents(2, 9, types) == 2 && f.writes.size() == 36 &&
          builder.continent(9) != builder.continent(17) && builder.continent(0) == -1,
          "two separate marks across broad area");
    f.writes.clear();
    for (auto& tile : f.yields.plots) tile.continent = -1;
    check(builder.BuildContinents(1, 27, types) == 1 &&
          builder.continent(9) != builder.continent(17), "fallback starts with zero allocations");
}

void terrain_binding() {
    Fixture f(9, 5);
    GameCore::Map::Instance world{f.map, f.land};
    auto& terrain = world.GetTerrainBuilder();
    auto& b = world.GetRegionBuilder();
    for (Int i = 0; i < 9; ++i) {
        f.build.tiles[i].area = 10;
        f.yields.plots[i].terrain = 1;
    }
    b.areas = {{10, 9, true}, {33, 36, false}};
    b.Initialize();
    b.Bind(terrain);
    terrain.land_plots = 36;
    check(terrain.areas.GetCountOfSize(1, false) == 2 &&
          terrain.areas.GetCountOfSize(1, true) == 1, "terrain receives ordered area sizes");
    terrain.AnalyzeChokepoints();
    check(b.container.GetCount() == 1 && b.container.Get(0)->plots == 36 &&
          !b.owners[0] && b.owners[9], "terrain delegates region analysis");
    const std::array<Int, 1> types{54};
    terrain.StampContinents(1, types);
    for (Int i = 9; i < 45; ++i) {
        check(f.yields.plots[i].continent == 54 && f.cities.plots[i].continent == 54,
              "region splitter writes both plot views");
    }
    auto* continent = world.GetContinentInUse(GameCore::ContinentTypes{54});
    check(b.continent(0) == -1 && continent && continent->boundaries.west == 0 &&
          continent->boundaries.east == 8 && continent->boundaries.south == 1 &&
          continent->boundaries.north == 4, "land-only continent bounds");
    Fixture another(9, 5);
    try {
        another.b.Bind(terrain);
        check(false, "unrelated terrain state");
    } catch (const std::invalid_argument&) {}
}

void archive() {
    std::cin.exceptions(std::ios::failbit | std::ios::badbit);
    Fixture f(106, 66);
    auto& b = f.b;
    std::vector<Id> expected(f.map.GetPlotCount());
    for (Id i = 0; i < expected.size(); ++i) {
        bool water;
        std::cin >> f.build.tiles[i].area >> f.cities.plots[i].landmass >> water
                 >> f.yields.plots[i].impassable >> expected[i];
        f.yields.plots[i].terrain = water;
    }
    b.Initialize();
    std::vector<GameCore::Map::Region::Chokepoint> saved(254);
    for (Id i = 0; i < saved.size(); ++i) {
        auto& point = saved[i];
        auto& start = point.endpoints.emplace_back();
        Id length;
        std::cin >> point.id >> start.x >> start.y;
        auto& end = point.endpoints.emplace_back();
        std::cin >> end.x >> end.y >> length;
        point.points.resize(length);
        for (auto& p : point.points) std::cin >> p.x >> p.y;
        std::cin >> length;
        point.regions.resize(length);
        for (auto& id : point.regions) std::cin >> id;
    }
    // Check a fresh analysis before introducing any archived endpoints.
    GameCore::Map::MapAnalysis fresh;
    fresh.Initialize();
    fresh.graph_log_available = true;
    fresh.AnalyzeWholeMap(&b);
    check(fresh.lines.size() == 192 && fresh.lines.front().start == saved[115].GetStart() &&
          fresh.lines.front().end == saved[115].GetEnd(), "fresh pass starts at slot 115");
    for (const auto& line : fresh.lines)
        check(std::ranges::any_of(saved, [&](const GameCore::Map::Region::Chokepoint& point) {
            return point.GetStart() == line.start && point.GetEnd() == line.end;
        }), "fresh line absent from archive");

    // Infer an earlier analysis and supply only its prefix of ordered endpoints.
    for (Id i = 0; i < 115; ++i)
        b.analysis.lines.emplace_back(saved[i].GetStart(), saved[i].GetEnd());
    b.analysis.graph_log_available = true;
    b.Calculate();
    check(b.container.GetCount() == 131 && b.analysis.lines.size() == saved.size(),
          "archived region and line counts");
    for (Id i = 0; i < saved.size(); ++i) {
        auto* p = b.container.GetChokepoint(i);
        check(p && p->GetID() == saved[i].id && p->endpoints == saved[i].endpoints,
              "archived ordered endpoints and slot IDs");
        check(p->points == saved[i].points, "archived ordered interiors");
        check(p->regions == saved[i].regions, "archived chokepoint links");
    }
    for (Id i = 0; i < expected.size(); ++i)
        check((b.owners[i] ? b.owners[i]->id : none) == expected[i], "archived plot owner");
    for (Id i = 0; i < b.container.GetCount(); ++i) {
        Id id, area, count;
        Int plots;
        bool choke;
        std::cin >> id >> plots >> area >> choke >> count;
        std::vector<Id> links(count);
        for (auto& link : links) std::cin >> link;
        auto* r = b.container.Get(i);
        check(r && r->id == id && r->plots == plots && r->area == area &&
              r->chokepoint == choke, "archived region fields");
        check(r->links == links, "archived region links");
    }
    std::cout << "Inferred initial state with 115 supplied lines. Matched 139 generated lines, "
                 "254 interiors and links, 131 regions and 6996 plot owners.\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archive();
        return 0;
    }
    records();
    lines();
    cells();
    graph();
    metric();
    triangulation();
    marking();
    path();
    calculate();
    marks();
    split();
    continents();
    terrain_binding();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
