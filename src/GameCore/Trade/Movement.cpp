#include "GameCore/City/WorkerCityID.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Pathfinder/PathCache.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "PlayerState.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

#include <algorithm>
#include <atomic>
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
    return game.CityTradeAt(game.map.GetPlotIndex(p));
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

// Linux XP2 RVA 0x26aebd0
// Linux XP2 RVA 0x26aebe0
MovementPathFinder::~MovementPathFinder() = default;

// Linux XP2 RVA 0x2c0f420
Movement::Movement() = default;

// Linux XP2 RVA 0x2c0f440
Movement::~Movement() = default;

// Linux XP2 RVA 0x26677e0
Movement& Movement::GetInstance(const Manager& game) { return game.movement; }

// Linux XP2 RVA 0x2c10730
int Movement::PathHeuristic(int from_x, int from_y, int to_x, int to_y, GameCore::FixedPoint) {
    const auto distance = map->GetPlotDistance(from_x, from_y, to_x, to_y);
    return static_cast<int>(static_cast<std::uint32_t>(distance) * 100u);
}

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
Simulation::Trade::Int Manager::GetTraderUnitType() const {
    if (city_roster) {
        const auto hash = GameCore::Utilities::MakeHash("UNIT_TRADER");
        const auto* world = city_roster->grants.game.GetMap();
        if (world && GameCore::Context::Globals::GetMap() == world && GameCore::Context::Globals::GetDefinitions()) {
            const auto* unit = Definitions::GetUnitDefinitions().Find(hash);
            return unit ? static_cast<int>(unit->GetCollectionIndex()) : -1;
        }
        const auto& units = city_roster->grants.types;
        const auto it = std::ranges::find(units, hash, &Simulation::Initialization::UnitType::hash);
        if (it != units.end()) return static_cast<int>(it - units.begin());
    }
    return trader_type.value_or(-1);
}

// Linux XP2 RVA 0x2c084a0
bool Manager::IsWaterRouteAllowed(Simulation::Trade::Int owner) const {
    const auto& player = players.at(owner);
    const auto type = GetTraderUnitType();
    if (player.embark_rules) return player.embark_rules->CanEmbark(owner, type);
    return player.embarkable_units.contains(type);
}

// Linux XP2 RVA 0x2c08510
bool Manager::IsLandRouteAllowed(Simulation::Trade::Int owner, Simulation::PlotCoord destination) const {
    if (owner == -1 || !map.IsPlot(destination)) return false;
    const auto plot = PathPlot(destination);
    const auto& player = players.at(owner);
    return plot.owner == owner ? !player.IsForbidLandRouteDomestic()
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

namespace GameCore::Trade {

// Linux XP2 RVA 0x2c10d20
Simulation::Trade::Int TradePathCacheData::GetBestRoute() const { return best_road; }

// Linux XP2 RVA 0x2c10d30
const GameCore::Map::Player::Visibility::Instance& TradePathCacheData::GetPlayerVisibility() const { return *visibility; }

// Linux XP2 RVA 0x2c10d40
Simulation::Trade::Int TradePathCacheData::GetOwner() const { return owner; }

// Linux XP2 RVA 0x2c10d50
bool TradePathCacheData::GetOwnerIsMajor() const { return major; }

// Linux XP2 RVA 0x2c10d60
bool TradePathCacheData::IsWaterRouteAllowed() const { return water; }

// Linux XP2 RVA 0x2c10da0
bool TradePathCacheData::IsLandRouteAllowed() const { return land; }

const Simulation::Trade::Plot* Manager::Tile(Simulation::PlotCoord location) const {
    static const Simulation::Trade::Plot plain{};
    if (!map.IsPlot(location)) return nullptr;
    const auto it = plots.find(map.GetPlotIndex(location));
    return it == plots.end() ? &plain : &it->second;
}

void Manager::Bind(const GameCore::Game::GlobalParameters& rules) {
    base_range = rules.TRADE_ROUTE_BASE_RANGE();
    land_refuel = rules.TRADE_ROUTE_LAND_RANGE_REFUEL();
    water_refuel = rules.TRADE_ROUTE_WATER_RANGE_REFUEL();
    place_roads = rules.TRADE_ROUTE_PLACES_ROADS();
    base_duration = rules.TRADE_ROUTE_TURN_DURATION_BASE();
    efficiency.domains = rules.TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_MULTIPLE_DOMAINS();
    efficiency.portals = rules.TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_PORTAL_USE();
    efficiency.best_route = rules.TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_BEST_ROUTE_TILE();
    efficiency.water = rules.TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_SCORE_WATER_TILE();
    efficiency.max_ratio_q8 = FixedPoint(rules.TRADE_ROUTE_TRANSPORTATION_EFFICIENCY_MAX_RATIO()).GetRaw();
}

GameCore::Map::Route::Builder* Manager::RouteBuilder() const {
    if (!city_roster) return nullptr;
    if (auto* world = city_roster->grants.game.GetMap()) return world->GetRouteBuilder();
    return city_roster->terrain_builder ? city_roster->terrain_builder->world.routes : nullptr;
}

int Manager::BestRoad() const {
    const auto* routes = RouteBuilder();
    return routes ? routes->GetBestRoutePossibleInGame() : best_road;
}

// Path workers read the bound world without populating or mutating shared plot caches.
Simulation::Trade::Plot Manager::PathPlot(Simulation::PlotCoord location) const {
    const auto* source = Tile(location);
    if (!source) return {};
    auto result = *source;
    if (!city_roster) return result;
    const auto* world = city_roster->grants.game.GetMap();
    const auto* terrain = world ? &world->GetTerrainBuilder() : city_roster->terrain_builder;
    if (!terrain) return result;
    const auto index = map.GetPlotIndex(location);
    const auto& yields = terrain->world.build.yields;
    const auto& live = yields.plots.at(index);
    result.owner = live.GetOwner();
    result.water = live.IsWater(yields.defs);
    result.impassable = live.impassable;
    result.mountain = Simulation::Stats::IsMountain(live);
    Simulation::Movement::Plot movement{};
    if (live.terrain != -1) movement.terrain_cost = yields.defs.terrains.at(live.terrain).movement_cost;
    result.danger = 0;
    if (live.feature != -1) {
        const auto& feature = yields.defs.features.at(live.feature);
        movement.feature_change = feature.GetMovementChange();
        result.danger = feature.GetDangerValue();
    }
    if (static_cast<unsigned>(index) < city_roster->plots.size()) {
        const auto& attributes = city_roster->plots[index];
        result.domains = attributes.HasCityAttributes()
            ? std::optional<unsigned>{static_cast<unsigned>(attributes.valid_domains)} : std::nullopt;
        result.multiple_domains = attributes.HasCityAttributes() && attributes.AreAllDomainsValid(5);
    }
    result.district_city = Simulation::Trade::no_city;
    if (live.district && live.district->instance) {
        const auto& district = *live.district->instance;
        result.district_city = {district.GetOwner(yields), district.GetCityID()};
    }
    if (world && GameCore::Context::Globals::GetMap() == world && GameCore::Context::Globals::GetDefinitions()) {
        if (live.improvement != -1) {
            if (const auto* row = Definitions::GetImprovementDefinitions().At(live.improvement))
                movement.improvement_change = row->GetMovementChange();
        }
        const auto* district = live.district ? Definitions::GetDistrictDefinitions().At(live.GetDistrictType()) : nullptr;
        result.trade_embark = district && district->IsTradeEmbark();
    }
    result.movement_cost = movement.GetMovementCost(0);
    if (const auto* routes = terrain->world.routes) {
        const auto& road = routes->map.routes.at(index);
        result.road = road.GetRouteType();
        result.pillaged = road.IsRoutePillaged();
    }
    return result;
}

void Manager::ReportRoadConnections(int index) const {
    const auto* plot = map.GetPlot(index);
    if (!plot) return;
    if (auto* routes = RouteBuilder()) {
        if (!routes->map.routes.at(index).IsRoute()) return;
        const auto bits = routes->CalculateRouteConnectivity(plot, 0x3f);
        if (routes->connection_update)
            routes->connection_update(plot->location, bits.GetHighBits(), bits.GetLowBits());
    } else if (Tile(plot->location)->road == -1) return;
    if (effects.connectivity) effects.connectivity(index);
}

void Manager::PlaceTraderRoad(int destination, int owner) {
    if (auto* routes = RouteBuilder()) {
        const auto* plot = map.GetPlot(destination);
        const auto type = routes->GetBestRouteToBuild(plot, owner, -1);
        if (type != -1 && routes->CanHaveRoute(plot, type)) {
            const auto& road = routes->map.routes.at(destination);
            if (road.GetRouteType() != type || road.IsRoutePillaged())
                routes->SetRouteType(plot, type, owner);
        }
    } else {
        auto& tile = plots[destination];
        if (tile.buildable_road != -1 && (tile.road != tile.buildable_road || tile.pillaged)) {
            if (effects.set_road) effects.set_road(destination, tile.buildable_road, owner);
            else {
                tile.road = tile.buildable_road;
                tile.pillaged = false;
            }
        }
    }
    ReportRoadConnections(destination);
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
    const Simulation::Trade::PlayerState state{*game, cache.GetOwner()};
    const auto& player = state.trade;
    cache.revealed = &player.revealed;
    cache.visibility = state.visibility();
    cache.human = state.human();
    cache.water = game->IsWaterRouteAllowed(owner);
    cache.land = game->IsLandRouteAllowed(owner, search.path.destination);
    cache.major = state.major();
    cache.range = cache.land ? player.GetRouteRange(game->base_range) : 3;
    cache.land_refuel = cache.land ? player.GetLandRangeRefuel(game->land_refuel) : 3;
    cache.water_refuel = player.GetWaterRangeRefuel(game->water_refuel);
    cache.best_road = game->BestRoad();
    for (Simulation::Trade::Int other = 0; other < 64; ++other)
        cache.war[other] = state.atWar(other);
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
        const auto from = game->PathPlot(parent->location());
        const auto to = game->PathPlot(child->location());
        if (Movement::IsHardDomainTransition(&from, &to) ||
            (!cache.IsLandRouteAllowed() && Movement::IsOnlyLandPlot(&to))) {
            remaining = std::min(remaining, Simulation::Trade::whole(1));
        }
        // Refueling uses the district we leave, including non-center districts.
        if (from.trade_embark && from.district_city != Simulation::Trade::no_city) {
            if (const auto* it = game->FindCityTrade(from.district_city)) {
                const auto center = game->map.GetPlotXY(it->plot);
                if (it->HasActiveTradingPost(cache.owner, *game) || center == search.path.origin) {
                    if (Movement::IsOnlyLandPlot(&to)) refuel = cache.land_refuel;
                    else if (Movement::IsOnlyWaterPlot(&to)) refuel = cache.water_refuel;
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
    const auto plot = game->PathPlot(p);
    auto& flags = child.cache;
    flags.visible = true;
    flags.mountain = plot.mountain;
    flags.impassable = plot.impassable && !flags.mountain;
    flags.water = plot.water;
    flags.revealed = cache.visibility ? cache.GetPlayerVisibility().IsRevealed(p)
        : cache.revealed->contains(game->map.GetPlotIndex(p));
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
    const auto from = game->PathPlot(parent->location());
    if (Movement::IsHardDomainTransition(&from, &plot) && !from.trade_embark && !plot.trade_embark)
        return false;
    CalculateMovementPoints(parent, &child);
    return cache.remaining_q8 >= 0;
}

// Linux XP2 RVA 0x2c0f910
Simulation::Trade::Int MovementPathFinder::PathCost(Simulation::Trade::Node& parent, Simulation::Trade::Node& child) {
    const auto from = game->PathPlot(parent.location());
    const auto to = game->PathPlot(child.location());
    CalculateMovementPoints(&parent, &child);
    Simulation::Trade::Int cost = 100;
    if (!cache.refueled && Movement::IsHardDomainTransition(&from, &to)) cost += 10000;
    const bool both = to.domains ? (*to.domains & 5u) == 5 : to.multiple_domains;
    if (both || (to.mountain && to.portal) || Simulation::Trade::city_at(*game, child.location())) return Simulation::Trade::whole(cost);
    if (to.road != -1) {
        cost += cache.GetBestRoute() != -1 && cache.GetBestRoute() == to.road ? 10 : 50;
    } else if (to.water) {
        cost += 50;
    } else if (to.movement_cost > 0) {
        if (to.movement_cost == std::numeric_limits<Simulation::Trade::Int>::max()) return Simulation::Trade::whole(to.movement_cost);
        cost = Simulation::Trade::add(cost, static_cast<Simulation::Trade::Int>(static_cast<std::uint32_t>(to.movement_cost) * 100));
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
    auto& movement = Movement::GetInstance(*this);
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

// Linux XP2 RVA 0x2bf95d0
// Linux XP2 RVA 0x2bf9600
PathfinderCachingJob::~PathfinderCachingJob() = default;

// Linux XP2 RVA 0x2bfdc20
PathfinderCachingJob::WorkEntry::WorkEntry()
    : from(PlotCoord::Default()), to(PlotCoord::Default()) {}

// Linux XP2 RVA 0x2c04c10
PathfinderCachingJob::WorkEntry::WorkEntry(const WorkEntry&) = default;

// Linux XP2 RVA 0x2c04cd0
PathfinderCachingJob::WorkEntry::WorkEntry(WorkEntry&&) = default;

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
    const auto* origin = game.FindCityTrade(from);
    if (!origin) return;
    auto& movement = game.PathFinders();
    const auto maximum = movement.GetMaxPathFinders();
    PathfinderCachingJob::Work work;
    PathfinderCachingJob::Claims claims;
    PathfinderCachingJob caller{game};
    caller.Initialize(work, claims);
    for (const auto* entryCity : game.CityTrades()) {
        const auto& target = *entryCity;
        const auto player = game.players.find(target.key.owner);
        if (player == game.players.end() || !player->second.alive || target.key == from) continue;
        auto* edge = EditEdge(from, target.key);
        if (!edge) edge = AddEdge(from, target.key);
        if (!edge || edge->active) continue;
        PathfinderCachingJob::WorkEntry entry;
        entry.owner = owner;
        entry.from = game.map.GetPlotXY(origin->plot);
        entry.to = game.map.GetPlotXY(target.plot);
        entry.edge = edge;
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
    const auto* origin = FindCityTrade(from);
    const auto* destination = FindCityTrade(to);
    if (!origin || !destination) return false;
    return PathFinders().TestPath(*this, from.owner, map.GetPlotXY(origin->plot),
                                  map.GetPlotXY(destination->plot), 0, nullptr);
}

// Linux XP2 RVA 0x2c06210
bool Manager::FindNewPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Path& path) const {
    path.clear();
    const auto* origin = FindCityTrade(from);
    const auto* destination = FindCityTrade(to);
    if (!origin || !destination) return false;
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

} // namespace GameCore::Trade

namespace Simulation::Trade {

const GameCore::Game::DiplomaticRelations* PlayerState::getRelations() const {
    if (!player) return nullptr;
    if (const auto* state = game->player_lifecycle.diplomacy) return &state->contacts.relations;
    return game->components ? GameCore::Game::DiplomaticRelations::Get(*game->components) : nullptr;
}

bool PlayerState::major() const { return player ? game->IsMajor(owner) : trade.major; }

bool PlayerState::human() const { return player ? game->IsHuman(owner) : trade.human; }

const GameCore::Map::Player::Visibility::Instance* PlayerState::visibility() const {
    if (!game) return nullptr;
    if (const auto* world = game->GetMap()) return &world->GetPlayerVisibility(owner);
    if (game->visibility && game->visibility->IsValid(owner)) return &game->visibility->GetVisibility(owner);
    return nullptr;
}

bool PlayerState::revealed(const GameCore::City::Trade& city) const {
    const auto* sight = visibility();
    if (!sight) return trade.revealed.contains(city.plot);
    const auto& cities = manager.city_roster->players.at(city.key.owner).cities;
    return sight->IsRevealed(cities.at(city.key.id).GetLocation());
}

bool PlayerState::met(Int other) const {
    if (relations) return relations->valid(owner) && relations->valid(other) && relations->HasMet(owner, other);
    if (const auto* diplomacy = player ? player->GetDiplomacy() : nullptr) return diplomacy->met.at(other);
    return trade.met.contains(other);
}

bool PlayerState::atWar(Int other) const {
    if (owner == other) return false;
    const auto* diplomacy = player ? player->GetDiplomacy() : nullptr;
    if (!relations && !diplomacy) return trade.war.contains(other);
    if (!game->GetPlayer(other) || !game->turn_state(other).IsAlive()) return false;
    if (relations) return relations->valid(owner) && relations->valid(other) && relations->IsAtWar(owner, other);
    return diplomacy->at_war.at(other);
}

} // namespace Simulation::Trade
