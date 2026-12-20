#include "GameCore/Player/Trade.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"
#include "GameCore/Game/Initialization.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation::Trade;
using Simulation::PlotCoord;
constexpr CityID home{0, 7}, mid{0, 10}, far{1, 7}, last{1, 8};
constexpr PlotCoord start{0, 0}, end{4, 0};

void check(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{8, 1, false, false};
    GameCore::Trade::Manager game{map};
    GameCore::Player::Trade& p = game.players[0];
    GameCore::Player::Trade& q = game.players[1];
    Fixture() {
        game.cities = {{home, 0}, {mid, 2}, {far, 4}, {last, 7}};
        game.base_range = 4;
        game.land_refuel = 4;
        game.water_refuel = 6;
        p.revealed = q.revealed = {0, 1, 2, 3, 4, 5, 6, 7};
        p.met.insert(1);
        p.capacity = 2;
        p.units.push_back({{0, 17}, 0});
        for (auto& city : game.cities) {
            city.m_vbConstructedTradingPosts.resize(2);
            auto& tile = game.plots[city.plot];
            tile.owner = city.key.owner;
            tile.trade_embark = true;
            tile.district_city = city.key;
        }
    }
    GameCore::Trade::MovementPathFinder& prepare() {
        auto& finder = *game.PathFinders().finders.front();
        finder.owner = 0;
        finder.game = &game;
        finder.search.path.origin = start;
        finder.search.path.destination = end;
        finder.PathInitialize();
        return finder;
    }
};

void finder_lifecycle() {
    GameCore::Trade::MovementPathFinder finder;
    check(finder.owner == -1 && !finder.game && !finder.search.GetLastNode() &&
          !finder.depth && !finder.search.GetInfo(), "unbound trade finder");
    Simulation::Movement::InitializationParameters init;
    init.grid = {3, 2, true, false};
    init.data = &finder;
    init.delegates.is_path_dest = [&](PlotCoord p, const void* data, auto&) {
        return data == &finder && p == PlotCoord{2, 1};
    };
    finder.Initialize(init);
    auto& search = finder.search;
    check(search.GetWidth() == 3 && search.GetHeight() == 2 && search.IsWrapX() &&
          !search.IsWrapY() && search.IsPathDest({2, 1}) && !search.IsPathDest({0, 1}) &&
          !search.heuristic && search.normal({2, 1}).location() == PlotCoord{2, 1},
          "single-layer initialization forwards grid, delegate and context");
    search.last_node = &search.normal({2, 1});
    finder.Uninitialize();
    check(!search.GetLastNode(), "released single-layer state");
}

void ranges() {
    Fixture f;
    auto& g = f.game;
    auto& p = f.p;
    std::vector<Int> updates;
    p.range_changed = [&] { updates.push_back(p.extra_range + p.extra_land + p.extra_water); };
    p.ChangeExtraRouteRange(1);
    p.ChangeExtraLandRangeRefuel(-2);
    p.ChangeExtraWaterRangeRefuel(3);
    p.ChangeExtraRouteRange(0);
    p.ChangeExtraWaterRangeRefuel(0);
    p.ChangeExtraLandRangeRefuel(0);
    check(updates == std::vector<Int>{1, -1, 2}, "range signal sees the changed value");
    check(p.GetRouteRange(4) == 5 && p.GetLandRangeRefuel(4) == 2 && p.GetWaterRangeRefuel(6) == 9 &&
          g.GetLandTileRange(0) == 2 && g.GetWaterTileRange(0) == 9, "three independent range values");
    check(p.GetRouteRange(std::numeric_limits<Int>::max()) == std::numeric_limits<Int>::min(),
          "signed range wraps");
    check(g.GetTraderUnitType() == -1 && !g.IsWaterRouteAllowed(0), "missing trader definition");
    g.trader_type = 32;
    p.embarkable_units.insert(32);
    check(g.GetTraderUnitType() == 32 && g.IsWaterRouteAllowed(0) && !g.IsWaterRouteAllowed(1),
          "embarkation uses trader definition and owner");
    p.forbid_domestic_land = 2;
    p.forbid_international_land = -1;
    check(p.IsForbidLandRouteDomestic() && !p.IsForbidLandRouteInternational() &&
          !g.IsLandRouteAllowed(0, start) && g.IsLandRouteAllowed(0, end) &&
          !g.IsLandRouteAllowed(-1, start) && !g.IsLandRouteAllowed(0, {-1, 0}), "land restrictions");
    p.war = {0, 1, 63};
    p.human = true;
    g.best_road = 9;
    auto& finder = f.prepare();
    auto& cache = finder.cache;
    check(cache.GetOwner() == 0 && cache.GetOwnerIsMajor() && cache.human &&
          cache.IsLandRouteAllowed() && cache.IsWaterRouteAllowed() && cache.GetBestRoute() == 9 &&
          !cache.visibility && cache.revealed == &p.revealed && cache.war[1] && cache.war[63] && !cache.war[0] &&
          cache.range == 5 && cache.land_refuel == 2 && cache.water_refuel == 9, "snapshot and visibility");
    p.forbid_international_land = 1;
    finder.PathInitialize();
    check(!cache.land && cache.range == 3 && cache.land_refuel == 3 && cache.water_refuel == 9 &&
          cache.destination_refuel == 3 && !cache.parent && !cache.child && cache.remaining_q8 == -256,
          "forbidden land range fallback");
    check(finder.PathDest(end) && !finder.PathDest({4, 1}) && !finder.PathDest(start) &&
          finder.PathDestValid({-1, -1}), "exact destination and permissive preflight");
    finder.PathUninitialize();
    check(cache.range == 3, "uninitialize preserves scratch");
}

void domains() {
    Plot land, sea, both;
    sea.water = true;
    both.domains = 5;
    check(GameCore::Trade::Movement::IsOnlyLandPlot(&land) && GameCore::Trade::Movement::IsOnlyWaterPlot(&sea) &&
          !GameCore::Trade::Movement::IsOnlyWaterPlot(nullptr) && !GameCore::Trade::Movement::IsOnlyLandPlot(nullptr) &&
          GameCore::Trade::Movement::IsHardDomainTransition(&land, &sea) && GameCore::Trade::Movement::IsHardDomainTransition(&sea, &land) &&
          !GameCore::Trade::Movement::IsHardDomainTransition(nullptr, &sea) && !GameCore::Trade::Movement::IsHardDomainTransition(&both, &sea),
          "domain transition is symmetric");
    sea.domains = 4;
    land.domains = 1;
    check(GameCore::Trade::Movement::IsOnlyLandPlot(&sea) && GameCore::Trade::Movement::IsOnlyWaterPlot(&land) &&
          !GameCore::Trade::Movement::IsOnlyWaterPlot(&both) && !GameCore::Trade::Movement::IsOnlyLandPlot(&both), "district domains override terrain");

    Fixture f;
    auto& finder = f.prepare();
    auto& cache = finder.cache;
    Node a{0, 0}, b{1, 0}, c{2, 0}, d{3, 0};
    check(finder.PathAdd(nullptr, a, 0) && a.remaining_q8 == 3 * 256, "root pays one");
    check(finder.PathAdd(&a, b, 5) && !b.remaining_q8 && a.remaining_q8 == 3 * 256,
          "event five does not commit");
    check(finder.PathValid(&a, b) && finder.PathAdd(&a, b, 4) && b.remaining_q8 == 3 * 256 &&
          a.remaining_q8 == 4 * 256 && cache.refueled, "first departure restores origin");
    finder.CalculateMovementPoints(&b, &c);
    b.remaining_q8 = 0;
    finder.CalculateMovementPoints(&b, &c);
    check(cache.remaining_q8 == 512 && !cache.refueled, "identical node pair reuses prior calculation");
    finder.CalculateMovementPoints(&c, &d);
    check(cache.remaining_q8 == -256 && !cache.refueled, "empty intermediate city has no refill");
    f.game.cities[1].m_vbConstructedTradingPosts[0] = true;
    f.game.plots[3].water = true;
    finder.PathInitialize();
    finder.CalculateMovementPoints(&c, &d);
    check(cache.refueled && cache.remaining_q8 == 5 * 256, "departure from a post with zero remaining");
    f.game.plots[3].domains = 5;
    finder.PathInitialize();
    finder.CalculateMovementPoints(&c, &d);
    check(cache.remaining_q8 == 5 * 256, "dual-domain exit selects larger range");
    Node destination{4, 0};
    finder.CalculateMovementPoints(&destination, &d);
    check(cache.remaining_q8 == 512 && cache.refueled, "destination fallback when leaving its district");
    finder.CalculateMovementPoints(&b, nullptr);
    check(cache.remaining_q8 == -256 && !cache.refueled, "missing child");
    f.game.plots[3].domains = 4;
    f.p.forbid_international_land = 1;
    finder.PathInitialize();
    b.remaining_q8 = 512;
    finder.CalculateMovementPoints(&b, &d);
    check(cache.remaining_q8 == 0, "land restriction caps the budget before spending one");
}

void legality_and_cost() {
    Fixture f;
    auto& g = f.game;
    auto& finder = f.prepare();
    Node a{1, 0}, b{3, 0}, c{4, 0};
    a.remaining_q8 = 512;
    auto& plot = g.plots[3];
    plot.impassable = true;
    check(finder.PathValid(nullptr, b) && !finder.PathValid(&a, b) && b.cache.impassable,
          "root records terrain without rejecting");
    plot.mountain = true;
    check(!finder.PathValid(&a, b) && !b.cache.impassable && b.cache.mountain, "mountain needs portal");
    plot.portal = Nodes{{7, 0}, {5, 0}};
    PlotCoord exit{};
    check(finder.PathValid(&a, b) && finder.PathCost(a, b) == 100 * 256 &&
          finder.PathNodeExtraChildrenCount(b) == 2 && finder.PathNodeGetExtraChildren(b, 1, exit) &&
          exit == PlotCoord{5, 0} && !finder.PathNodeGetExtraChildren(b, 2, exit) &&
          !finder.PathNodeExtraChildrenCount(a) && !finder.PathNodeGetExtraChildren(a, 0, exit),
          "portal exits in definition order");
    plot = {};
    plot.danger = 2;
    check(finder.PathValid(&a, b), "shared destination row exempts danger");
    finder.search.path.destination = {5, 1};
    check(!finder.PathValid(&a, b) && b.cache.feature_blocks, "danger off both axes");
    finder.search.path.destination = {3, 1};
    check(finder.PathValid(&a, b), "shared destination column exempts danger");
    finder.search.path.destination = end;
    f.p.revealed.erase(3);
    check(!finder.PathValid(&a, b), "major cannot use unrevealed plot");
    f.p.major = false;
    finder.PathInitialize();
    check(finder.PathValid(&a, b) && finder.PathValid(&a, c) && c.cache.foreign_city, "minor and neutral city");
    f.p.war.insert(1);
    check(finder.PathValid(&a, c), "war snapshot lasts for search");
    finder.PathInitialize();
    check(!finder.PathValid(&a, c) && c.cache.enemy_city && !c.cache.foreign_city, "enemy city");
    plot.water = true;
    plot.trade_embark = true;
    check(!finder.PathValid(&a, b), "cannot embark trader");
    g.trader_type = 8;
    f.p.embarkable_units.insert(8);
    plot.trade_embark = false;
    finder.PathInitialize();
    check(!finder.PathValid(&a, b), "coast needs embark district");
    plot.trade_embark = true;
    check(finder.PathValid(&a, b) && finder.cache.remaining_q8 == 0 &&
          finder.PathCost(a, b) == 10150 * 256, "hard transition budget and cost");
    Node root{0, 0};
    check(finder.PathCost(root, b) == 150 * 256, "refuel avoids hard penalty");
    plot = {};
    plot.movement_cost = 2;
    check(finder.PathCost(a, b) == 300 * 256, "land movement cost");
    plot.movement_cost = std::numeric_limits<Int>::max();
    check(finder.PathCost(a, b) == -256, "INT_MAX converted to Q8");
    plot.road = 9;
    plot.pillaged = true;
    check(finder.PathCost(a, b) == 150 * 256, "ordinary route");
    g.best_road = 9;
    finder.PathInitialize();
    check(finder.PathCost(a, b) == 110 * 256, "route type check ignores pillage");
    plot.domains = 5;
    check(finder.PathCost(a, b) == 100 * 256 && finder.PathCost(a, c) == 100 * 256,
          "dual domain and city omit surcharges");
}

void pool_and_search() {
    Fixture f;
    auto& g = f.game;
    auto& m = GameCore::Trade::Movement::GetInstance(g);
    Fixture other;
    check(&m == &g.movement && &m != &GameCore::Trade::Movement::GetInstance(other.game) &&
          !m.map && m.finders.empty() && m.GetMaxPathFinders() == 1, "independent default movement pools");
    Nodes result{{9, 9}};
    check(!m.TestPath(g, 0, start, end, 0, &result) && !m.TestPath(nullptr, g, 0, start, end, 0, &result) &&
          result == Nodes{{9, 9}}, "missing finder returns before copy");
    m.SetMaxPathFinders(0);
    check(m.GetMaxPathFinders() == 1, "minimum one");
    m.Initialize([](auto key, auto option) {
        check(key == 0xfbb4e6a9u && option == 0xe09781a7u, "trade pool local option");
        return 2u;
    });
    m.Initialize([](auto, auto) { return 0u; });
    m.Initialize(f.map);
    auto* first = m.AcquirePathFinder();
    check(m.finders.size() == 2 && first == m.finders[0].get() && first->TryLock() &&
          first->depth == 2 && !first->search.heuristic, "recursive acquisition and null heuristic");
    auto second = std::async(std::launch::async, [&] {
        auto* other = m.AcquirePathFinder();
        other->ReleaseLock();
        return other;
    });
    check(second.get() == m.finders.back().get(), "busy finder skipped by other thread");
    first->ReleaseLock();
    check(m.GeneratePath(*first, g, 0, start, end, 9, &result) && first->search.path.flags == 9 &&
          result == Nodes{end, {3, 0}, {2, 0}, {1, 0}, start}, "destination-first search");
    check(m.TestPath(first, g, 0, start, start, 0, &result) && result == Nodes{start}, "singleton path");
    first->ReleaseLock();
    check(!m.TestPath(g, 0, start, {7, 0}, 0, &result) && result.empty() && !first->depth,
          "failed search copies last node and releases finder");
    g.cities[1].m_vbConstructedTradingPosts[0] = true;
    check(!m.TestPath(g, 0, start, {7, 0}, 0, nullptr), "post gives four more tiles");
    g.cities[2].m_vbConstructedTradingPosts[0] = true;
    check(m.TestPath(g, 0, start, {7, 0}, 0, nullptr), "chained posts reach destination");
    f.p.war.insert(1);
    check(!m.TestPath(g, 0, start, {7, 0}, 0, nullptr), "enemy blocks destination after cache reset");
    f.p.war.clear();
    g.plots[1].portal = Nodes{{7, 0}};
    check(m.TestPath(g, 0, start, {7, 0}, 0, &result) &&
          result == Nodes{{7, 0}, {1, 0}, start}, "portal child participates in path selection");
    Simulation::Map::LiveCityMap wrapped{8, 1, true, false};
    m.SetMaxPathFinders(1);
    check(m.PathHeuristic(0, 0, 7, 0, -1) == 700 && m.PathHeuristic(0, 0, 0, 0, 12) == 0,
          "trade heuristic uses map distance independent of cost");
    m.Initialize(wrapped);
    check(m.PathHeuristic(0, 0, 7, 0, 0) == 100 && m.PathHeuristic(7, 0, 0, 0, 900) == 100 &&
          !first->search.heuristic, "direct seam heuristic remains unbound after pool reuse");
    check(m.finders.size() == 1 && m.finders[0].get() == first && first->search.force_reset &&
          first->search.path.grid.wrap_x, "reused pool updates wrap and forces reset");
    Simulation::Map::LiveCityMap changed{8, 2, false, false};
    m.Initialize(changed);
    check(m.finders.front()->search.GetHeight() == 2 && !m.finders.front()->search.force_reset,
          "grid change rebuilds pool");
    m.Uninitialize();
    check(m.finders.empty(), "pool teardown");
}

void cache() {
    Fixture f;
    auto& g = f.game;
    Path path{77};
    check(!g.HasNewPath(no_city, far) && !g.FindNewPath(home, no_city, path) && path.empty(),
          "missing city clears caller storage");
    check(g.HasNewPath(home, far) && g.FindNewPath(home, far, path) && path == Path{0, 1, 2, 3, 4} &&
          !g.GetExistingPath(home, far), "uncached materialization keeps graph untouched");
    check(g.FindNewPath(home, home, path) && path == Path{0}, "direct search keeps one-node result");
    g.graph.AddPathToCity(last, home, {7, 6, 1, 0});
    check(g.HasExistingPath(last, home) && !g.HasExistingPath(home, last) &&
          g.graph.GetPathToCity(last, home) == g.GetExistingPath(last, home), "directed lookup");
    check(!g.HasNewPath(home, last) && !g.HasAnyPath(home, last) && g.FindNewPath(home, last, path) &&
          path == Path{0, 1, 6, 7}, "reverse reuse is confined to path materialization");
    f.p.rates.path_tile[1].raw = 256;
    check(g.CalculateOriginYieldFromPath(home, last, 1) == 1024 && !g.HasExistingPath(home, last),
          "preview can use reverse cache without creating an edge");
    check(!g.StartRoute(f.p.units.front(), home, last, -1) && !g.graph.GetEdge(home, last),
          "reverse reuse cannot bypass admission");
    check(g.StartRoute(f.p.units.front(), home, far, -1) && g.HasOutgoingRoute(home, far) &&
          *g.GetExistingPath(home, far) == Path{0, 1, 2, 3, 4}, "start route without supplied path");
}

void jobs() {
    Fixture f;
    auto& g = f.game;
    auto& m = g.PathFinders();
    g.graph.Initialize();
    auto* edge = g.graph.AddEdge(home, mid);
    using Job = GameCore::Trade::PathfinderCachingJob;
    Job::WorkEntry entry;
    check(entry.from == PlotCoord::Default() && entry.to == PlotCoord::Default(), "invalid work coordinates");
    entry.owner = 0;
    entry.from = start;
    entry.to = {2, 0};
    entry.edge = edge;
    Job::Work work;
    work.push_back(entry);
    entry.to = end;
    entry.edge = nullptr;
    work.push_back(std::move(entry));
    check(work[0].owner == 0 && work[0].from == start && work[0].to == PlotCoord{2, 0} &&
          work[0].edge == edge && work[1].to == end && !work[1].edge && entry.to == end,
          "copy and move preserve coordinates and borrow the edge");
    GameCore::Trade::PathfinderCachingJob::Claims claims{0, 1};
    GameCore::Trade::PathfinderCachingJob job{g};
    check(&GameCore::Trade::Movement::Edit(g) == &m && &job.game == &g && !job.work && !job.claims && job.result.empty(),
          "game movement pool and fresh job");
    {
        auto temporary = std::make_unique<Job>(g);
        temporary->Initialize(work, claims);
        temporary->result.push_back(end);
    }
    check(work.front().edge == edge && !claims.front(), "destroyed job leaves borrowed work untouched");
    job.Initialize(work, claims);
    check(job.work == &work && job.claims == &claims, "job borrows both lists");
    job.Execute(nullptr, work[0]);
    check(edge->path.empty(), "no finder");
    auto* finder = m.AcquirePathFinder();
    job.Execute(finder, work[1]);
    check(job.result.size() == 5 && edge->path.empty(), "missing edge still performs search");
    GameCore::Trade::PathfinderCachingJob copy(job);
    check(&copy.game == &g && copy.work == &work && copy.claims == &claims &&
          copy.result == job.result && copy.result.data() != job.result.data(),
          "job copies results and borrows the same claims");
    finder->ReleaseLock();
    job.Execute();
    check(edge->path == Path{0, 1, 2} && claims == GameCore::Trade::PathfinderCachingJob::Claims{1, 1} &&
          job.result.size() == 3 && !finder->depth, "unclaimed entries only");
    claims[0] = 0;
    f.p.revealed.erase(1);
    JobSet jobs;
    g.graph.SubmitJob(jobs, job);
    check(jobs.submitted.size() == 1 && !claims.front(), "submit defers work");
    g.graph.RunJobs(jobs);
    check(jobs.submitted.empty() && jobs.running.size() == 1, "spawn queued jobs");
    g.graph.WaitForJobs(jobs);
    check(jobs.running.empty() && claims.front() && edge->path == Path{0, 1, 2} &&
          job.result.empty() && !finder->depth, "failed worker preserves previous edge");

    m.SetMaxPathFinders(3);
    g.graph.UpdatePaths(g, home, 1);
    check(g.HasExistingPath(home, far) && !g.HasExistingPath(home, last) &&
          g.graph.next_id == 3 && g.graph.EditEdge(1)->destination.AsCityID() == far, "batch uses requested owner and city order");
    for (int i = 0; i < 10; ++i) g.graph.UpdatePaths(g, home, 0);
    check(g.graph.Validate() && g.GetExistingPath(home, mid) && g.GetExistingPath(home, far) &&
          !finder->depth && g.graph.jobs->running.empty() && g.graph.jobs->submitted.empty(),
          "parallel cache refreshes complete through the live pathfinder");
    f.q.alive = false;
    g.graph.UpdatePaths(g, home, 0);
    check(finder->depth == 1 && edge->path == Path{0, 1, 2},
          "one queued entry takes empty claims branch with retained lock");
    finder->ReleaseLock();
    edge->active = true;
    g.graph.UpdatePaths(g, home, 0);
    check(!finder->depth, "active-only work skips acquire");
    edge->active = false;
    m.SetMaxPathFinders(1);
    g.graph.UpdatePaths(g, home, 0);
    check(g.GetExistingPath(home, mid) && !finder->depth, "single finder processes inline");
}
} // namespace

int main() {
    try {
        finder_lifecycle();
        ranges();
        domains();
        legality_and_cost();
        pool_and_search();
        cache();
        jobs();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
