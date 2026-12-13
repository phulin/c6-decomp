#include "c6/regions.hpp"
#include "c6/terrain.hpp"

#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace c6;
using namespace c6::regions;
namespace init = c6::initialization;
namespace py = c6::plot_yield;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void records() {
    Instance r;
    check(r.GetPlotCount() == 0 && r.GetArea() == none && !r.chokepoint &&
          r.links.capacity() >= 4 && r.continent == -1, "new instance");
    r.ChangePlotCount(-3);
    r.SetArea(0x80000001u);
    r.JoinTo(9);
    r.JoinTo(4);
    r.JoinTo(9);
    r.Initialize(55);
    r.Uninitialize();
    check(r.GetID() == 55 && r.GetArea() == 0x80000001u && r.GetPlotCount() == -3 &&
          r.links.size() == 2 && r.GetLink(1) == 4, "initialize only writes ID");
    r.links = {3, 9, 4, 9, 7};
    r.BreakLinkTo(9);
    r.BreakLinkTo(42);
    check(r.links == std::vector<Id>{3, 4, 7}, "erase every matching link in order");

    Map map(5, 3, false, false);
    Container pool(map);
    const auto& read = pool;
    pool.Initialize();
    check(&read.map == &map && pool.instances.entries.capacity() >= 16 &&
          !read.GetCount() && !pool.Get(-1), "reserve and empty");
    auto* a = pool.Add();
    auto* b = pool.Add();
    a->ChangePlotCount(2);
    b->ChangePlotCount(1);
    check(a->id == 0x10000 && b->id == 0x20001 && pool.Get(1) == b && read.Get(0) == a &&
          pool.GetCount() == 2 && pool.GetCountOfSize(2, false) == 1 &&
          pool.GetCountOfSize(2, true) == 1, "sequential IDs and inclusive counts");
    pool.Remove(0);
    pool.Remove(0);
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
    Chokepoint p;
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
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter {
    void Send(movement::Event) override {}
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
    Int PurchaseCost(Id, religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, religion::FaithItem, Int) override {}
    void Notify(Int, religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(religion::CityReligion&, Int, Int) override {}
    void ReportReligion(const religion::CityReligion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const religion::CityReligion&, const religion::CityReligion&, Int, bool) const override {
        return 0;
    }
    init::Configuration config;
    Processor processor;
    Random gameplay{true}, map_rng;
    Map map;
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules yields{map, defs};
    builder::World build{cities, yields};
    wonders::World land{build};
    Builder b{land};
    std::vector<std::pair<Int, Int>> writes{};

    Fixture(int width, int height, bool wrap = false) : map(width, height, wrap, false) {
        cities.plots.resize(map.GetPlotCount());
        defs.terrains.resize(2);
        defs.terrains[1].water = true;
        for (auto& tile : build.tiles) tile.area = 33;
        for (auto& p : yields.plots) p.terrain = 0;
        b.set_continent_type = [&](const Map::Plot& p, Int type) {
            writes.emplace_back(p.index, type);
            yields.plots.at(p.index).continent = type;
        };
        b.analyze_whole_map = [](Analysis& a) { a.lines.clear(); a.points.clear(); };
    }
};

void path() {
    Analysis a;
    a.Initialize();
    a.points = {{2, 0}};
    a.lines = {{{1, 0}, {3, 0}}};
    check(a.initialized && a.GetChokePoints().size() == 1 &&
          a.GetChokePointLines()[0].start == PlotCoord{1, 0}, "analysis access");
    a.Uninitialize();
    check(!a.initialized && a.points.empty() && a.lines.empty(), "clear analysis");
    check(Analysis::orientation({0, 0}, {2, 0}, {1, 1}) == 2 &&
          Analysis::orientation({0, 0}, {2, 0}, {1, -1}) == 1 &&
          Analysis::orientation({0, 0}, {2, 0}, {3, 0}) == 0 &&
          Analysis::onSegment({1, 0}, {0, 0}, {2, 0}) &&
          !Analysis::onSegment({0, 0}, {0, 0}, {2, 0}) &&
          Analysis::intersects({0, 0}, {2, 0}, {1, -1}, {1, 1}) &&
          !Analysis::intersects({0, 0}, {2, 0}, {2, 0}, {2, 2}), "strict intersections");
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
    b.analyze_whole_map = [](Analysis& a) {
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
    b.analyze_whole_map = [](Analysis& a) { a.points.clear(); a.lines.clear(); };
    f.yields.plots[8].impassable = false;
    b.Recalculate();
    check(b.container.GetCount() == 1 && b.container.Get(0)->plots == 5, "land connected again");
}

void marks() {
    Fixture f(5, 3, true);
    auto& b = f.b;
    using S = RegionSplitter;
    S s(b);
    check(s.marks.size() == 15 && s.queue.size() == 15 && s.scratch == s.work &&
          s.work == S::Grid(15, S::blank) && s.ToHexFromGrid({0, 2}) == PlotCoord{-1, 2},
          "grid allocation and axial conversion");
    f.build.tiles[7].area = 44;
    f.yields.plots[7].impassable = true;
    f.yields.plots[0].terrain = 1;
    f.yields.plots[1].impassable = true;
    check(s.MarkPassableAreaTiles(33, s.marks, 8) == 12 && s.marks[7] == S::blank &&
          s.MarkPassableAreaTiles_Padded(33, s.work, 9) == 15 && s.work[7] == 9,
          "padded pass includes occupied area and enclosed land");
    f.yields.plots[7].terrain = 1;
    check(s.MarkPassableAreaTiles_Padded(33, s.work, 10) == 14, "no water padding");
    PlotCoord hex;
    check(s.FindMark(hex, s.marks, 8) && hex == PlotCoord{2, 0} &&
          !s.FindMark(hex, s.marks, 7) && s.CountMark(s.marks, 8) == 12 &&
          s.CountMark(s.marks, 264) == 0, "row-major mark scans");
    s.CopyMarkGrid(s.work, s.marks);
    check(s.work == s.marks, "copy mark grid");
    for (int i : {0, 1, 2}) f.yields.plots[i].continent = 73;
    check(s.MarkContinentTiles(73, s.marks, 3) == 1 && s.marks[2] == 3,
          "only passable continent land");
    std::array<Int, 3> types{73, 90, 73};
    check(s.MarkContinentListTiles(s.work, types) == 6 && s.work[0] == 2 &&
          s.work[1] == 2 && s.work[2] == 2, "every listed match counts including duplicates");

    s.SetFloodfillSeedLocation(0, {0, 0}, s.scratch, 0);
    check(s.queue[0] == PlotCoord{0, 0} && s.scratch[0] == 0, "queue seed and mark");
    check(s.ExecuteFloodfill(s.scratch, 1, S::blank) == 15 &&
          s.queue[1] == PlotCoord{0, 1} && s.queue[2] == PlotCoord{-1, 0} &&
          s.queue[3] == PlotCoord{1, 0} && s.CountMark(s.scratch, 0) == 15,
          "wrapped breadth-first traversal retains unwrapped seed coordinates");
    s.scratch[0] = S::blank;
    check(s.AppendFloodfillSeedLocationsFromMarkBoundary(0, 0, S::blank, s.scratch, 7) == 4 &&
          s.queue[0] == PlotCoord{1, 0} && s.queue[1] == PlotCoord{4, 0},
          "seed boundaries in plot order");
    s.work.assign(15, S::ground);
    std::array<S::ContinentData, 2> data{{{0, {0, 0}}, {0, {2, 0}}}};
    s.FloodfillFromSingularPoints(s.work, data);
    check(data[0].count + data[1].count == 15 && s.work[1] == 0 && s.work[2] == 1,
          "earlier seed wins ties");
}

void split() {
    Fixture f(9, 3);
    auto& b = f.b;
    RegionSplitter s(b);
    RegionSplitter::Markings output;
    std::array<Int, 4> types{71, 72, 73, 74};
    s.marks[0] = s.marks[10] = s.marks[11] = 4;
    s.BuildContinentFromMark(output, types, s.marks, 4);
    check(output.size() == 1 && output[0].count == 3 && output[0].type == 71 &&
          output[0].center == PlotCoord{1, 0} && f.writes.back() == std::pair{11, 71},
          "grid centroid and ordered writes");
    s.BuildContinentFromArea(output, 2, types);
    check(output.size() == 1, "no empty continent");
    for (Int i = 0; i < 27; ++i) f.build.tiles[i].area = i / 9 == 1 ? 33 : 22;
    s.BuildContinentFromArea(output, 22, types);
    check(output.size() == 2 && output[1].count == 18 && b.continent(26) == 72,
          "single area assignment");
    s.SplitAreaIntoContinents(output, 22, 2, 0, types);
    check(output.size() == 3 && output[2].count == 18, "disconnected fallback");
    for (auto& p : f.yields.plots) p.continent = -1;
    output.clear();
    s.SplitAreaIntoContinents(output, 33, 0, 0, types);
    check(output.empty(), "no splits");
    s.SplitAreaIntoContinents(output, 33, 2, 2, types);
    check(output.size() == 1 && output[0].count == 9, "duplicate last seed ends narrow split");
    for (auto& p : f.yields.plots) p.continent = -1;
    f.yields.plots[0].continent = 71;
    f.yields.plots[8].continent = 72;
    std::array<AreaContinentPair, 3> islands{{{1, 4, {4, 0}}, {2, 4, {7, 0}}, {3, 5, {9, 0}}}};
    s.AssignAreasToContinents(islands, {{{0, 0}, 1, 71}, {{8, 0}, 1, 72}});
    check(islands[0].type == 71 && islands[1].type == 72 && islands[2].type == -1,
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
    AreaSplits c(3, 12, 0);
    check(&Median(a, b, c) == &b && &Median(c, a, b) == &b &&
          &Median(a, b, b) == &b, "median candidate");
    std::array order{a, b, c};
    check(Partition(order, order[1]) == 1 && order.front().area == 3 &&
          order.back().area == 1, "split records around copied pivot");
    check(RegionSplitter::SmallerContinent({2, {}}, {3, {}}) &&
          !RegionSplitter::SmallerContinent({4, {}}, {4, {}}), "strict size order");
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
    visibility::Manager sight{f.game};
    harvest::World harvest{f.build, sight};
    terrain::Builder terrain{harvest, f.land};
    auto& b = f.b;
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
    auto* continent = terrain.GetContinentInUse(54);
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
        std::cin >> f.build.tiles[i].area >> water >> f.yields.plots[i].impassable >> expected[i];
        f.yields.plots[i].terrain = water;
    }
    b.Initialize();
    std::vector<Id> ids;
    b.analyze_whole_map = [&](Analysis& a) {
        for (int i = 0; i < 254; ++i) {
            auto& line = a.lines.emplace_back();
            Id id, length;
            std::cin >> id >> line.start.x >> line.start.y >> line.end.x >> line.end.y >> length;
            Chokepoint point;
            point.Initialize(id, line.start, line.end);
            check(point.points.size() == length, "archived point count");
            for (auto p : point.points) {
                PlotCoord expected;
                std::cin >> expected.x >> expected.y;
                check(p == expected, "archived interior");
                a.points.push_back(p);
            }
            ids.push_back(id);
        }
    };
    b.Calculate();
    for (Id i = 0; i < ids.size(); ++i)
        check(b.container.GetChokepoint(i)->GetID() == ids[i], "archived slot ID");
    int matched = 0;
    for (Id i = 0; i < expected.size(); ++i)
        matched += (b.owners[i] ? b.owners[i]->id : none) == expected[i];
    std::cout << "254 ordered chokepoint interiors matched. Ownership diagnostic produced "
              << b.container.GetCount() << " regions (archive 131), " << matched << '/'
              << expected.size() << " plot IDs matched. Analysis points inferred.\n";
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archive();
        return 0;
    }
    records();
    lines();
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
