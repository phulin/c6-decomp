#include "c6/trade.hpp"
#include "c6/city_yield.hpp"
#include "c6/production.hpp"

#include <algorithm>
#include <cmath>
#include <limits>

namespace c6::trade {
namespace {

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + b);
}
Int whole(Int value) {
    return static_cast<Int>(static_cast<std::uint32_t>(value) << 8);
}
Int fixed(float value) {
    const auto integral = std::floor(value);
    const auto fraction = static_cast<Int>((value - integral) * 256.0f);
    return whole(static_cast<Int>(integral)) | (fraction & 255);
}
Int multiply(Int a, Int b) {
    return static_cast<Int>((std::int64_t{a} * b) >> 8);
}
void accumulate(Int& total, Int amount, Int count = 1) {
    total = add(total, multiply(amount, whole(count)));
}

template<class T>
const T& lookup(const std::map<Int, T>& table, Int index) {
    static const T empty{};
    auto it = table.find(index);
    return it == table.end() ? empty : it->second;
}
bool valid(CityID city) {
    return city.owner != -1 && city.id != 0xffffffffu;
}

template<class Game>
auto city(Game& game, CityID key) {
    auto it = std::ranges::find(game.cities, key, &CityTrade::key);
    return it == game.cities.end() ? nullptr : &*it;
}

template<class Game>
auto at_plot(Game& game, Int index) {
    auto it = std::ranges::find(game.cities, index, &CityTrade::plot);
    return !game.map.IsPlot(index) || it == game.cities.end() ? nullptr : &*it;
}

void place(Manager& game, Unit& unit, Int plot, Int mode) {
    if (game.effects.placement) game.effects.placement(unit, plot, mode);
    else unit.plot = plot;
}
void offer_post(Manager& game, CityTrade& target, Int owner) {
    if (target.HasActiveTradingPost(owner, game) || target.HasInactiveTradingPost(owner, game)) return;
    if (game.effects.creating_post) game.effects.creating_post(target.key, owner);
    target.SetHasConstructedTradingPost(owner, true, &game);
    if (game.effects.notify_post) game.effects.notify_post(target.key, owner);
}

} // namespace

// Linux XP2 RVA 0x2c487d0
bool Unit::IsImmuneToPlunder(Int domain) const {
    return plunder_immunity.at(domain) > 0;
}

// Linux XP2 RVA 0x2c487f0
void Unit::IncrementPlunderImmunity(Int domain) {
    auto& count = plunder_immunity.at(domain);
    count = add(count, 1);
}

// Linux XP2 RVA 0x2c48810
void Unit::DecrementPlunderImmunity(Int domain) {
    auto& count = plunder_immunity.at(domain);
    count = std::max(0, add(count, -1));
}

// Linux XP2 RVA 0x242b020
void Player::ChangeAnyoneTradeToFavor(Int delta) {
    anyone_trade_to_favor = add(anyone_trade_to_favor, delta);
}

// Linux XP2 RVA 0x2dc6c80
Int Player::GetAnyoneTradeToFavor() const { return anyone_trade_to_favor; }

// Linux XP2 RVA 0x242aff0
void Player::ChangeAnyonePlunderFavor(Int delta) {
    anyone_plunder_favor = add(anyone_plunder_favor, delta);
}

// Linux XP2 RVA 0x2d940f0
Int Player::GetAnyonePlunderFavor() const { return anyone_plunder_favor; }

// Linux XP2 RVA 0x2d940e0
bool Player::IsAnyonePlunder() const { return anyone_plunder_favor > 0; }

// Linux XP2 RVA 0x2c48670
bool Unit::IsOnActiveRoute(const Manager* game) const {
    return game && origin != no_city && destination != no_city &&
        game->HasOutgoingRoute(origin, destination, key);
}

// Linux XP2 RVA 0x2c48750
void Unit::SetActiveRoute(CityID from, CityID to, const std::function<void(UnitID)>& report) {
    if (!valid(from) || !valid(to)) return;
    origin = from;
    destination = to;
    if (report) report(key);
}

// Linux XP2 RVA 0x2c117c0
void Route::Initialize(Int number, Int start, UnitID unit, CityID from, CityID to, Int yields) {
    id = number;
    turn = start;
    trader = unit;
    origin = from;
    destination = to;
    origin_bonus.assign(yields, 0);
    destination_bonus.assign(yields, 0);
    finalizing = false;
}

// Linux XP2 RVA 0x2c11860
void Route::AdjustOriginYieldAmount(Int yield, Int delta) {
    if (static_cast<unsigned>(yield) < origin_bonus.size())
        origin_bonus[yield] = add(origin_bonus[yield], delta);
}

// Linux XP2 RVA 0x2c118c0
void Route::AdjustDestinationYieldAmount(Int yield, Int delta) {
    if (static_cast<unsigned>(yield) < destination_bonus.size())
        destination_bonus[yield] = add(destination_bonus[yield], delta);
}

// Linux XP2 RVA 0x2c11cb0
Int Route::GetOriginYieldBonus(Int yield) const {
    return static_cast<unsigned>(yield) < origin_bonus.size() ? origin_bonus[yield] : 0;
}

// Linux XP2 RVA 0x2c11d00
Int Route::GetDestinationYieldBonus(Int yield) const {
    return static_cast<unsigned>(yield) < destination_bonus.size() ? destination_bonus[yield] : 0;
}

// Linux XP2 RVA 0x2c11920
Int Route::GetOriginYieldAmount(Manager& game, Int yield) const {
    return game.CalculateTradeRouteOriginYield(origin, destination, yield, resource, false);
}

// Linux XP2 RVA 0x2c119a0
Int Route::GetDestinationYieldAmount(Manager& game, Int yield) const {
    return game.CalculateTradeRouteDestinationYield(origin, destination, yield, resource, false);
}

// Linux XP2 RVA 0x2bf9350
void Edge::AddNewRoute(const Route& value) {
    if (active) return;
    route = value;
    active = true;
    cursor = 0;
    forward = true;
    starts = add(starts, 1);
}

// Linux XP2 RVA 0x2bf9400
void Edge::RemoveCurrentRoute() {
    if (!active) return;
    active = false;
    ends = add(ends, 1);
}

// Linux XP2 RVA 0x2bf94a0
void Edge::AddNewPathFromCacheResult(const Map& map, const std::vector<PlotCoord>& nodes) {
    path.clear();
    if (nodes.size() < 2) return;
    for (auto it = nodes.rbegin(); it != nodes.rend(); ++it) {
        if (map.IsPlot(*it)) path.push_back(map.GetPlotIndex(*it));
    }
}

// Linux XP2 RVA 0x2bf9210
Int Edge::AdvancePathToNextPlot() {
    if (id == -1 || !active || path.empty() || cursor < 0) return -1;
    if (static_cast<unsigned>(cursor) == path.size() - 1) forward = false;
    if (cursor == 0) forward = true;
    cursor = add(cursor, forward ? 1 : -1);
    return path.at(cursor);
}

// Linux XP2 RVA 0x2bfc340
Edge* Graph::EditEdge(CityID from, CityID to) {
    for (auto& e : edges) {
        if (e.origin == from && e.destination == to) return &e;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bfc440
Edge* Graph::AddEdge(CityID from, CityID to) {
    if (GetEdge(from, to)) return nullptr;
    auto& edge = edges.emplace_back(Edge{next_id, from, to});
    next_id = add(next_id, 1);
    return &edge;
}

// Linux XP2 RVA 0x2bfbb70
void Graph::AddPath(CityID from, CityID to, const Path& path) {
    auto* edge = EditEdge(from, to);
    if (!edge) edge = AddEdge(from, to);
    if (edge) edge->path = path;
}

// Linux XP2 RVA 0x2bfb700
void Graph::AddRoute(CityID from, CityID to, const Route& route) {
    auto* edge = EditEdge(from, to);
    if (edge && !edge->path.empty()) edge->AddNewRoute(route);
}

// Linux XP2 RVA 0x2bfb900
Route* Graph::EditRoute(CityID from, CityID to) {
    auto* edge = EditEdge(from, to);
    return edge && edge->active ? &edge->route : nullptr;
}

// Linux XP2 RVA 0x2bfc240
const Edge* Graph::GetEdge(CityID from, CityID to) const {
    for (const auto& e : edges) {
        if (e.origin == from && e.destination == to) return &e;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2bfb9a0
const Route* Graph::GetRoute(CityID from, CityID to) const {
    const auto* edge = GetEdge(from, to);
    return edge && edge->active ? &edge->route : nullptr;
}

// Linux XP2 RVA 0x2bfbc50
const Path* Graph::GetPath(CityID from, CityID to) const {
    const auto* edge = GetEdge(from, to);
    return edge && !edge->path.empty() ? &edge->path : nullptr;
}

// Linux XP2 RVA 0x2bfb7b0
bool Graph::HasRoute(CityID from, CityID to) const {
    return GetRoute(from, to) != nullptr;
}

// Linux XP2 RVA 0x2bfb850
bool Graph::HasRoute(CityID from, CityID to, UnitID trader) const {
    auto* route = GetRoute(from, to);
    return route && route->trader == trader;
}

// Linux XP2 RVA 0x2bf9ad0
bool Graph::RemoveRouteByCityPair(CityID from, CityID to, Route& removed) {
    auto* edge = EditEdge(from, to);
    if (!edge || !edge->active) return false;
    removed = edge->route;
    removed.origin = from;
    removed.destination = to;
    edge->RemoveCurrentRoute();
    return true;
}

// Linux XP2 RVA 0x2bfac10
Int Graph::CountOutgoingRoutes(CityID city) const {
    Int n = 0;
    for (const auto& e : edges) if (e.origin == city && e.active) ++n;
    return n;
}

// Linux XP2 RVA 0x2bfad40
Int Graph::CountIncomingRoutes(CityID city) const {
    Int n = 0;
    for (const auto& e : edges) if (e.destination == city && e.active) ++n;
    return n;
}

// Linux XP2 RVA 0x2bfae90
Int Graph::CountOutgoingRoutesYield(Manager& game, CityID city, Int yield) const {
    Int total = 0;
    for (const auto& e : edges) {
        if (e.origin == city && e.active) total = add(total, e.route.GetOriginYieldAmount(game, yield));
    }
    return total;
}

// Linux XP2 RVA 0x2bfb010
Int Graph::CountIncomingRoutesYield(Manager& game, CityID city, Int yield) const {
    Int total = 0;
    for (const auto& e : edges) {
        if (e.destination == city && e.active)
            total = add(total, e.route.GetDestinationYieldAmount(game, yield));
    }
    return total;
}

// Partial. Serial pathfinder branch. TestPath supplies the native search result.
// Linux XP2 RVA 0x2bfb180
void Graph::UpdatePaths(Manager& game, CityID from, Int owner) {
    if (owner == -1 || !city(game, from)) return;
    for (const auto& target : game.cities) {
        if (!game.players.at(target.key.owner).alive || target.key == from) continue;
        auto* edge = EditEdge(from, target.key);
        if (!edge) edge = AddEdge(from, target.key);
        if (!edge || edge->active || !game.effects.test_path) continue;
        if (auto nodes = game.effects.test_path(from, target.key))
            edge->AddNewPathFromCacheResult(game.map, *nodes);
    }
}

// Linux XP2 RVA 0x2bfb130
void Graph::UpdatePathsFromCity(Manager& game, CityID from) {
    UpdatePaths(game, from, from.owner);
}

// Linux XP2 RVA 0x28c85d0
bool CityTrade::HasActiveTradingPost(Int owner, const Manager& game) const {
    return static_cast<unsigned>(owner) < posts.size() && game.players.contains(key.owner) &&
        !game.players.at(key.owner).war.contains(owner) && posts[owner];
}

// Linux XP2 RVA 0x28c8680
bool CityTrade::HasInactiveTradingPost(Int owner, const Manager& game) const {
    return static_cast<unsigned>(owner) < posts.size() && !HasActiveTradingPost(owner, game) && posts[owner];
}

// Linux XP2 RVA 0x28c86d0
void CityTrade::SetHasConstructedTradingPost(Int owner, bool value, Manager* game) {
    if (static_cast<unsigned>(owner) >= posts.size() || posts[owner] == value) return;
    posts[owner] = value;
    if (game && game->effects.post_changed) game->effects.post_changed(key, owner, value);
}

// Linux XP2 RVA 0x28c8830
void CityTrade::ChangeNumForeignRoutesPassingThrough(Int delta) {
    foreign_routes = std::max(0, add(foreign_routes, delta));
}

// Linux XP2 RVA 0x2b95c50
void Manager::DoTurnActivate(Int owner) {
    for (const auto& unit : players.at(owner).units) {
        if (!unit.delayed_death && unit.definition && unit.trader && !unit.IsOnActiveRoute(this))
            UpdatePathsForIdleTrader(unit);
    }
}

// Linux XP2 RVA 0x2c07d30
void Manager::UpdatePathsForIdleTrader(const Unit& unit) {
    if (unit.delayed_death || !unit.definition || !unit.trader || unit.IsOnActiveRoute(this)) return;
    const auto* here = at_plot(*this, unit.plot);
    if (here && here->key.owner == unit.key.owner) graph.UpdatePathsFromCity(*this, here->key);
}

// Linux XP2 RVA 0x2b95d30
void Manager::CheckCapacityNotification(Int owner) {
    auto& player = players.at(owner);
    const Int capacity = player.capacity;
    if (capacity == player.last_capacity) return;
    if (capacity > 0 && capacity > player.last_capacity && capacity > CountOutgoingRoutes(owner) &&
        effects.available_capacity) effects.available_capacity(owner);
    player.last_capacity = player.capacity;
}

// Linux XP2 RVA 0x2c08190
Int Manager::CountOutgoingRoutes(Int owner) const {
    Int n = 0;
    for (const auto& c : cities) if (c.key.owner == owner) n = add(n, graph.CountOutgoingRoutes(c.key));
    return n;
}

// Linux XP2 RVA 0x2c0b9a0
Int Manager::CountOutgoingRoutesTo(CityID from, Int other) const {
    Int n = 0;
    for (const auto& c : cities) if (c.key.owner == other && HasOutgoingRoute(from, c.key)) ++n;
    return n;
}

// Linux XP2 RVA 0x2c0bac0
Int Manager::CountOutgoingMajorTradingPartners(CityID key) const {
    if (!valid(key)) return 0;
    Int n = 0;
    for (const auto& [owner, player] : players) {
        if (owner != key.owner && player.alive && player.major && CountOutgoingRoutesTo(key, owner) > 0)
            ++n;
    }
    return n;
}

// Linux XP2 RVA 0x2c06c10
bool Manager::HasOutgoingRoute(CityID from, CityID to) const {
    return graph.HasRoute(from, to);
}

// Linux XP2 RVA 0x2c0b900
bool Manager::HasOutgoingRoute(CityID from, CityID to, UnitID unit) const {
    return graph.HasRoute(from, to, unit);
}

// Linux XP2 RVA 0x2c07e90
bool Manager::IsRouteAllowed(CityID from, CityID to, bool ignore_capacity) const {
    if (from == to) return false;
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b) return false;
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    if (from.owner == to.owner) {
        if (source.domestic_disabled) return false;
    } else {
        if (!source.met.contains(to.owner) || source.war.contains(to.owner)) return false;
        if ((source.major || target.major) && (source.majors_disabled || target.majors_disabled))
            return false;
        if ((!source.major || !target.major) && (source.minors_disabled || target.minors_disabled))
            return false;
    }
    if (!source.revealed.contains(a->plot) || (source.major && !source.revealed.contains(b->plot)))
        return false;
    if (HasOutgoingRoute(from, to)) return false;
    return ignore_capacity || CountOutgoingRoutes(from.owner) < source.capacity;
}

// Linux XP2 RVA 0x2c08110
bool Manager::HasAnyPath(CityID from, CityID to) const {
    return graph.GetPath(from, to) || (effects.has_new_path && effects.has_new_path(from, to));
}

// Linux XP2 RVA 0x2c07e00
bool Manager::CanStartRoute(CityID from, CityID to, bool ignore_capacity) const {
    return IsRouteAllowed(from, to, ignore_capacity) && HasAnyPath(from, to);
}

// Linux XP2 RVA 0x2c08270
bool Manager::FindPotentialRouteDestinations(const Unit& unit, std::vector<std::uint32_t>* out) const {
    if (out) out->clear();
    if (!unit.definition || !unit.trader) return false;
    const auto* origin = at_plot(*this, unit.plot);
    if (!origin || origin->key.owner != unit.key.owner) return false;
    for (const auto& destination : cities) {
        const auto& player = players.at(destination.key.owner);
        if (!player.alive || player.barbarian ||
            !CanStartRoute(origin->key, destination.key, false) || !map.IsPlot(destination.plot)) continue;
        if (!out) return true;
        out->push_back(destination.plot);
    }
    // Only the early exit at 0x2c08495 returns true, even for a populated list.
    return false;
}

// Linux XP2 RVA 0x2c06120
bool Manager::CanStartRouteWithResource(CityID from, CityID to, Int resource) const {
    return CanStartRoute(from, to, false) && city(*this, from) && resource == -1;
}

// Linux XP2 RVA 0x2c064a0
Route* Manager::EditTempRoute(CityID from, CityID to) {
    for (auto& r : temporary) if (r.origin == from && r.destination == to) return &r;
    return nullptr;
}

// Linux XP2 RVA 0x2c0ab70
Route& Manager::CreateTempRoute(CityID from, CityID to, Int) {
    auto& route = temporary.emplace_back();
    route.Initialize(-1, turn, {}, from, to, yield_count);
    return route;
}

// Linux XP2 RVA 0x2c06540
void Manager::DestroyTempRoute(const Route& route) {
    for (auto& current : temporary) {
        if (current.id == route.id) {
            current = temporary.back();
            temporary.pop_back();
            return;
        }
    }
}

// Linux XP2 RVA 0x2c05a00
bool Manager::StartRoute(Unit& unit, CityID from, CityID to, Int resource) {
    auto* destination = city(*this, to);
    if (!city(*this, from) || !destination || !CanStartRouteWithResource(from, to, resource)) return false;
    if (!graph.GetPath(from, to)) graph.AddPath(from, to, effects.find_path(from, to));
    Route route;
    const Int id = next_id;
    next_id = add(next_id, 1);
    route.Initialize(id, turn, unit.key, from, to, yield_count);
    unit.SetActiveRoute(from, to, effects.active_route);
    graph.AddRoute(from, to, route);
    if (effects.resource) effects.resource(resource, from, to);
    if (auto* temp = EditTempRoute(from, to)) {
        temp->finalizing = true;
        if (effects.finalizing) effects.finalizing(*temp);
        DestroyTempRoute(*temp);
    }
    if (auto* path = graph.GetPath(from, to)) UpdateCitiesAlongPath(*path, from.owner, 1);
    if (players.at(from.owner).immediate_post) offer_post(*this, *destination, from.owner);
    if (effects.started) effects.started(route);
    return true;
}

// Linux XP2 RVA 0x2c065d0
void Manager::UpdateCitiesAlongPath(const Path& path, Int owner, Int delta) {
    delta = std::clamp(delta, -1, 1);
    for (const auto plot : path) {
        auto* target = at_plot(*this, plot);
        if (target && target->key.owner != owner) target->ChangeNumForeignRoutesPassingThrough(delta);
    }
}

// Linux XP2 RVA 0x2c06870
void Manager::ExpireRoute(CityID from, CityID to) {
    if (!HasOutgoingRoute(from, to)) return;
    Route removed;
    graph.RemoveRouteByCityPair(from, to, removed);
    auto* a = city(*this, from);
    auto* b = city(*this, to);
    if (!a || !b) return;
    offer_post(*this, *a, from.owner);
    offer_post(*this, *b, from.owner);
    CleanupRemovedRoute(removed, true, 0);
}

// Linux XP2 RVA 0x2c070d0
void Manager::CancelRoute(CityID from, CityID to) {
    if (!HasOutgoingRoute(from, to)) return;
    Route removed;
    graph.RemoveRouteByCityPair(from, to, removed);
    CleanupRemovedRoute(removed, true, 1);
}

// Linux XP2 RVA 0x2c071a0
void Manager::PlunderTrader(UnitID actor, Unit& trader, Int recipient) {
    Int amount = 0;
    if (trader.IsOnActiveRoute(this)) {
        const Int plot = trader.plot;
        const auto from = trader.origin, to = trader.destination;
        if (!HasOutgoingRoute(from, to)) return;
        Route removed;
        graph.RemoveRouteByCityPair(from, to, removed);
        for (Int i = 0; i < yield_count; ++i) {
            const Int origin = removed.GetOriginYieldAmount(*this, i);
            const Int destination = removed.GetDestinationYieldAmount(*this, i);
            accumulate(amount, add(origin, destination), i == gold ? 1 : gold_equivalent_other_yields);
        }
        amount = multiply(amount, whole(AdjustWholeForGameSpeed(economic, base_duration) / 2));
        CleanupRemovedRoute(removed, false, 2);
        if (effects.notify_plunder) effects.notify_plunder(trader.key, plot, removed);
        if (effects.plundered) effects.plundered(actor, trader.key, plot);
    }
    amount = whole(std::max(50, amount >> 8));
    const Int modifier = whole(effects.plunder_modifier ? effects.plunder_modifier(actor) : 0);
    if (modifier > 0) amount = add(amount, multiply(amount, modifier) / 100);
    effects.grant_yield(recipient, gold, whole(amount >> 8));
}

// Linux XP2 RVA 0x2c06c60
void Manager::CleanupRemovedRoute(const Route& route, bool relocate, Int reason) {
    const auto from = route.origin, to = route.destination;
    if (!valid(from) || !valid(to)) return;
    auto& player = players.at(from.owner);
    const auto* path = graph.GetPath(from, to);
    if (path) UpdateCitiesAlongPath(*path, from.owner, -1);
    if (effects.resource) effects.resource(route.resource, to, from);
    auto it = std::ranges::find_if(player.units, [&](const Unit& u) { return u.key.id == route.trader.id; });
    if (it != player.units.end() && relocate && map.IsPlot(it->plot) && !it->dead && !it->delayed_death) {
        const auto* origin = city(*this, from);
        RelocateTrader(&*it, origin && !origin->delayed_death ? origin->plot : -1);
    }
    if (effects.ended) effects.ended(route, reason == 0);
    if (path && effects.connectivity) {
        for (auto index : *path) {
            if (map.IsPlot(index) && lookup(plots, index).road != -1) effects.connectivity(index);
        }
    }
}

// Linux XP2 RVA 0x2c07800
void Manager::RelocateTrader(Unit* unit, Int preferred) {
    if (!unit || unit->IsOnActiveRoute(this)) return;
    Int best = std::numeric_limits<Int>::max(), target = -1;
    for (const auto& c : cities) {
        if (c.key.owner != unit->key.owner || c.delayed_death) continue;
        if (preferred != unit->plot && map.IsPlot(preferred) && c.plot == preferred) {
            target = c.plot;
            break;
        }
        const auto distance = map.GetPlotDistance(unit->plot, c.plot);
        if (distance < best) {
            best = distance;
            target = c.plot;
        }
    }
    if (!map.IsPlot(target) || target == unit->plot) return;
    place(*this, *unit, target, 0);
    if (effects.reset_operations) effects.reset_operations(unit->key);
    unit->can_move = false;
}

// Linux XP2 RVA 0x2c0be40
Int Manager::GetEarliestEndTurnForRoute(Int start) const {
    const auto scale = [&](Int n) { return economic.AdjustForGameSpeed(whole(n)) >> 8; };
    Int end = add(start, scale(base_duration));
    if (era_change) end = add(end, scale(*era_change));
    return end > start ? end : add(start, 1);
}

// Linux XP2 RVA 0x2c10500
CityTrade* Manager::GetNearestPlayerCity(Int owner, Int plot, Int radius) {
    if (!players.contains(owner)) return nullptr;
    CityTrade* target = nullptr;
    Int best = add(radius, 1);
    for (auto& c : cities) {
        if (c.key.owner != owner) continue;
        const Int distance = map.GetPlotDistance(c.plot, plot);
        if (distance < best) {
            best = distance;
            target = &c;
        }
    }
    return target;
}

// Linux XP2 RVA 0x2c10290
void Manager::MoveTo(Unit& unit, Int destination, const std::function<void()>& finish_formation) {
    if (!map.IsPlot(destination) || !unit.can_move) return;
    place(*this, unit, destination, 2);
    if (finish_formation) finish_formation();
    unit.can_move = false;
    auto& tile = plots[destination];
    if (place_roads) {
        if (tile.buildable_road != -1 && (tile.road != tile.buildable_road || tile.pillaged)) {
            if (effects.set_road) effects.set_road(destination, tile.buildable_road, unit.key.owner);
            else {
                tile.road = tile.buildable_road;
                tile.pillaged = false;
            }
        }
        if (tile.road != -1 && effects.connectivity) effects.connectivity(destination);
    }
    const auto radius = players.at(unit.key.owner).gain_radius;
    if (radius && tile.owner == -1) {
        auto* target = GetNearestPlayerCity(unit.key.owner, destination, *radius);
        if (target && effects.annex) effects.annex(target->key, destination);
    }
}

// Linux XP2 RVA 0x2da0ae0
Int MakeTradeRoute::Update(Manager& game, Unit& unit, const std::function<void()>& finish_formation) const {
    auto* a = at_plot(game, origin_plot);
    auto* b = at_plot(game, destination_plot);
    if (!a || !b || !unit.formation) return 0;
    auto* edge = game.graph.EditEdge(a->key, b->key);
    if (!edge) return 0;
    const auto* plot = game.map.GetPlot(edge->AdvancePathToNextPlot());
    if (plot && plot->location.IsValid()) game.MoveTo(unit, plot->index, finish_formation);
    return 0;
}

// Linux XP2 RVA 0x2da0c30
Int MakeTradeRoute::CheckComplete(Manager& game, const Unit& unit, bool& complete) const {
    auto* a = at_plot(game, origin_plot);
    auto* b = at_plot(game, destination_plot);
    if (a && b && game.HasOutgoingRoute(a->key, b->key, unit.key)) {
        if (unit.plot != origin_plot || game.turn < game.GetEarliestEndTurnForRoute(start_turn)) return 0;
        game.ExpireRoute(a->key, b->key);
    }
    complete = true;
    return 0;
}

// Linux XP2 RVA 0x2c05140
Int Features::CalculateTransportationEfficiencyScore(const Efficiency* parameters) const {
    if (!parameters) return 0;
    std::uint32_t score = static_cast<std::uint32_t>(domains) * parameters->domains;
    score += static_cast<std::uint32_t>(portals) * parameters->portals;
    score += static_cast<std::uint32_t>(best_route) * parameters->best_route;
    score += static_cast<std::uint32_t>(water) * parameters->water;
    return static_cast<Int>(score);
}

// Linux XP2 RVA 0x2c08f00
void Manager::CountTransportationFeaturesAlongPath(const Path& path, Int owner,
                                                    Features& counts, bool include_start) const {
    for (std::size_t i = include_start ? 0 : 1; i < path.size(); ++i) {
        const Int index = path[i];
        if (!map.IsPlot(index)) continue;
        const auto& tile = lookup(plots, index);
        if (const auto* c = at_plot(*this, index)) {
            if (c->HasActiveTradingPost(owner, *this)) {
                if (c->key.owner == owner) ++counts.own_posts;
                else ++counts.foreign_posts;
            }
        } else if (tile.multiple_domains) ++counts.domains;
        if (i && map.IsPlot(path[i - 1]) && map.GetPlotDistance(path[i - 1], index) >= 2)
            ++counts.portals;
        if (!tile.pillaged && best_road != -1 && tile.road == best_road) ++counts.best_route;
        if (tile.water) ++counts.water;
    }
}

// Linux XP2 RVA 0x2c08a80
Int Manager::CalculateOriginYieldFromPath(CityID from, CityID to, Int yield) const {
    if (from.owner == -1 || to.owner == -1) return 0;
    Path found;
    auto* path = graph.GetPath(from, to);
    if (!path && effects.find_path) {
        found = effects.find_path(from, to);
        path = &found;
    }
    Features f;
    if (path) CountTransportationFeaturesAlongPath(*path, from.owner, f, false);
    const auto length = path ? static_cast<Int>(path->size()) : 0;
    const auto& rates = lookup(players.at(from.owner).rates, yield);
    const bool post_gold = yield == gold && yield >= 0 && yield < yield_count;
    Int total = 0;
    accumulate(total, add(rates.foreign_post, post_gold ? whole(foreign_post_gold) : 0), f.foreign_posts);
    accumulate(total, add(rates.own_post, post_gold ? whole(own_post_gold) : 0), f.own_posts);
    const Int tile_amount = add(multiply(rates.path_tile, whole(length)), rates.path_tile / 2);
    total = add(total, whole(tile_amount >> 8));
    if (length > 0 && yield == gold) {
        const auto score = f.CalculateTransportationEfficiencyScore(&efficiency);
        const auto ratio = std::min(whole(score) / length, efficiency.max_ratio_q8);
        if (ratio > 0)
            total = add(total, multiply(CalculateOriginYieldFromPotentialRoute(from, to, yield), ratio));
    }
    return total;
}

// Linux XP2 RVA 0x2c095b0
Int Manager::CalculateDestinationYieldFromPath(CityID, CityID, Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c085c0
Int Manager::CalculateOriginYieldFromPotentialRoute(CityID from, CityID to, Int yield) const {
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b) return 0;
    Int total = 0;
    for (const auto& row : district_rows) {
        if (row.yield != yield) continue;
        const auto change = from.owner == to.owner ? row.domestic_destination : row.international_destination;
        total = add(total, fixed(row.origin * lookup(a->districts, row.district)));
        total = add(total, fixed(change * lookup(b->districts, row.district)));
    }
    return total;
}

// Linux XP2 RVA 0x2c08990
Int Manager::CalculateDestinationYieldFromPotentialRoute(CityID, CityID, Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c089e0
Int Manager::CalculateOriginYieldFromAttachingResource(CityID, CityID, Int, Int) const {
    return 0;
}

// Linux XP2 RVA 0x2c08a30
Int Manager::CalculateDestinationYieldFromAttachingResource(CityID, CityID, Int, Int) const {
    return 0;
}

namespace {
const Route* resolve_route(Manager& game, CityID from, CityID to, Int resource) {
    if (auto* route = game.graph.EditRoute(from, to)) return route;
    if (auto* route = game.EditTempRoute(from, to)) return route;
    auto& route = game.CreateTempRoute(from, to, resource);
    if (game.effects.preview) game.effects.preview(route);
    return &route;
}

void add_local(Int& total, const CityTrade& a, const CityTrade& b,
               const std::map<Int, Int>& improvements, const std::map<Int, Int>& terrain) {
    for (std::size_t i = 0; i < std::max(a.hexspace.size(), b.hexspace.size()); ++i) {
        if (i < b.hexspace.size()) {
            const auto& p = b.hexspace[i];
            if (p.owner == b.key && p.improvement != -1) accumulate(total, lookup(improvements, p.improvement));
        }
        if (i < a.hexspace.size()) {
            const auto& p = a.hexspace[i];
            if (p.owner == a.key && p.terrain != -1) accumulate(total, lookup(terrain, p.terrain));
        }
    }
}
void add_resource(Int& total, Int rate, Int count) {
    if (rate > 0) accumulate(total, rate, count);
}
} // namespace

// Linux XP2 RVA 0x2b96bb0
Int Manager::GetYieldBonusForProgressDifference(Int owner, Int yield, Int other) const {
    const auto& target = players.at(other);
    if (!target.major) return 0;
    const auto& source = players.at(owner);
    Int gap = 0;
    if (culture != -1 && yield == culture) gap = target.civics - source.civics;
    else if (science != -1 && yield == science) gap = target.technologies - source.technologies;
    const auto divisor = source.progress_divisor;
    if (gap <= 0 || divisor == 0) return 0;
    return whole(add(add(gap, divisor), -1) / divisor);
}

// Linux XP2 RVA 0x2c096f0
Amounts Manager::CalculateOriginYieldsFromModifiers(CityID from, CityID to, Int resource,
                                                     bool use_route, Int filter) {
    Amounts values(yield_count);
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b || !map.IsPlot(a->plot) || !map.IsPlot(b->plot)) {
        if (players.contains(from.owner)) {
            for (Int i = 0; i < yield_count; ++i)
                if (filter == -1 || filter == i) values[i] = lookup(players.at(from.owner).rates, i).flat;
        }
        return values;
    }
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    const bool allied = target.allied.contains(from.owner);
    const bool suzerain = target.suzerain == from.owner || source.suzerain == to.owner;
    const bool overseas = a->continent != b->continent;
    const auto* route = use_route ? resolve_route(*this, from, to, resource) : nullptr;
    for (Int i = 0; i < yield_count; ++i) {
        if (filter != -1 && filter != i) continue;
        const auto& r = lookup(source.rates, i);
        const auto& local = lookup(a->rates, i);
        const auto& remote = lookup(b->rates, i);
        Int total = r.flat;
        if (from.owner == to.owner) {
            accumulate(total, r.domestic);
            accumulate(total, r.domestic_specialty, b->specialties);
            if (overseas) accumulate(total, r.domestic_overseas);
            accumulate(total, local.domestic);
            accumulate(total, remote.give_domestic);
            add_resource(total, local.domestic_bonus, a->bonus);
            add_resource(total, local.domestic_destination_strategic, b->strategic);
        } else {
            accumulate(total, r.international);
            accumulate(total, r.international_specialty, b->specialties);
            accumulate(total, GetYieldBonusForProgressDifference(from.owner, i, to.owner));
            accumulate(total, lookup(target.rates, i).give_foreign);
            if (target.city_state && target.minor_bonus) {
                const auto pct = lookup(source.congress_percent, *target.minor_bonus);
                if (pct > 0 && remote.give_foreign > 0)
                    accumulate(total, multiply(remote.give_foreign, whole(add(100, pct))) / 100);
            } else {
                accumulate(total, remote.give_foreign);
            }
            if (overseas) accumulate(total, r.international_overseas);
            if (source.dominant.contains(to.owner)) {
                if (i == gold) accumulate(total, whole(dominance_gold));
                accumulate(total, r.cultural);
            }
            accumulate(total, local.international);
            add_resource(total, local.foreign_bonus, a->bonus);
            add_resource(total, local.foreign_destination_luxury, b->luxury);
            add_resource(total, local.foreign_destination_strategic, b->strategic);
            add_resource(total, local.foreign_luxury, a->luxury);
            add_resource(total, local.foreign_strategic, a->strategic);
            if (target.city_state) {
                accumulate(total, r.city_state_district, a->specialties);
                accumulate(total, r.city_state);
            }
        }
        if (r.per_follower > 0 && source.follower_religion != -1)
            accumulate(total, r.per_follower, lookup(a->followers, source.follower_religion));
        if (from.owner == to.owner) {
            add_local(total, *a, *b, r.origin_improvement, r.origin_domestic_terrain);
        } else {
            if (allied) accumulate(total, r.ally_origin);
            if (suzerain) accumulate(total, r.suzerain_origin);
            add_local(total, *a, *b, r.origin_improvement, r.origin_international_terrain);
            for (const auto& p : a->hexspace) {
                if (p.improvement != -1) accumulate(total, lookup(r.local_improvement, p.improvement));
            }
        }
        if (route) accumulate(total, route->GetOriginYieldBonus(i));
        values[i] = total;
    }
    return values;
}

// Linux XP2 RVA 0x2c0ad70
Amounts Manager::CalculateDestinationYieldsFromModifiers(CityID from, CityID to, Int resource,
                                                          bool use_route, Int filter) {
    Amounts values(yield_count);
    const auto* a = city(*this, from);
    const auto* b = city(*this, to);
    if (!a || !b) return values;
    const auto& source = players.at(from.owner);
    const auto& target = players.at(to.owner);
    const bool allied = target.allied.contains(from.owner);
    const bool suzerain = target.suzerain == from.owner || source.suzerain == to.owner;
    const auto* route = use_route ? resolve_route(*this, from, to, resource) : nullptr;
    for (Int i = 0; i < yield_count; ++i) {
        if (filter != -1 && filter != i) continue;
        const auto& r = lookup(target.rates, i);
        Int total = 0;
        if (from.owner == to.owner) {
            add_local(total, *a, *b, r.destination_improvement, r.destination_domestic_terrain);
        } else {
            accumulate(total, lookup(b->rates, i).receive_foreign);
            if (allied) accumulate(total, lookup(source.rates, i).ally_destination);
            if (suzerain) accumulate(total, lookup(source.rates, i).suzerain_destination);
            add_local(total, *a, *b, r.destination_improvement, r.destination_international_terrain);
        }
        // The destination calculation also calls GetOriginYieldBonus at 0x2c0b40f.
        if (route) accumulate(total, route->GetOriginYieldBonus(i));
        values[i] = total;
    }
    return values;
}

// Linux XP2 RVA 0x2c09600
Int Manager::CalculateOriginYieldFromModifiers(CityID from, CityID to, Int yield,
                                               Int resource, bool use_route) {
    if (yield == -1) return 0;
    return CalculateOriginYieldsFromModifiers(from, to, resource, use_route, yield).at(yield);
}

// Linux XP2 RVA 0x2c0ac80
Int Manager::CalculateDestinationYieldFromModifiers(CityID from, CityID to, Int yield,
                                                    Int resource, bool use_route) {
    if (yield == -1) return 0;
    return CalculateDestinationYieldsFromModifiers(from, to, resource, use_route, yield).at(yield);
}

// Linux XP2 RVA 0x2be3b70
Int Manager::CalculateTradeRouteOriginYield(CityID from, CityID to, Int yield, Int resource, bool skip_path) {
    if (from.owner == -1 || to.owner == -1) return 0;
    Int total = CalculateOriginYieldFromPotentialRoute(from, to, yield);
    total = add(total, CalculateOriginYieldFromAttachingResource(from, to, yield, resource));
    if (!skip_path) total = add(total, CalculateOriginYieldFromPath(from, to, yield));
    total = add(total, CalculateOriginYieldFromModifiers(from, to, yield, resource, !skip_path));
    const auto& r = lookup(players.at(from.owner).rates, yield);
    total = multiply(total, r.origin_multiplier);
    if (from.owner != to.owner) total = multiply(total, r.international_multiplier);
    return total;
}

// Linux XP2 RVA 0x2be4120
Int Manager::CalculateTradeRouteDestinationYield(CityID from, CityID to, Int yield,
                                                 Int resource, bool skip_path) {
    if (from.owner == -1 || to.owner == -1) return 0;
    Int total = CalculateDestinationYieldFromPotentialRoute(from, to, yield);
    total = add(total, CalculateDestinationYieldFromAttachingResource(from, to, yield, resource));
    if (!skip_path) total = add(total, CalculateDestinationYieldFromPath(from, to, yield));
    total = add(total, CalculateDestinationYieldFromModifiers(from, to, yield, resource, !skip_path));
    const auto& r = lookup(players.at(to.owner).rates, yield);
    // This branch compares complete city IDs, including on domestic routes.
    if (from != to) total = multiply(total, r.international_multiplier);
    return multiply(total, r.destination_multiplier);
}

// Linux XP2 RVA 0x2c0b670
Int Manager::CalculateYieldFromOutgoingRoutes(CityID key, Int yield) {
    return graph.CountOutgoingRoutesYield(*this, key, yield);
}

// Linux XP2 RVA 0x2c0b6c0
Int Manager::CalculateYieldFromIncomingRoutes(CityID key, Int yield) {
    return graph.CountIncomingRoutesYield(*this, key, yield);
}

void Manager::Bind(CityYields& yields) {
    const auto key = yields.state.key;
    yields.major_partners = CountOutgoingMajorTradingPartners(key);
    const auto* source = city(*this, key);
    yields.foreign_routes = source ? source->foreign_routes : 0;
    yields.outgoing_q8 = [this](CityID id, Int yield) { return CalculateYieldFromOutgoingRoutes(id, yield); };
    yields.incoming_q8 = [this](CityID id, Int yield) { return CalculateYieldFromIncomingRoutes(id, yield); };
}

} // namespace c6::trade
