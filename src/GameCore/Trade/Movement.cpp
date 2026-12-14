#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

#include <algorithm>
#include <limits>

namespace Simulation::Trade {
namespace {

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + b);
}
Int whole(Int value) {
    return static_cast<Int>(static_cast<std::uint32_t>(value) << 8);
}

const GameCore::City::Trade* city_at(const GameCore::Trade::Manager& game, PlotCoord p) {
    const auto it = std::ranges::find(game.cities, game.map.GetPlotIndex(p), &GameCore::City::Trade::plot);
    return it != game.cities.end() ? &*it : nullptr;
}

struct Release {
    GameCore::Trade::MovementPathFinder* finder;
    ~Release() { finder->ReleaseLock(); }
};

} // namespace

}

namespace GameCore::Trade {

// Linux XP2 RVA 0x26aeba0
MovementPathFinder::MovementPathFinder() = default;

// The pool supplies the grid and installs the trade delegates.
MovementPathFinder::MovementPathFinder(Simulation::Movement::Grid grid) : MovementPathFinder() {
    Simulation::Movement::InitializationParameters parameters;
    parameters.grid = grid;
    parameters.delegates = Simulation::Movement::BindCallbacks(*this);
    Initialize(parameters);
}

// Linux XP2 RVA 0x26aec00
void MovementPathFinder::Initialize(const Simulation::Movement::InitializationParameters& parameters) {
    search.InitializeInstance(parameters);
}

// Linux XP2 RVA 0x26aec10
void MovementPathFinder::Uninitialize() { search.UninitializeInstance(); }

} // namespace GameCore::Trade

namespace GameCore::Player {

// Linux XP2 RVA 0x2b95e80
Simulation::Trade::Int Trade::GetRouteRange(Simulation::Trade::Int base) const { return Simulation::Trade::add(base, extra_range); }

// Linux XP2 RVA 0x2b95ea0
void Trade::ChangeExtraRouteRange(Simulation::Trade::Int delta) {
    if (!delta) return;
    extra_range = Simulation::Trade::add(extra_range, delta);
    if (range_changed) range_changed();
}

// Linux XP2 RVA 0x2b95f40
Simulation::Trade::Int Trade::GetLandRangeRefuel(Simulation::Trade::Int base) const { return Simulation::Trade::add(base, extra_land); }

// Linux XP2 RVA 0x2b95f60
void Trade::ChangeExtraLandRangeRefuel(Simulation::Trade::Int delta) {
    if (!delta) return;
    extra_land = Simulation::Trade::add(extra_land, delta);
    if (range_changed) range_changed();
}

// Linux XP2 RVA 0x2b95fc0
Simulation::Trade::Int Trade::GetWaterRangeRefuel(Simulation::Trade::Int base) const { return Simulation::Trade::add(base, extra_water); }

// Linux XP2 RVA 0x2b95fe0
void Trade::ChangeExtraWaterRangeRefuel(Simulation::Trade::Int delta) {
    if (!delta) return;
    extra_water = Simulation::Trade::add(extra_water, delta);
    if (range_changed) range_changed();
}

// Linux XP2 RVA 0x2c0d680
bool Trade::IsForbidLandRouteDomestic() const { return forbid_domestic_land > 0; }

// Linux XP2 RVA 0x2c0d690
bool Trade::IsForbidLandRouteInternational() const { return forbid_international_land > 0; }

} // namespace GameCore::Player

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c084d0
Simulation::Trade::Int Manager::GetTraderUnitType() const { return trader_type.value_or(-1); }

// Linux XP2 RVA 0x2c084a0
bool Manager::IsWaterRouteAllowed(Simulation::Trade::Int owner) const {
    const auto& player = players.at(owner);
    const auto type = GetTraderUnitType();
    if (player.embark_rules) return player.embark_rules->CanEmbark(owner, type);
    return player.embarkable_units.contains(type);
}

// Linux XP2 RVA 0x2c08510
bool Manager::IsLandRouteAllowed(Simulation::Trade::Int owner, Simulation::PlotCoord destination) const {
    const auto* plot = Tile(destination);
    if (owner == -1 || !plot) return false;
    const auto& player = players.at(owner);
    return plot->owner == owner ? !player.IsForbidLandRouteDomestic()
                               : !player.IsForbidLandRouteInternational();
}

// Linux XP2 RVA 0x2c08580
Simulation::Trade::Int Manager::GetLandTileRange(Simulation::Trade::Int owner) const {
    return players.at(owner).GetLandRangeRefuel(land_refuel);
}

// Linux XP2 RVA 0x2c085a0
Simulation::Trade::Int Manager::GetWaterTileRange(Simulation::Trade::Int owner) const {
    return players.at(owner).GetWaterRangeRefuel(water_refuel);
}

} // namespace GameCore::Trade

namespace Simulation::Trade {

// Linux XP2 RVA 0x2c10d20
Int TradePathCacheData::GetBestRoute() const { return best_road; }

// Linux XP2 RVA 0x2c10d30
const std::set<Int>& TradePathCacheData::GetPlayerVisibility() const { return *revealed; }

// Linux XP2 RVA 0x2c10d40
Int TradePathCacheData::GetOwner() const { return owner; }

// Linux XP2 RVA 0x2c10d50
bool TradePathCacheData::GetOwnerIsMajor() const { return major; }

// Linux XP2 RVA 0x2c10d60
bool TradePathCacheData::IsWaterRouteAllowed() const { return water; }

// Linux XP2 RVA 0x2c10da0
bool TradePathCacheData::IsLandRouteAllowed() const { return land; }

}

namespace GameCore::Trade {

const Simulation::Trade::Plot* Manager::Tile(Simulation::PlotCoord location) const {
    static const Simulation::Trade::Plot plain{};
    if (!map.IsPlot(location)) return nullptr;
    const auto it = plots.find(map.GetPlotIndex(location));
    return it == plots.end() ? &plain : &it->second;
}

// Linux XP2 RVA 0x2c10b00
bool Movement::IsOnlyWaterPlot(const Simulation::Trade::Plot* plot) {
    if (!plot) return false;
    if (plot->domains) return (*plot->domains & 5u) == 1;
    return plot->water && !plot->multiple_domains;
}

// Linux XP2 RVA 0x2c10b60
bool Movement::IsOnlyLandPlot(const Simulation::Trade::Plot* plot) {
    if (!plot) return false;
    if (plot->domains) return (*plot->domains & 5u) == 4;
    return !plot->water && !plot->multiple_domains;
}

// Linux XP2 RVA 0x2c10aa0
bool Movement::IsHardDomainTransition(const Simulation::Trade::Plot* from, const Simulation::Trade::Plot* to) {
    return from && to && ((IsOnlyLandPlot(from) && IsOnlyWaterPlot(to)) ||
                          (IsOnlyWaterPlot(from) && IsOnlyLandPlot(to)));
}

// Linux XP2 RVA 0x2c0ff00
void MovementPathFinder::PathInitialize() {
    cache = {};
    cache.owner = owner;
    const auto& player = game->players.at(cache.GetOwner());
    cache.revealed = &player.revealed;
    cache.human = player.human;
    cache.water = game->IsWaterRouteAllowed(owner);
    cache.land = game->IsLandRouteAllowed(owner, search.path.destination);
    cache.major = player.major;
    cache.range = cache.land ? player.GetRouteRange(game->base_range) : 3;
    cache.land_refuel = cache.land ? player.GetLandRangeRefuel(game->land_refuel) : 3;
    cache.water_refuel = player.GetWaterRangeRefuel(game->water_refuel);
    cache.best_road = game->best_road;
    for (Simulation::Trade::Int other = 0; other < 64; ++other)
        cache.war[other] = other != owner && player.war.contains(other);
}

// Linux XP2 RVA 0x2c100d0
void MovementPathFinder::PathUninitialize() {}

// Linux XP2 RVA 0x2c0f8c0
bool MovementPathFinder::PathDest(Simulation::PlotCoord p) const { return p == search.path.destination; }

// Linux XP2 RVA 0x2c0f900
bool MovementPathFinder::PathDestValid(Simulation::PlotCoord) const { return true; }

// Linux XP2 RVA 0x2c100e0
Simulation::Trade::Int MovementPathFinder::PathNodeExtraChildrenCount(const Simulation::Trade::Node& node) const {
    const auto* plot = game->Tile(node.location());
    return plot && plot->portal ? static_cast<Simulation::Trade::Int>(plot->portal->size()) : 0;
}

// Linux XP2 RVA 0x2c10110
bool MovementPathFinder::PathNodeGetExtraChildren(const Simulation::Trade::Node& node, Simulation::Trade::Int index, Simulation::PlotCoord& exit) const {
    const auto* plot = game->Tile(node.location());
    if (!plot || !plot->portal || static_cast<unsigned>(index) >= plot->portal->size()) return false;
    exit = (*plot->portal)[index];
    return true;
}

// Linux XP2 RVA 0x2c10740
void MovementPathFinder::CalculateMovementPoints(const Simulation::Trade::Node* parent, const Simulation::Trade::Node* child) {
    if (parent == cache.parent && child == cache.child) return;
    Simulation::Trade::Int remaining = parent ? parent->remaining_q8 : Simulation::Trade::whole(cache.range);
    Simulation::Trade::Int refuel = 0;
    if (parent && remaining >= 0 && child) {
        const auto* from = game->Tile(parent->location());
        const auto* to = game->Tile(child->location());
        if (Movement::IsHardDomainTransition(from, to) ||
            (!cache.IsLandRouteAllowed() && Movement::IsOnlyLandPlot(to))) {
            remaining = std::min(remaining, Simulation::Trade::whole(1));
        }
        // Refueling uses the district we leave, including non-center districts.
        if (from && from->trade_embark && from->district_city != Simulation::Trade::no_city) {
            const auto it = std::ranges::find(game->cities, from->district_city, &GameCore::City::Trade::key);
            if (it != game->cities.end()) {
                const auto center = game->map.GetPlotXY(it->plot);
                if (it->HasActiveTradingPost(cache.owner, *game) || center == search.path.origin) {
                    if (Movement::IsOnlyLandPlot(to)) refuel = cache.land_refuel;
                    else if (Movement::IsOnlyWaterPlot(to)) refuel = cache.water_refuel;
                    else refuel = std::max(cache.land_refuel, cache.water_refuel);
                } else if (center == search.path.destination) {
                    refuel = cache.destination_refuel;
                }
            }
        }
    }
    cache.parent = parent;
    cache.child = child;
    cache.refueled = refuel > 0;
    if (cache.refueled) remaining = Simulation::Trade::whole(refuel);
    cache.remaining_q8 = child ? Simulation::Trade::add(remaining, -256) : -256;
}

// Linux XP2 RVA 0x2c0fe60
bool MovementPathFinder::PathAdd(Simulation::Trade::Node* parent, Simulation::Trade::Node& child, Simulation::Trade::Int event) {
    if (event == 5) return true;
    if (parent && parent->location() == search.path.origin) parent->remaining_q8 = Simulation::Trade::whole(cache.range);
    CalculateMovementPoints(parent, &child);
    child.remaining_q8 = cache.remaining_q8;
    return true;
}

// Linux XP2 RVA 0x2c0fb10
bool MovementPathFinder::PathValid(Simulation::Trade::Node* parent, Simulation::Trade::Node& child) {
    const Simulation::PlotCoord p = child.location();
    const auto& plot = *game->Tile(p);
    auto& flags = child.cache;
    flags.visible = true;
    flags.mountain = plot.mountain;
    flags.impassable = plot.impassable && !flags.mountain;
    flags.water = plot.water;
    flags.revealed = cache.GetPlayerVisibility().contains(game->map.GetPlotIndex(p));
    flags.foreign_city = flags.enemy_city = false;
    if (const auto* city = Simulation::Trade::city_at(*game, p); city && city->key.owner != -1 && city->key.owner != cache.GetOwner()) {
        flags.enemy_city = cache.war.at(city->key.owner);
        flags.foreign_city = !flags.enemy_city;
    }
    flags.enemy_unit = flags.enemy_obstructs = false;
    // XP2 branches past the danger flag when either coordinate matches.
    flags.feature_blocks = plot.danger > 0 && p.x != search.path.destination.x && p.y != search.path.destination.y;
    if (!parent) return true;
    if (flags.impassable || flags.enemy_city || flags.feature_blocks) return false;
    if (flags.mountain && !plot.portal) return false;
    if (!flags.revealed && cache.GetOwnerIsMajor()) return false;
    if (!cache.IsWaterRouteAllowed() && Movement::IsOnlyWaterPlot(&plot)) return false;
    const auto* from = game->Tile(parent->location());
    if (Movement::IsHardDomainTransition(from, &plot) && !from->trade_embark && !plot.trade_embark)
        return false;
    CalculateMovementPoints(parent, &child);
    return cache.remaining_q8 >= 0;
}

// Linux XP2 RVA 0x2c0f910
Simulation::Trade::Int MovementPathFinder::PathCost(Simulation::Trade::Node& parent, Simulation::Trade::Node& child) {
    const auto* from = game->Tile(parent.location());
    const auto* to = game->Tile(child.location());
    CalculateMovementPoints(&parent, &child);
    Simulation::Trade::Int cost = 100;
    if (!cache.refueled && Movement::IsHardDomainTransition(from, to)) cost += 10000;
    const bool both = to->domains ? (*to->domains & 5u) == 5 : to->multiple_domains;
    if (both || (to->mountain && to->portal) || Simulation::Trade::city_at(*game, child.location())) return Simulation::Trade::whole(cost);
    if (to->road != -1) {
        cost += cache.GetBestRoute() != -1 && cache.GetBestRoute() == to->road ? 10 : 50;
    } else if (to->water) {
        cost += 50;
    } else if (to->movement_cost > 0) {
        if (to->movement_cost == std::numeric_limits<Simulation::Trade::Int>::max()) return Simulation::Trade::whole(to->movement_cost);
        cost = Simulation::Trade::add(cost, static_cast<Simulation::Trade::Int>(static_cast<std::uint32_t>(to->movement_cost) * 100));
    }
    return Simulation::Trade::whole(cost);
}

// Linux XP2 RVA 0x2a50920
bool MovementPathFinder::TryLock() {
    std::lock_guard lock(guard);
    const auto current = std::this_thread::get_id();
    if (depth && current != holder) return false;
    holder = current;
    ++depth;
    return true;
}

// Linux XP2 RVA 0x2a50930
void MovementPathFinder::ReleaseLock() {
    std::lock_guard lock(guard);
    if (!--depth) holder = {};
}

// Linux XP2 RVA 0x2c10190
void Movement::Initialize(const std::function<std::uint32_t(std::uint32_t, std::uint32_t)>& option) {
    if (const auto count = option(0xfbb4e6a9, 0xe09781a7)) SetMaxPathFinders(count);
}

// Linux XP2 RVA 0x2c101d0
void Movement::SetMaxPathFinders(std::uint32_t count) { maximum = std::max(1u, count); }

// Linux XP2 RVA 0x2c10230
std::uint32_t Movement::GetMaxPathFinders() const { return maximum; }

// Linux XP2 RVA 0x2c0f450
void Movement::Initialize(const GameCore::Map::IInstance& world) {
    map = &world;
    if (finders.size() > maximum) finders.resize(maximum);
    const Simulation::Movement::Grid grid{world.GetGridWidth(), world.GetGridHeight(), world.IsWrapX(), world.IsWrapY()};
    for (auto it = finders.begin(); it != finders.end();) {
        auto& search = (*it)->search;
        if (search.GetWidth() != grid.width || search.GetHeight() != grid.height) {
            it = finders.erase(it);
        } else {
            search.SetWrap(grid.wrap_x, grid.wrap_y);
            search.ForceReset();
            ++it;
        }
    }
    // The heuristic delegate is explicitly null at 0x2c0f649.
    while (finders.size() < maximum) finders.push_back(std::make_unique<MovementPathFinder>(grid));
}

// Linux XP2 RVA 0x2c101e0
void Movement::Uninitialize() {
    while (!finders.empty()) finders.pop_back();
}

// Linux XP2 RVA 0x2c10240
MovementPathFinder* Movement::AcquirePathFinder() {
    if (finders.empty()) return nullptr;
    for (;;) {
        for (auto& finder : finders) if (finder->TryLock()) return finder.get();
        std::this_thread::yield();
    }
}

// Linux XP2 RVA 0x2bfd3a0
Movement& Movement::Edit(const Manager& game) { return game.movement; }

// Linux XP2 RVA 0x2bf9580
PathfinderCachingJob::PathfinderCachingJob(Manager& owner) : game(owner) {}

// Linux XP2 RVA 0x2c04f20
PathfinderCachingJob::PathfinderCachingJob(const PathfinderCachingJob&) = default;

Movement& Manager::PathFinders() const {
    auto& movement = Movement::Edit(*this);
    if (movement.map != &map || movement.finders.size() != movement.GetMaxPathFinders())
        movement.Initialize(map);
    return movement;
}

// Linux XP2 RVA 0x2c106c0
bool Movement::GeneratePath(MovementPathFinder& finder, const Manager& game, Simulation::Trade::Int owner,
                            Simulation::PlotCoord from, Simulation::PlotCoord to, std::uint32_t flags, Simulation::Trade::Nodes* result) {
    finder.owner = owner;
    finder.game = &game;
    const bool success = finder.search.GenerateInstancePath(nullptr, from, to, flags, false);
    if (result) {
        GameCore::Pathfinder::ResultNodeArray copy;
        copy.CopyPath(finder.search.last_node);
        result->clear();
        for (const auto& node : copy.path) result->push_back(node.GetLocation());
    }
    return success;
}

// Linux XP2 RVA 0x2c10690
bool Movement::TestPath(MovementPathFinder* finder, const Manager& game, Simulation::Trade::Int owner,
                        Simulation::PlotCoord from, Simulation::PlotCoord to, std::uint32_t flags, Simulation::Trade::Nodes* result) {
    return finder && GeneratePath(*finder, game, owner, from, to, flags, result);
}

// Linux XP2 RVA 0x2c10620
bool Movement::TestPath(const Manager& game, Simulation::Trade::Int owner, Simulation::PlotCoord from, Simulation::PlotCoord to,
                        std::uint32_t flags, Simulation::Trade::Nodes* result) {
    auto* finder = AcquirePathFinder();
    if (!finder) return false;
    Simulation::Trade::Release release{finder};
    return TestPath(finder, game, owner, from, to, flags, result);
}

// Linux XP2 RVA 0x2bf9620
void PathfinderCachingJob::Initialize(Work& entries, Claims& status) {
    work = &entries;
    claims = &status;
}

// Linux XP2 RVA 0x2bf96e0
void PathfinderCachingJob::Execute(MovementPathFinder* finder, WorkEntry& entry) {
    if (!finder) return;
    if (!Movement::Edit(game).TestPath(finder, game, entry.owner, entry.from, entry.to, 0, &result))
        return;
    if (entry.edge) entry.edge->AddNewPathFromCacheResult(game.map, result);
}

// Linux XP2 RVA 0x2bf9630
void PathfinderCachingJob::Execute() {
    auto* finder = Movement::Edit(game).AcquirePathFinder();
    if (!finder) return;
    Simulation::Trade::Release release{finder};
    for (std::size_t i = 0; i < claims->size(); ++i) {
        long expected = 0;
        if (std::atomic_ref(claims->at(i)).compare_exchange_strong(expected, 1L))
            Execute(finder, work->at(i));
    }
}

// Linux XP2 RVA 0x2bfc610
void Graph::SubmitJob(Simulation::Trade::JobSet& jobs, PathfinderCachingJob& job) {
    jobs.submitted.push_back(&job);
}

// Linux XP2 RVA 0x2bfc660
void Graph::RunJobs(Simulation::Trade::JobSet& jobs) {
    for (auto* job : jobs.submitted)
        jobs.running.push_back(std::async(std::launch::async, [job] { job->Execute(); }));
    jobs.submitted.clear();
}

// Linux XP2 RVA 0x2bfc670
void Graph::WaitForJobs(Simulation::Trade::JobSet& jobs) {
    for (auto& task : jobs.running) task.get();
    jobs.running.clear();
}

// Linux XP2 RVA 0x2bfb180
void Graph::UpdatePaths(Manager& game, Simulation::Trade::CityID from, Simulation::Trade::Int owner) {
    if (owner == -1) return;
    const auto origin = std::ranges::find(game.cities, from, &GameCore::City::Trade::key);
    if (origin == game.cities.end()) return;
    auto& movement = game.PathFinders();
    const auto maximum = movement.GetMaxPathFinders();
    PathfinderCachingJob::Work work;
    PathfinderCachingJob::Claims claims;
    PathfinderCachingJob caller{game};
    caller.Initialize(work, claims);
    for (const auto& target : game.cities) {
        const auto player = game.players.find(target.key.owner);
        if (player == game.players.end() || !player->second.alive || target.key == from) continue;
        auto* edge = EditEdge(from, target.key);
        if (!edge) edge = AddEdge(from, target.key);
        if (!edge || edge->active) continue;
        PathfinderCachingJob::WorkEntry entry{owner, game.map.GetPlotXY(origin->plot),
                                             game.map.GetPlotXY(target.plot), edge};
        if (maximum == 1) {
            if (auto* finder = movement.AcquirePathFinder()) {
                Simulation::Trade::Release release{finder};
                caller.Execute(finder, entry);
            }
        } else {
            work.push_back(entry);
        }
    }
    if (work.empty()) return;
    if (work.size() == 1) {
        // At 0x2bfb4c6 an empty claims vector skips both Execute and ReleaseLock.
        // Only the larger batch branch sizes claims.
        auto* finder = movement.AcquirePathFinder();
        if (finder && !claims.empty()) {
            Simulation::Trade::Release release{finder};
            caller.Execute();
        }
        return;
    }
    claims.resize(work.size());
    const auto count = std::min<std::size_t>(work.size(), maximum) - 1;
    std::vector<PathfinderCachingJob> workers(count, PathfinderCachingJob{game});
    for (auto& worker : workers) worker.Initialize(work, claims);
    // Own the async futures in this scope so a throwing host callback joins
    // all workers before their borrowed claims and path entries are destroyed.
    Simulation::Trade::JobSet batch;
    if (jobs) std::swap(batch, *jobs);
    for (auto& worker : workers) SubmitJob(batch, worker);
    RunJobs(batch);
    caller.Execute();
    WaitForJobs(batch);
    if (jobs) std::swap(batch, *jobs);
}

// Linux XP2 RVA 0x2bfbaf0
void Graph::AddPathToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Simulation::Trade::Path& path) { AddPath(from, to, path); }

// Linux XP2 RVA 0x2bfbbe0
const Simulation::Trade::Path* Graph::GetPathToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const { return GetPath(from, to); }

// Linux XP2 RVA 0x2c08eb0
const Simulation::Trade::Path* Manager::GetExistingPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return graph.GetPathToCity(from, to);
}

// Linux XP2 RVA 0x2c061c0
bool Manager::HasExistingPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    return GetExistingPath(from, to) != nullptr;
}

// Linux XP2 RVA 0x2c0c150
bool Manager::HasNewPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const {
    const auto origin = std::ranges::find(cities, from, &GameCore::City::Trade::key);
    const auto destination = std::ranges::find(cities, to, &GameCore::City::Trade::key);
    if (origin == cities.end() || destination == cities.end()) return false;
    return PathFinders().TestPath(*this, from.owner, map.GetPlotXY(origin->plot),
                                  map.GetPlotXY(destination->plot), 0, nullptr);
}

// Linux XP2 RVA 0x2c06210
bool Manager::FindNewPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Path& path) const {
    path.clear();
    const auto origin = std::ranges::find(cities, from, &GameCore::City::Trade::key);
    const auto destination = std::ranges::find(cities, to, &GameCore::City::Trade::key);
    if (origin == cities.end() || destination == cities.end()) return false;
    if (const auto* reverse = graph.GetPathToCity(to, from)) {
        path.assign(reverse->rbegin(), reverse->rend());
        return true;
    }
    Simulation::Trade::Nodes nodes;
    if (!PathFinders().TestPath(*this, from.owner, map.GetPlotXY(origin->plot),
                                map.GetPlotXY(destination->plot), 0, &nodes)) return false;
    for (auto it = nodes.rbegin(); it != nodes.rend(); ++it) {
        if (map.IsPlot(*it)) path.push_back(map.GetPlotIndex(*it));
    }
    return true;
}

// XP2 pending 0x26677e0
GameCore::Trade::Movement & Movement::GetInstance() {
    /* XP2 assembly
    0x26677e0: mov    rax,QWORD PTR [rip+0x14a4229]        # 3b0ba10 <GameCore::Trade::Movement::ms_kInstance-0xfae60>
    0x26677e7: ret
    */
    ::xp2::unimplemented(0x26677e0);
}

// XP2 pending 0x2c0f420
void Movement::Construct() {
    /* XP2 assembly
    0x2c0f420: xorps  xmm0,xmm0
    0x2c0f423: movups XMMWORD PTR [rdi+0x10],xmm0
    0x2c0f427: movups XMMWORD PTR [rdi],xmm0
    0x2c0f42a: mov    DWORD PTR [rdi+0x20],0x1
    0x2c0f431: ret
    */
    ::xp2::unimplemented(0x2c0f420);
}

// XP2 pending 0x2c0f440
void Movement::Destruct() {
    /* XP2 assembly
    0x2c0f440: add    rdi,0x8
    0x2c0f444: jmp    1ee6f70 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Trade::MovementPathFinder, std::__1::default_delete<GameCore::Trade::MovementPathFinder> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Trade::MovementPathFinder, std::__1::default_delete<GameCore::Trade::MovementPathFinder> > > >::~__vector_base()@plt>
    */
    ::xp2::unimplemented(0x2c0f440);
}

// XP2 pending 0x2c10730
int Movement::PathHeuristic(int iFromX, int iFromY, int iToX, int iToY, GameCore::FixedPoint cost) {
    /* XP2 assembly
    0x2c10730: push   rax
    0x2c10731: mov    rdi,QWORD PTR [rdi]
    0x2c10734: call   1eb8a80 <GameCore::Map::IInstance::GetPlotDistance(int, int, int, int) const@plt>
    0x2c10739: imul   eax,eax,0x64
    0x2c1073c: pop    rcx
    0x2c1073d: ret
    */
    ::xp2::unimplemented(0x2c10730);
}

// XP2 pending 0x26aebd0
// XP2 pending 0x26aebe0
void MovementPathFinder::Destruct() {
    /* XP2 assembly
    0x26aebd0: jmp    1f1f200 <GameCore::Pathfinder::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x26aebe0: push   rbx
    0x26aebe1: mov    rbx,rdi
    0x26aebe4: call   1eb4c20 <GameCore::Trade::MovementPathFinder::~MovementPathFinder()@plt>
    0x26aebe9: mov    rdi,rbx
    0x26aebec: pop    rbx
    0x26aebed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x26aebd0);
}

// XP2 pending 0x2bf95d0
// XP2 pending 0x2bf9600
void PathfinderCachingJob::Destruct() {
    /* XP2 assembly
    0x2bf95d0: push   rbx
    0x2bf95d1: mov    rbx,rdi
    0x2bf95d4: mov    rax,QWORD PTR [rip+0xf1a3fd]        # 3b139d8 <vtable for GameCore::Trade::PathfinderCachingJob+0x2f858>
    0x2bf95db: add    rax,0x10
    0x2bf95df: mov    QWORD PTR [rbx],rax
    0x2bf95e2: lea    rdi,[rbx+0x38]
    0x2bf95e6: call   1f3c790 <Types::Vector<GameCore::Pathfinder::ResultNode, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2bf95eb: mov    rdi,rbx
    0x2bf95ee: pop    rbx
    0x2bf95ef: jmp    1e147b0 <Platform::Job::~Job()@plt>
    */
    /* XP2 assembly
    0x2bf9600: push   rbx
    0x2bf9601: mov    rbx,rdi
    0x2bf9604: call   1e01c20 <GameCore::Trade::PathfinderCachingJob::~PathfinderCachingJob()@plt>
    0x2bf9609: mov    rdi,rbx
    0x2bf960c: pop    rbx
    0x2bf960d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bf95d0);
}

// XP2 pending 0x2bfdc20
void PathfinderCachingJob::WorkEntry::Construct() {
    /* XP2 assembly
    0x2bfdc20: push   rbx
    0x2bfdc21: mov    rbx,rdi
    0x2bfdc24: lea    rdi,[rbx+0x4]
    0x2bfdc28: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2bfdc2d: add    rbx,0xc
    0x2bfdc31: mov    rdi,rbx
    0x2bfdc34: pop    rbx
    0x2bfdc35: jmp    1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    */
    ::xp2::unimplemented(0x2bfdc20);
}

// XP2 pending 0x2c04c10
void PathfinderCachingJob::WorkEntry::Construct(const PathfinderCachingJob::WorkEntry &) {
    /* XP2 assembly
    0x2c04c10: push   r14
    0x2c04c12: push   rbx
    0x2c04c13: push   rax
    0x2c04c14: mov    rbx,rsi
    0x2c04c17: mov    r14,rdi
    0x2c04c1a: mov    eax,DWORD PTR [rbx]
    0x2c04c1c: mov    DWORD PTR [r14],eax
    0x2c04c1f: lea    rdi,[r14+0x4]
    0x2c04c23: lea    rsi,[rbx+0x4]
    0x2c04c27: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04c2c: lea    rdi,[r14+0xc]
    0x2c04c30: lea    rsi,[rbx+0xc]
    0x2c04c34: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04c39: mov    rax,QWORD PTR [rbx+0x18]
    0x2c04c3d: mov    QWORD PTR [r14+0x18],rax
    0x2c04c41: add    rsp,0x8
    0x2c04c45: pop    rbx
    0x2c04c46: pop    r14
    0x2c04c48: ret
    */
    ::xp2::unimplemented(0x2c04c10);
}

// XP2 pending 0x2c04cd0
void PathfinderCachingJob::WorkEntry::Construct(PathfinderCachingJob::WorkEntry &&) {
    /* XP2 assembly
    0x2c04cd0: push   r14
    0x2c04cd2: push   rbx
    0x2c04cd3: push   rax
    0x2c04cd4: mov    rbx,rsi
    0x2c04cd7: mov    r14,rdi
    0x2c04cda: mov    eax,DWORD PTR [rbx]
    0x2c04cdc: mov    DWORD PTR [r14],eax
    0x2c04cdf: lea    rdi,[r14+0x4]
    0x2c04ce3: lea    rsi,[rbx+0x4]
    0x2c04ce7: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04cec: lea    rdi,[r14+0xc]
    0x2c04cf0: lea    rsi,[rbx+0xc]
    0x2c04cf4: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c04cf9: mov    rax,QWORD PTR [rbx+0x18]
    0x2c04cfd: mov    QWORD PTR [r14+0x18],rax
    0x2c04d01: add    rsp,0x8
    0x2c04d05: pop    rbx
    0x2c04d06: pop    r14
    0x2c04d08: ret
    */
    ::xp2::unimplemented(0x2c04cd0);
}

} // namespace GameCore::Trade
