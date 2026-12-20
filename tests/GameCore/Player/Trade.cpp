#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Trade/VertexToIndex.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Player/Trade.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Effects/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"

#include "Serialization/TradeGraphStream.hpp"
#include "PlayerArchiveFixture.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>

namespace Simulation::Test { void city_rates(); void trade_manager_stream(); }

namespace {
using namespace Simulation::Trade;
using Simulation::Trade::Path;
using Simulation::PlotCoord;
constexpr CityID home{0, 7}, local{0, 9}, foreign{1, 7}, abroad{1, 9};
constexpr UnitID trader{0, 262147};
constexpr Int production = 1, gold = 2;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::Trade::Manager game{map};
    GameCore::Player::Trade& p = game.players[0];
    GameCore::Player::Trade& q = game.players[1];

    Fixture() {
        p.Initialize(0, true, {game.yield_count, 10, 9});
        q.Initialize(1, true, {game.yield_count, 10, 9});
        game.gold = gold;
        p.met.insert(1);
        q.met.insert(0);
        p.capacity = q.capacity = 4;
        for (unsigned i = 0; i < game.map.GetPlotCount(); ++i) {
            p.revealed.insert(i);
            q.revealed.insert(i);
        }
        game.base_range = 8;
        p.units = {{trader, 0}};
        q.units = {{{1, 262147}, 4}};
        game.cities = {{home, 0}, {local, 2}, {foreign, 4}, {abroad, 6}};
        for (auto& c : game.cities) c.m_vbConstructedTradingPosts.resize(2);
    }
};

void ArchiveOwnership() {
    Simulation::Test::PlayerArchiveFixture sync;
    {
        GameCore::Player::Trade player(&sync);
        check(sync.active->owner == &player && sync.active->header.m_typeName == "Player::Trade" &&
              sync.fields.size() == 51 && sync.fields.front().name == "m_iOutgoingRouteCapacity" &&
              sync.fields.back().name == "m_iDomesticTradeDisabledCount", "trade archive members");
        player.Initialize(1, false, {3, 2, 1});
        player.Initialize(2, true, {3, 2, 1});
        player.ChangeOutgoingRouteCapacity(4);
        player.ChangeFlatYieldBonus(gold, -257);
        player.ChangeYieldForPlayer(gold, 63, 513);
        player.ChangeYieldForPlayer(gold, 64, 1);
        check(sync.value<int>("m_iOutgoingRouteCapacity") == 4 &&
              sync.value<PlayerRates::Column>("m_axFlatYieldBonus")[gold].raw == -257 &&
              sync.value<PlayerRates::Table>("m_axFlatYieldBonusPerPlayer")[63][gold].raw == 513 &&
              sync.active->GetID() == 0x230002, "live trade values and owner ID");
    }
    check(sync.valid && sync.detached && sync.ids == std::vector<std::uint64_t>{UINT32_MAX, 0x230002},
          "trade releases all 51 fields without an ID reset");
    GameCore::Trade::CityRouteInfo survivor;
    {
        GameCore::Trade::CityRouteInfo source;
        source.route.AdjustOriginYieldAmount(gold, -511);
        source.route.AdjustDestinationYieldAmount(gold, 123);
        survivor = source;
    }
    check(survivor.route.GetOriginYieldBonus(gold) == -511 &&
          survivor.route.GetDestinationYieldBonus(gold) == 123, "both arrays survive source destruction");
}

void route_records() {
    GameCore::Trade::Route r(3);
    check(r.id == -1 && r.turn == -1 && r.trader == UnitID{} && r.origin == no_city &&
          r.destination == no_city && r.resource == -1 && !r.resource_amount && !r.finalizing &&
          r.origin_bonus == eastl::vector<FixedPointT<8>>(3) && r.destination_bonus == eastl::vector<FixedPointT<8>>(3), "route definition count");
    r.Initialize(2, 4, trader, home, foreign, 3);
    r.SetResourceAttached(7, 12);
    r.SetFinalizing();
    r.origin_bonus[2].raw = -257;
    r.destination_bonus[0].raw = 513;
    GameCore::Trade::Route copy(r);
    r.origin_bonus[2].raw = r.destination_bonus[0].raw = 0;
    check(copy.id == 2 && copy.turn == 4 && copy.trader == trader && copy.origin == home &&
          copy.destination == foreign && copy.resource == 7 && copy.resource_amount == 12 &&
          copy.finalizing && copy.origin_bonus[2].raw == -257 && copy.destination_bonus[0].raw == 513,
          "route copy owns both yield arrays");
    GameCore::Trade::CityRouteInfo row;
    check(row.origin == no_city && row.destination == no_city && row.route.id == -1 &&
          row.route.origin_bonus == eastl::vector<FixedPointT<8>>(6), "default city record");
    check(&(row.route = copy) == &row.route, "route assignment returns destination");
    row.origin = local;
    row.destination = abroad;
    GameCore::Trade::CityRouteInfo other(row);
    GameCore::Trade::CityRouteInfo moved(std::move(row));
    check(other.origin == local && other.destination == abroad && other.route.origin == home &&
          other.route.destination == foreign && moved.origin == local && moved.destination == abroad &&
          moved.route.destination_bonus[0].raw == 513 && row.route.origin_bonus[2].raw == -257,
          "city records preserve both endpoint pairs and copy the route even on move");
    other.route.origin_bonus[2].raw = 3;
    check(&(row = other) == &row && &(moved = std::move(other)) == &moved &&
          other.route.origin_bonus[2].raw == 3 && moved.route.origin_bonus[2].raw == 3 &&
          row.route.origin_bonus[2].raw == 3 && copy.origin_bonus[2].raw == -257, "city record assignments");

    Fixture f;
    auto& graph = f.game.graph;
    graph.AddPath(local, abroad, {2, 6});
    graph.AddRoute(local, abroad, copy);
    GameCore::Trade::CityRouteInfo removed;
    check(graph.RemoveRouteByCityPair(local, abroad, removed) && removed.origin == local &&
          removed.destination == abroad && removed.route.origin == home && removed.route.destination == foreign,
          "graph removal retains the original route");
    bool ended = false;
    f.game.effects.ended = [&](const GameCore::Trade::Route& route, bool) { ended = route.origin == home && route.destination == foreign; };
    f.game.CleanupRemovedRoute(removed, false, 1);
    check(ended, "route end receives the stored payload");
}

void trader_state() {
    GameCore::Unit::Trade unit;
    check(unit.key == UnitID{} && unit.GetLastOriginTradeCity() == no_city &&
          unit.GetLastDestinationTradeCity() == no_city && unit.plunder_immunity == std::array<Int, 5>{},
          "unbound trade state");
    Fixture f;
    f.game.graph.AddPath(home, foreign, {0, 4});
    f.game.graph.AddRoute(home, foreign, {});
    unit.origin = home;
    unit.destination = foreign;
    check(f.game.HasOutgoingRoute(home, foreign, UnitID{}) && !unit.IsOnActiveRoute(&f.game),
          "a matching invalid ID cannot activate an unbound trade component");
    unit.Initialize(trader);
    unit.plot = 42;
    unit.SetActiveRoute(home, foreign, {});
    unit.IncrementPlunderImmunity(4);
    check(unit.GetLastOriginTradeCity() == home && unit.IsImmuneToPlunder(4), "fifth domain");
    GameCore::Unit::Trade copy;
    check(&(copy = std::move(unit)) == &copy && copy.key == trader && copy.GetLastOriginTradeCity() == home &&
          copy.GetLastDestinationTradeCity() == foreign && copy.IsImmuneToPlunder(4) &&
          unit.GetLastOriginTradeCity() == home && unit.IsImmuneToPlunder(4), "move preserves source values");
    copy.Reset();
    check(copy.GetLastOriginTradeCity() == no_city && copy.GetLastDestinationTradeCity() == no_city &&
          copy.key == trader && copy.plot == 42 && !copy.IsImmuneToPlunder(4), "reset retains parent");
    unit.Initialize({3, 1});
    check(unit.key == UnitID{3, 1} && !unit.IsImmuneToPlunder(4) &&
          unit.GetLastOriginTradeCity() == no_city && unit.GetLastDestinationTradeCity() == no_city,
          "initialize rebinds before reset");
}

void vertices() {
    check(Types::Indexing::uint64ToIndex::Hash(0x1234567887654321ULL) == 0x95511559u &&
          Types::Indexing::uint64ToIndex::Hash(~0ULL) == 0, "fold both hash words");
    Fixture f;
    auto& game = f.game;
    const GameCore::Trade::Vertex missing, empty(GameCore::Trade::Vertex::Kind::city), a(home), b(UnitID{0, 7}), tile(PlotCoord{3, 5});
    check(!missing.IsValid() && missing.GetPlayer() == -1 && empty.IsValid() && empty.AsCityID() == no_city,
          "validity checks only the tag");
    check(a == GameCore::Trade::Vertex(home) && a != b && a != GameCore::Trade::Vertex(foreign) && a != GameCore::Trade::Vertex(local) &&
          a.GetPlayer() == 0 && b.GetPlayer() == 0 && b.AsUnitID() == UnitID{0, 7} &&
          a.AsUnitID() == b.AsUnitID() && b.AsCityID() == home, "tagged equality and raw conversions");
    check(tile.AsPlotCoord() == PlotCoord{3, 5} && tile == GameCore::Trade::Vertex(GameCore::Trade::Vertex::Kind::plot, 3, 5) &&
          GameCore::Trade::Vertex(GameCore::Trade::Vertex::Kind::unit, 0x10002, -2).AsCityID() == CityID{2, UINT32_MAX - 1},
          "coordinate and component word widths");
    check(a.GetHash() == 0x83bd5402 && VertexToIndex::Hash(a) == 0x83bd5402 &&
          b.GetHash() == 0xa9bfce6b && tile.GetHash() == 0x6d7a5e21 &&
          GameCore::Trade::Vertex(UnitID{5, 0x80000001}).GetHash() == 0x2ad47c60 &&
          GameCore::Trade::Vertex(UnitID{9, 0x80000001}).GetHash() == 0x2ad47c60,
          "FNV byte order and sign extension consume high bits of both other fields");
    check(tile.GetPlayer(&game) == -1 && GameCore::Trade::Vertex(PlotCoord{3, -1}).GetPlayer(&game) == -1,
          "missing owner and off-map plot");
    game.plots[f.map.GetPlotIndex({3, 5})].owner = 2;
    game.plots[f.map.GetPlotIndex({5, 5})].owner = 1;
    check(tile.GetPlayer(&game) == 1 && GameCore::Trade::Vertex(PlotCoord{1, 5}).GetPlayer(&game) == 2,
          "plot ownership converts the stored axial coordinate to the target row");
    game.cities.front().m_vbConstructedTradingPosts[1] = true;
    check(a.HasActiveTradingPost(1, game) && !b.HasActiveTradingPost(1, game) &&
          !empty.HasActiveTradingPost(1, game), "only present city vertices have posts");
    f.p.war.insert(1);
    check(!a.HasActiveTradingPost(1, game), "war disables the post");

    auto& graph = game.graph;
    auto* mixed = graph.AddEdge(b, tile);
    check(mixed && graph.GetEdge(b, tile) == mixed && !graph.GetEdge(a, tile) && graph.Validate() &&
          graph.RemoveEdgeByID(mixed->GetID()) && graph.Validate(), "both indexes retain vertex tags");
}

void edge_state() {
    GameCore::Trade::Edge edge;
    const GameCore::Trade::Vertex from(home), to(foreign);
    check(edge.GetID() == -1 && !edge.IsValid() && !edge.origin.IsValid() && !edge.destination.IsValid() &&
          !edge.active && !edge.cursor && !edge.forward && !edge.starts && !edge.ends &&
          edge.path.empty() && !edge.GetAutoArchive().GetID(), "fresh edge");
    edge.Initialize(-1, from, to);
    check(!edge.IsValid(), "invalid edge ID");
    edge.Initialize(7, GameCore::Trade::Vertex{}, to);
    check(!edge.IsValid(), "missing origin");
    edge.Initialize(7, from, GameCore::Trade::Vertex{});
    edge.AddNewPath({3, 5});
    edge.AddNewRoute({});
    check(!edge.IsValid() && edge.AdvancePathToNextPlot() == -1 && !edge.cursor,
          "invalid endpoint stops a live edge");
    edge.Initialize(7, from, to);
    check(edge.IsValid() && edge.GetID() == 7 && edge.GetAutoArchive().GetID() == 0x7000dffffULL &&
          edge.active && edge.starts == 1 && edge.AdvancePathToNextPlot() == 5,
          "initialization replaces only ID, endpoints and archive identity");
    edge.route.origin_bonus = {FixedPointT<8>::FromRaw(17)};
    edge.AddNewPath({10, 11, 12});
    edge.route.SetFinalizing();
    GameCore::Trade::Edge copy(edge);
    edge.AddNewPath(edge.path);
    edge.route.origin_bonus[0].raw = 55;
    check(edge.path.empty() && copy.path == Path{10, 11, 12} && copy.cursor == 1 && copy.forward &&
          copy.starts == 1 && copy.active && copy.route.origin_bonus.size() == 1 && copy.route.origin_bonus[0].raw == 17 &&
          copy.origin == from && copy.destination == to && !copy.GetAutoArchive().GetID() &&
          !copy.route.finalizing && !copy.GetAutoArchive().variables[8].onDeltaDesync,
          "path clear precedes copy even on alias and edge copy owns its vectors");
    edge.Initialize(8, to, from);
    check(&edge.Assign(copy) == &edge && edge.GetID() == 7 && edge.path == copy.path &&
          edge.GetAutoArchive().GetID() == 0x8000dffffULL && edge.route.finalizing,
          "assignment retains archive binding and transient flag");
    edge.AttachAutoArchive();
    copy.RemoveCurrentRoute();
    check(&(edge = copy) == &edge && !edge.active && edge.ends == 1 &&
          edge.GetAutoArchive().GetID() == 0x7000dffffULL, "reattach and copy inactive history");
}

void player_state() {
    GameCore::Player::Trade unbound;
    check(unbound.GetPlayer() == -1 && unbound.archive_id == UINT32_MAX &&
          !unbound.capacity && !unbound.granted_civic[0] && unbound.GetOriginYieldModifier(gold) == 256,
          "unbound trade component starts reset");
    Fixture f;
    auto& p = f.p;
    check(p.GetPlayer() == 0 && f.q.GetPlayer() == 1 && f.q.archive_id == 0x230001,
          "participant trade component");
    check(!p.CountOutgoingRoutes(nullptr) && !p.CountOutgoingRoutes(&f.game), "no game or routes");
    check(f.game.StartRoute(p.units.front(), home, foreign, -1) &&
          p.CountOutgoingRoutes(&f.game) == 1 && !f.q.CountOutgoingRoutes(&f.game),
          "player counts active outgoing routes");
    p.ChangeImprovedRouteLevel(-2);
    p.ChangeImprovedRouteLevel(0);
    check(p.improved_level == -2, "improved route level is signed");
    p.RemoveForbidLandRouteInternational();
    p.AddForbidLandRouteDomestic();
    p.AddForbidLandRouteDomestic();
    p.RemoveForbidLandRouteDomestic();
    check(p.IsForbidLandRouteDomestic() && p.forbid_international_land == -1,
          "independent land restrictions");
    p.AddForbidLandRouteInternational();
    p.AddForbidLandRouteInternational();
    check(p.IsForbidLandRouteInternational(), "international restriction");
    p.SetGainTilesEnRouteRadius(-1);
    p.ChangeImmediateTradingPost(-1);
    check(!p.IsGainTilesEnRoute() && p.GetGainTilesEnRouteRadius() == -1 &&
          !p.IsImmediateTradingPost(), "nonpositive counters inactive");
    p.SetGainTilesEnRouteRadius(2);
    p.ChangeImmediateTradingPost(2);
    check(p.GetGainTilesEnRouteRadius() == 2 && p.IsGainTilesEnRoute() && p.IsImmediateTradingPost(),
          "radius assigned and immediate post count incremented");
    p.extra_range = p.extra_land = p.extra_water = p.last_capacity = p.progress_divisor = 1;
    p.granted_civic[63] = p.granted_tech[0] = true;
    p.free_civic = p.free_tech = p.meeting_capacity = 2;
    p.majors_disabled = p.minors_disabled = p.domestic_disabled = 3;
    p.anyone_trade_to_favor = p.anyone_plunder_favor = 3;
    p.rates.origin_multiplier[gold].raw = 1;
    p.rates.origin_improvement[5][gold].raw = 3;
    p.Reset({3, 2, 1});
    check(p.archive_id == 0x230000 && p.GetPlayer() == 0 && p.units.size() == 1 && p.met.contains(1)
          && p.CountOutgoingRoutes(&f.game) == 1, "reset preserves parent and world");
    check(!p.capacity && !p.last_capacity && !p.extra_range && !p.extra_land && !p.extra_water &&
          !p.improved_level && !p.immediate_post && !p.gain_radius && !p.progress_divisor &&
          !p.free_civic && !p.free_tech && !p.meeting_capacity && !p.majors_disabled &&
          !p.minors_disabled && !p.domestic_disabled && !p.forbid_domestic_land &&
          !p.forbid_international_land && !p.anyone_trade_to_favor && !p.anyone_plunder_favor &&
          !p.granted_civic[63] && !p.granted_tech[0] && p.rates.flat.size() == 3 && p.GetOriginYieldModifier(gold) == 256 &&
          p.definitions.yields == 3 && p.definitions.improvements == 2 && p.definitions.terrains == 1,
          "trade counters, boost flags and yield dimensions reset");
    p.capacity = 3;
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && p.capacity == 3 && p.GetPlayer() == 0,
          "uninitialize only clears archive ID");
    p.Initialize(2, false, {});
    check(p.GetPlayer() == 2 && p.archive_id == UINT32_MAX && !p.capacity, "nonparticipant reset");
}

void link(GameCore::Trade::Manager& game, CityID from, CityID to, Int id) {
    GameCore::Trade::Route route;
    route.Initialize(id, game.turn, {from.owner, 262147}, from, to, game.yield_count);
    game.graph.AddPath(from, to, {1, 3});
    game.graph.AddRoute(from, to, route);
}

void city_routes() {
    Fixture f;
    auto& g = f.game;
    const auto& c = g.cities[0];
    std::vector<Int> order;
    auto visit = [&](const GameCore::Trade::Route& route) { order.push_back(route.id); };
    c.IterateIncomingRoutes(nullptr, visit);
    g.graph.IterateIncomingRoutes(no_city, visit);
    check(order.empty() && !c.CountOutgoingRoutes(nullptr) && !c.CountIncomingRoutes(nullptr),
          "missing game and absent vertex");
    link(g, abroad, home, 7);
    link(g, home, abroad, 4);
    g.graph.AddPath(local, home, {3, 1});
    link(g, foreign, home, 3);
    check(g.CountOutgoingRoutes(home) == 1 && g.CountIncomingRoutes(home) == 2 &&
          c.CountOutgoingRoutes(&g) == 1 && c.CountIncomingRoutes(&g) == 2,
          "city counts skip paths without active routes");
    g.graph.IterateIncomingRoutes(home, visit);
    g.IterateIncomingRoutes(home, visit);
    c.IterateIncomingRoutes(&g, visit);
    check(order == std::vector<Int>{7, 3, 7, 3, 7, 3}, "incoming city adjacency order");
}

void restrictions() {
    Fixture f;
    auto& g = f.game;
    auto& p = f.p;
    constexpr CityID minor{2, 7}, dead{3, 7};
    g.players[2].major = false;
    g.players[3].alive = false;
    g.ever_alive = {3, 2, 0, 5, 1};
    link(g, foreign, home, 1);
    link(g, home, foreign, 2);
    link(g, home, local, 3);
    link(g, home, minor, 4);
    link(g, minor, home, 5);
    link(g, home, dead, 6);
    link(g, foreign, abroad, 7);
    g.DisableInternationalMajorsRoutesForPlayer(-1);
    g.DisableInternationalMinorsRoutesForPlayer(-1);
    g.DisableDomesticRoutesForPlayer(-1);
    std::vector<Int> ends;
    g.effects.ended = [&](const GameCore::Trade::Route& r, bool complete) {
        check(!complete && !g.HasOutgoingRoute(r.origin, r.destination), "inactive before cleanup");
        if (ends.empty())
            check(!g.HasOutgoingRoute(home, foreign) && !g.HasOutgoingRoute(foreign, home) &&
                  p.IsInternationalMajorsTradeDisabled(), "whole batch removed before first signal");
        ends.push_back(r.id);
    };
    p.ChangeInternationalMajorsTradeDisabledCount(g, -2);
    p.ChangeInternationalMajorsTradeDisabledCount(g, 2);
    check(!p.IsInternationalMajorsTradeDisabled() && ends.empty(), "negative to zero is permitted");
    p.units.front().plot = 3;
    p.ChangeInternationalMajorsTradeDisabledCount(g, 1);
    check(ends == std::vector<Int>{6, 2, 1} && p.units.front().plot == 0 &&
          g.HasOutgoingRoute(home, minor) && g.HasOutgoingRoute(home, local),
          "ever-alive major roster, outgoing then incoming and relocation");
    link(g, home, foreign, 8);
    p.ChangeInternationalMajorsTradeDisabledCount(g, 1);
    p.ChangeInternationalMajorsTradeDisabledCount(g, -2);
    check(g.HasOutgoingRoute(home, foreign) && !p.IsInternationalMajorsTradeDisabled(),
          "stacking and lifting restriction do not repeat cancellation");
    g.DisableInternationalMajorsRoutesForPlayer(0);
    p.ChangeInternationalMinorsTradeDisabledCount(g, 2);
    check(p.IsInternationalMinorsTradeDisabled() && ends == std::vector<Int>{6, 2, 1, 8, 4, 5},
          "nonmajor partner in both directions");
    p.ChangeInternationalMinorsTradeDisabledCount(g, -3);
    check(!p.IsInternationalMinorsTradeDisabled() && g.IsRouteAllowed(home, foreign, false),
          "negative count permits routes");
    link(g, minor, home, 9);
    g.DisableInternationalMinorsRoutesForPlayer(0);
    p.ChangeDomesticTradeDisabledCount(g, 1);
    check(p.IsDomesticTradeDisabled() && !g.IsRouteAllowed(home, local, true) &&
          ends == std::vector<Int>{6, 2, 1, 8, 4, 5, 9, 3} && g.HasOutgoingRoute(foreign, abroad),
          "domestic routes by owner");
    p.ChangeDomesticTradeDisabledCount(g, std::numeric_limits<Int>::max());
    check(!p.IsDomesticTradeDisabled() && g.IsRouteAllowed(home, local, true), "signed wrap");
    g.DisableDomesticRoutesForPlayer(1);
    check(ends.back() == 7, "other player domestic cancellation");
    link(g, local, foreign, 10);
    link(g, home, abroad, 11);
    std::vector<GameCore::Trade::CityRouteInfo> removed(1);
    g.graph.RemoveRoutesByPlayerPair(0, 1, removed);
    g.graph.RemoveRoutesByPlayerPair(0, 1, removed);
    check(removed.size() == 3 && removed[1].route.id == 10 && removed[2].route.id == 11 &&
          g.graph.GetPath(local, foreign) && g.graph.GetEdge(local, foreign)->ends == 1,
          "append active matches in edge order and retain paths");
    g.CleanupRemovedRoutes(removed, false, 7);
    check(ends.size() == 11 && ends[9] == 10 && ends[10] == 11, "cleanup in removal order");
}

void partners() {
    Fixture f;
    auto& g = f.game;
    constexpr CityID third{2, 7};
    g.players[2].major = true;
    link(g, foreign, home, 1);
    link(g, home, local, 2);
    link(g, home, third, 3);
    check(!g.CountOutgoingMajorTradingPartners(-1) && !g.CountOutgoingMajorTradingPartners(0),
          "invalid owner, reverse, domestic and stale destination");
    g.cities.push_back({third, 8});
    link(g, home, foreign, 4);
    link(g, local, abroad, 5);
    check(g.CountOutgoingMajorTradingPartners(0) == 2 &&
          f.p.CalcFavorPerTurnFromTradePartners(g, 0) == 0 &&
          f.p.CalcFavorPerTurnFromTradePartners(g, std::numeric_limits<Int>::max()) == -2,
          "distinct partners and wrapping favor");
    GameCore::Congress::Manager congress;
    auto& player = congress.players[0];
    player.id = 0;
    player.trade = -99;
    congress.routes = &g;
    congress.favor_per_partner = 3;
    check(player.GetDiplomaticFavorPerTurn(congress, false).value_q8 == 6 * 256,
          "whole trade favor enters Congress in Q8");
    f.q.major = false;
    g.players[2].alive = false;
    check(!f.p.CalcFavorPerTurnFromTradePartners(g, 3) &&
          !player.GetDiplomaticFavorPerTurn(congress, false).value_q8, "exclude minors and dead majors");
    f.q.major = true;
    g.CancelRoute(home, foreign);
    g.CancelRoute(local, abroad);
    check(!g.CountOutgoingMajorTradingPartners(0) && !player.GetDiplomaticFavorPerTurn(congress, true).value_q8,
          "inactive edges ignored");
}

void player_rates() {
    Fixture f;
    auto& p = f.p;
    auto& g = f.game;
    p.Reset({3, 5, 7});
    p.ChangeYieldBonusForProgressDifference(3);
    p.ChangeYieldBonusForProgressDifference(2);
    check(p.progress_divisor == 2, "progress divisor replaced");
    check(p.GetYieldPerFollowerReligion() == -1, "no follower religion");
    p.follower_religion = 7;
    check(p.GetYieldPerFollowerReligion() == 7, "majority religion");
    p.founded_religion = 3;
    check(p.GetYieldPerFollowerReligion() == 3, "founder takes precedence");
    g.foreign_post_gold = 2;
    g.own_post_gold = -1;
    p.ChangeFlatYieldBonus(gold, 1);
    p.ChangeFlatYieldBonus(3, -2);
    p.ChangeFlatYieldBonusForDomestic(gold, true, 2);
    p.ChangeFlatYieldBonusForDomestic(gold, false, -2);
    p.ChangeFlatYieldBonusForDomestic(3, true, -2);
    p.ChangePerSpecialtyDistrictYieldBonusForDomestic(gold, 3);
    p.ChangePerSpecialtyDistrictYieldBonusForDomestic(3, -2);
    p.ChangePerSpecialtyDistrictYieldBonusForInternational(gold, 4);
    p.ChangePerSpecialtyDistrictYieldBonusForInternational(3, -2);
    p.ChangeFlatYieldBonusForCulturalDominance(gold, 5);
    p.ChangeFlatYieldBonusForCulturalDominance(3, -2);
    p.ChangeFlatYieldBonusForInternational(gold, true, 6);
    p.ChangeFlatYieldBonusForInternational(gold, false, -6);
    p.ChangeFlatYieldBonusForInternational(3, true, -2);
    p.ChangeCityStateDistrictTradeRouteBonus(gold, 7);
    p.ChangeCityStateDistrictTradeRouteBonus(3, -2);
    p.ChangeOriginYieldForAllyRoute(gold, 8);
    p.ChangeOriginYieldForAllyRoute(3, -2);
    p.ChangeDestinationYieldForAllyRoute(gold, 9);
    p.ChangeDestinationYieldForAllyRoute(3, -2);
    p.ChangeOriginYieldForSuzerainRoute(gold, 10);
    p.ChangeOriginYieldForSuzerainRoute(3, -2);
    p.ChangeDestinationYieldForSuzerainRoute(gold, 11);
    p.ChangeDestinationYieldForSuzerainRoute(3, -2);
    p.ChangeFlatYieldBonusToOthers(gold, 12);
    p.ChangeFlatYieldBonusToOthers(3, -2);
    p.ChangeYieldPerTradingPostInForeignCity(gold, 13);
    p.ChangeYieldPerTradingPostInForeignCity(3, -2);
    p.ChangeYieldPerTradingPostInOwnCity(gold, 14);
    p.ChangeYieldPerTradingPostInOwnCity(3, -2);
    p.ChangeInternationalYieldModifier(gold, 15);
    p.ChangeInternationalYieldModifier(3, -2);
    p.ChangeOriginYieldModifier(gold, 16);
    p.ChangeOriginYieldModifier(3, -2);
    p.ChangeDestinationYieldModifier(gold, 17);
    p.ChangeDestinationYieldModifier(3, -2);
    p.ChangeYieldForPlayer(gold, 63, 18);
    p.ChangeYieldForPlayer(gold, 64, 42);
    p.ChangeYieldForPlayer(3, 63, -2);
    p.ChangeOriginYieldPerImprovementAtDestination(gold, 4, 19);
    p.ChangeOriginYieldPerImprovementAtDestination(gold, 5, 42);
    p.ChangeOriginYieldPerImprovementAtDestination(3, 4, -2);
    p.ChangeDestinationYieldPerImprovementAtDestination(gold, 4, 20);
    p.ChangeDestinationYieldPerImprovementAtDestination(gold, 5, 42);
    p.ChangeDestinationYieldPerImprovementAtDestination(3, 4, -2);
    p.ChangeInternationalYieldPerImprovementAtOrigin(gold, 4, 21);
    p.ChangeInternationalYieldPerImprovementAtOrigin(gold, 5, 42);
    p.ChangeInternationalYieldPerImprovementAtOrigin(3, 4, -2);
    p.ChangeYieldPerPathTile(gold, 22);
    p.ChangeYieldPerPathTile(3, -2);
    p.ChangeYieldPerFollower(gold, 23);
    p.ChangeYieldPerFollower(3, -2);
    p.ChangeOriginYieldPerTerrainForDomestic(gold, 6, 24);
    p.ChangeOriginYieldPerTerrainForDomestic(gold, 7, 42);
    p.ChangeOriginYieldPerTerrainForDomestic(3, 6, -2);
    p.ChangeDestinationYieldPerTerrainForDomestic(gold, 6, 25);
    p.ChangeDestinationYieldPerTerrainForDomestic(gold, 7, 42);
    p.ChangeDestinationYieldPerTerrainForDomestic(3, 6, -2);
    p.ChangeOriginYieldPerTerrainForInternational(gold, 6, 26);
    p.ChangeOriginYieldPerTerrainForInternational(gold, 7, 42);
    p.ChangeOriginYieldPerTerrainForInternational(3, 6, -2);
    p.ChangeDestinationYieldPerTerrainForInternational(gold, 6, 27);
    p.ChangeDestinationYieldPerTerrainForInternational(gold, 7, 42);
    p.ChangeDestinationYieldPerTerrainForInternational(3, 6, -2);
    p.ChangeFlatYieldBonusForCityState(gold, 28);
    p.ChangeFlatYieldBonusForCityState(3, -2);
    check(p.GetFlatYieldBonus(gold) == 1 &&
          p.GetFlatYieldBonus(-1) == 0, "flat");
    check(p.GetFlatYieldBonusForDomestic(gold, true) == 2 &&
          p.GetFlatYieldBonusForDomestic(gold, false) == -2 &&
          p.GetFlatYieldBonusForDomestic(-1, true) == 0, "domestic");
    check(p.GetPerSpecialtyDistrictYieldBonusForDomestic(gold) == 3 &&
          p.GetPerSpecialtyDistrictYieldBonusForDomestic(-1) == 0, "domestic_specialty");
    check(p.GetPerSpecialtyDistrictYieldBonusForInternational(gold) == 4 &&
          p.GetPerSpecialtyDistrictYieldBonusForInternational(-1) == 0, "international_specialty");
    check(p.GetFlatYieldBonusForCulturalDominance(gold) == 5 &&
          p.GetFlatYieldBonusForCulturalDominance(-1) == 0, "cultural");
    check(p.GetFlatYieldBonusForInternational(gold, true) == 6 &&
          p.GetFlatYieldBonusForInternational(gold, false) == -6 &&
          p.GetFlatYieldBonusForInternational(-1, true) == 0, "international");
    check(p.GetCityStateDistrictTradeRouteBonus(gold) == 7 &&
          p.GetCityStateDistrictTradeRouteBonus(-1) == 0, "city_state_district");
    check(p.GetOriginYieldForAllyRoute(gold) == 8 &&
          p.GetOriginYieldForAllyRoute(-1) == 0, "ally_origin");
    check(p.GetDestinationYieldForAllyRoute(gold) == 9 &&
          p.GetDestinationYieldForAllyRoute(-1) == 0, "ally_destination");
    check(p.GetOriginYieldForSuzerainRoute(gold) == 10 &&
          p.GetOriginYieldForSuzerainRoute(-1) == 0, "suzerain_origin");
    check(p.GetDestinationYieldForSuzerainRoute(gold) == 11 &&
          p.GetDestinationYieldForSuzerainRoute(-1) == 0, "suzerain_destination");
    check(p.GetFlatYieldBonusToOthers(gold) == 12 &&
          p.GetFlatYieldBonusToOthers(-1) == 0, "give_foreign");
    check(p.GetYieldPerTradingPostInForeignCity(gold, g) == 525 &&
          p.GetYieldPerTradingPostInForeignCity(-1, g) == 0, "foreign_post");
    check(p.GetYieldPerTradingPostInOwnCity(gold, g) == -242 &&
          p.GetYieldPerTradingPostInOwnCity(-1, g) == 0, "own_post");
    check(p.GetInternationalYieldModifier(gold) == 271 &&
          p.GetInternationalYieldModifier(-1) == 256, "international_multiplier");
    check(p.GetOriginYieldModifier(gold) == 272 &&
          p.GetOriginYieldModifier(-1) == 256, "origin_multiplier");
    check(p.GetDestinationYieldModifier(gold) == 273 &&
          p.GetDestinationYieldModifier(-1) == 256, "destination_multiplier");
    check(p.GetYieldForPlayer(gold, 63) == 18 &&
          !p.GetYieldForPlayer(gold, 64) &&
          !p.GetYieldForPlayer(gold, -1) &&
          p.GetYieldForPlayer(-1, 63) == 0, "per_player");
    check(p.GetOriginYieldPerImprovementAtDestination(gold, 4) == 19 &&
          !p.GetOriginYieldPerImprovementAtDestination(gold, 5) &&
          !p.GetOriginYieldPerImprovementAtDestination(gold, -1) &&
          p.GetOriginYieldPerImprovementAtDestination(-1, 4) == 0, "origin_improvement");
    check(p.GetDestinationYieldPerImprovementAtDestination(gold, 4) == 20 &&
          !p.GetDestinationYieldPerImprovementAtDestination(gold, 5) &&
          !p.GetDestinationYieldPerImprovementAtDestination(gold, -1) &&
          p.GetDestinationYieldPerImprovementAtDestination(-1, 4) == 0, "destination_improvement");
    check(p.GetInternationalYieldPerImprovementAtOrigin(gold, 4) == 21 &&
          !p.GetInternationalYieldPerImprovementAtOrigin(gold, 5) &&
          !p.GetInternationalYieldPerImprovementAtOrigin(gold, -1) &&
          p.GetInternationalYieldPerImprovementAtOrigin(-1, 4) == 0, "local_improvement");
    check(p.GetYieldPerPathTile(gold) == 22 &&
          p.GetYieldPerPathTile(-1) == 0, "path_tile");
    check(p.GetYieldPerFollower(gold) == 23 &&
          p.GetYieldPerFollower(-1) == 0, "per_follower");
    check(p.GetOriginYieldPerTerrainForDomestic(gold, 6) == 24 &&
          !p.GetOriginYieldPerTerrainForDomestic(gold, 7) &&
          !p.GetOriginYieldPerTerrainForDomestic(gold, -1) &&
          p.GetOriginYieldPerTerrainForDomestic(-1, 6) == 0, "origin_domestic_terrain");
    check(p.GetDestinationYieldPerTerrainForDomestic(gold, 6) == 25 &&
          !p.GetDestinationYieldPerTerrainForDomestic(gold, 7) &&
          !p.GetDestinationYieldPerTerrainForDomestic(gold, -1) &&
          p.GetDestinationYieldPerTerrainForDomestic(-1, 6) == 0, "destination_domestic_terrain");
    check(p.GetOriginYieldPerTerrainForInternational(gold, 6) == 26 &&
          !p.GetOriginYieldPerTerrainForInternational(gold, 7) &&
          !p.GetOriginYieldPerTerrainForInternational(gold, -1) &&
          p.GetOriginYieldPerTerrainForInternational(-1, 6) == 0, "origin_international_terrain");
    check(p.GetDestinationYieldPerTerrainForInternational(gold, 6) == 27 &&
          !p.GetDestinationYieldPerTerrainForInternational(gold, 7) &&
          !p.GetDestinationYieldPerTerrainForInternational(gold, -1) &&
          p.GetDestinationYieldPerTerrainForInternational(-1, 6) == 0, "destination_international_terrain");
    check(p.GetFlatYieldBonusForCityState(gold) == 28 &&
          p.GetFlatYieldBonusForCityState(-1) == 0, "city_state");
    check(p.rates.flat.size() == 3 && p.rates.origin_improvement.size() == 5 &&
          p.rates.origin_domestic_terrain.size() == 7 && p.rates.per_player.size() == 64,
          "invalid writes leave table dimensions unchanged");
    p.ChangeFlatYieldBonus(gold, std::numeric_limits<Int>::max());
    check(p.GetFlatYieldBonus(gold) == std::numeric_limits<Int>::min(), "Q8 addition wraps");
    p.Reset({3, 5, 7});
    check(p.GetOriginYieldModifier(gold) == 256 && p.GetDestinationYieldModifier(gold) == 256 &&
          p.GetInternationalYieldModifier(gold) == 256 && !p.GetYieldPerFollower(gold) &&
          !p.GetYieldForPlayer(gold, 63), "unit factors and cleared rates after reset");
}

namespace rel = Simulation::Religion;
struct NoEffects final : rel::Effects {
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
};

void follower_yield() {
    NoEffects effects;
    Fixture f;
    GameCore::Game::Religion religion{f.map, effects};
    GameCore::Player::Religion owner{0};
    rel::ReligionStats stats{owner, religion};
    Simulation::City city{3, 0};
    rel::CityView origin{city, owner, {0, 0}};
    GameCore::City::Religion faith{&origin};
    std::array cities{&faith};
    religion.ever_alive_cities = cities;
    f.p.religion = &stats;
    f.p.ChangeYieldPerFollower(gold, 11);
    f.game.cities[0].followers = {{1, 2}, {3, 1}};
    const auto amount = [&] { return f.game.CalculateOriginYieldFromModifiers(home, local, gold, -1, false); };
    check(f.p.GetYieldPerFollowerReligion() == -1 && !amount(), "no majority in live cities");
    faith.SetMajorityReligion(1);
    check(f.p.GetYieldPerFollowerReligion() == 1 && amount() == 22, "live majority selects followers");
    religion.religions.Edit().push_back({3, 0, {0, 0}});
    check(f.p.GetYieldPerFollowerReligion() == 3 && amount() == 11, "live founding overrides majority");
}

void player_events() {
    Fixture f;
    auto& g = f.game;
    auto& p = f.p;
    auto& q = f.q;
    auto& third = g.players[2];
    third.Initialize(2, true, {});
    Int reports = 0;
    g.effects.report_capacity = [&](Int id) {
        check(id == 0 && p.capacity == 6 + 2 * reports, "capacity written before report");
        ++reports;
    };
    p.OnPlayersMet(g, &p, &q);
    p.ChangeTradeRouteCapacityIncreaseOnMeeting(3);
    p.ChangeTradeRouteCapacityIncreaseOnMeeting(-1);
    check(p.GetTradeRouteCapacityIncreaseOnMeeting() == 2, "meeting counter");
    p.OnPlayersMet(g, &p, nullptr);
    p.OnPlayersMet(g, nullptr, &p);
    p.OnPlayersMet(g, &third, &q);
    q.major = false;
    p.OnPlayersMet(g, &p, &q);
    p.OnPlayersMet(g, &q, &p);
    check(!reports && p.capacity == 4, "only major meetings involving owner grant capacity");
    q.major = true;
    p.OnPlayersMet(g, &p, &q);
    p.OnPlayersMet(g, &q, &p);
    check(reports == 2 && p.capacity == 8, "both meeting orders");

    std::string order;
    g.route_prereq_eras = {-1, 3, 4, 4};
    g.effects.has_capability = [&](std::uint32_t hash) {
        check(hash == 0x1ea085e4u, "route upgrade capability");
        order += 'C';
        return reports == 2;
    };
    p.OnPlayerEraChanged(g, &p, 4);
    g.effects.upgrade_routes = [&](Int id) {
        check(id == 0, "upgrade owner");
        order += 'U';
    };
    g.effects.notify_upgrade = [&](Int id, Int route) {
        check(id == 0 && route == 2, "first matching route only");
        order += 'N';
    };
    p.OnPlayerEraChanged(g, nullptr, 4);
    p.OnPlayerEraChanged(g, &q, 4);
    p.OnPlayerEraChanged(g, &p, 5);
    p.OnPlayerEraChanged(g, &p, -1);
    check(order.empty(), "missing map, wrong owner or no route prerequisite");
    p.OnPlayerEraChanged(g, &p, 4);
    reports = 0;
    p.OnPlayerEraChanged(g, &p, 3);
    check(order == "UCNUC", "upgrade before optional notification");
}

void post_boosts() {
    Fixture f;
    auto& g = f.game;
    auto& p = f.p;
    GameCore::Game::Techs techs;
    techs.definitions = {{50, 0}};
    Simulation::Test::SetResearchNodes(techs, {{0}});
    techs.iteration = {GameCore::TechTypes{0}};
    techs.eras = {{0, {0}}};
    techs.boosts = {{0, 50}};
    GameCore::Game::Culture culture;
    culture.definitions = {{30, 0}};
    Simulation::Test::SetResearchNodes(culture, {{0}});
    culture.iteration = {GameCore::CivicTypes{0}};
    culture.eras = {{0, {0}}};
    culture.boosts = {{0, 50}};
    GameCore::Player::Techs technology{techs};
    GameCore::Player::Culture civics{culture};
    Simulation::Research::ResearchEffects science;
    Simulation::Civics::CivicEffects civic;
    civics.effects = &civic;
    Simulation::Research::BoostWorld world{techs, culture};
    world.player = [&](Int id) {
        check(id == 0, "trading post grant recipient");
        return Simulation::Research::BoostPlayer{technology, civics, science};
    };
    GameCore::Random random;
    random.Initialize(1);
    g.gameplay = &random;
    g.boosts = &world;
    std::string order;
    science.boost = [&](Simulation::Research::BoostReport event, Int, Int, Int source) {
        if (event != Simulation::Research::BoostReport::triggered) return;
        check(source == 8 && !p.granted_tech[1] && !p.granted_civic[1], "tech grant before flags");
        order += 'T';
    };
    civic.boost = [&](Simulation::Civics::BoostReport event, Int, Int, Int source) {
        if (event != Simulation::Civics::BoostReport::triggered) return;
        check(source == 8 && p.granted_tech[1] && !p.granted_civic[1], "civic after tech flag");
        order += 'C';
    };
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.trade.emplace(g, 0);
    auto tech_bonus = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>(live, nullptr);
    auto civic_bonus = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustFreeCivicBoostFirstTradingPostEachCiv>(live, nullptr);
    auto& values = live.definition->arguments;
    check(tech_bonus->Apply(live.recipient, 0) &&
          civic_bonus->Apply(live.recipient, 0) && !p.GetFreeTechBoostFirstTradingPostEachCiv() &&
          !p.GetFreeCivicBoostFirstTradingPostEachCiv(), "absent Amount defaults to zero");
    p.ChangeFreeTechBoostFirstTradingPostEachCiv(1);
    p.ChangeFreeCivicBoostFirstTradingPostEachCiv(2);
    values.emplace_back("Amount", "-1.25");
    check(tech_bonus->Initialize(live.params) && tech_bonus->Apply(live.recipient, 0) && p.GetFreeTechBoostFirstTradingPostEachCiv() == -1 &&
          p.GetFreeCivicBoostFirstTradingPostEachCiv() == 2 && tech_bonus->SupportsRemove() && tech_bonus->Remove(live.recipient, 0),
          "negative tech amount rounds down and leaves civic count intact");
    check(civic_bonus->Initialize(live.params) && civic_bonus->Apply(live.recipient, 0) && !p.GetFreeCivicBoostFirstTradingPostEachCiv() &&
          p.GetFreeTechBoostFirstTradingPostEachCiv() == 1 && civic_bonus->SupportsRemove() && civic_bonus->Remove(live.recipient, 0),
          "negative civic amount rounds down and leaves tech count intact");
    p.ChangeFreeTechBoostFirstTradingPostEachCiv(-1);
    p.ChangeFreeCivicBoostFirstTradingPostEachCiv(-2);
    values.front().value = "1.5";
    check(tech_bonus->Initialize(live.params) && civic_bonus->Initialize(live.params) && tech_bonus->Apply(live.recipient, 0) &&
          civic_bonus->Apply(live.recipient, 0) && civic_bonus->Apply(live.recipient, 0) && civic_bonus->Remove(live.recipient, 0), "stacked first-post grants");
    check(p.GetFreeTechBoostFirstTradingPostEachCiv() == 1 &&
          p.GetFreeCivicBoostFirstTradingPostEachCiv() == 1, "independent boost counts");
    GameCore::City::Trade invalid{{64, 4}};
    p.OnTradePostToBeCreated(g, nullptr, 0);
    p.OnTradePostToBeCreated(g, &invalid, 0);
    p.OnTradePostToBeCreated(g, &g.cities[0], 0);
    p.OnTradePostToBeCreated(g, &g.cities[2], 1);
    f.q.city_state = true;
    p.OnTradePostToBeCreated(g, &g.cities[2], 0);
    check(!random.calls && !p.granted_tech[1] && !p.granted_civic[1],
          "excluded posts consume neither flags nor RNG");
    f.q.city_state = false;
    p.ChangeImmediateTradingPost(1);
    check(g.StartRoute(p.units.front(), home, foreign, -1), "start with immediate post");
    check(order == "TC" && p.granted_tech[1] && p.granted_civic[1] && g.cities[2].m_vbConstructedTradingPosts[0] &&
          random.calls == 2 && random.seed == 2524885223u &&
          technology.progress_q8[0] == 25 * 256 && civics.progress_q8[0] == 15 * 256,
          "post grants through research and civics with shared gameplay RNG");
    technology.ReverseBoost(techs, 0);
    civics.ReverseBoost(culture, 0);
    p.OnTradePostToBeCreated(g, &g.cities[3], 0);
    check(random.calls == 2 && !technology.boost_triggered[0] && !civics.boost_triggered[0],
          "another city of the same player cannot grant again");
    g.players[63].Initialize(63, true, {});
    GameCore::City::Trade another{{63, 3}};
    check(tech_bonus->Remove(live.recipient, 0) && p.granted_tech[1], "removing a bonus preserves grant history");
    culture.iteration.clear();
    p.OnTradePostToBeCreated(g, &another, 0);
    check(!p.granted_tech[63] && p.granted_civic[63] && random.calls == 2,
          "an empty candidate pool still consumes its flag");
    check(tech_bonus->Apply(live.recipient, 0), "restore tech bonus");
    techs.iteration.clear();
    p.OnTradePostToBeCreated(g, &another, 0);
    check(p.granted_tech[63] && random.calls == 2, "tech eligibility can be enabled separately");
}

void graph() {
    Fixture f;
    auto& g = f.game.graph;
    auto& e = *g.AddEdge(home, foreign);
    check(g.EditEdge(home, foreign) == &e && !g.AddEdge(home, foreign) && g.next_id == 1, "unique edge");
    g.AddRoute(home, foreign, {});
    check(!g.EditRoute(home, foreign), "no route without a path");
    g.AddPath(foreign, home, {4, 3, 0});
    check(*g.GetPath(foreign, home) == Path{4, 3, 0}, "add path creates edge");
    GameCore::Trade::Route r;
    r.Initialize(42, 10, trader, home, foreign, 3);
    check(r.id == 42 && r.turn == 10 && r.trader == trader && r.destination == foreign &&
          r.origin == home && r.origin_bonus == eastl::vector<FixedPointT<8>>(3), "initialize directed route");
    r.AdjustOriginYieldAmount(2, 21);
    r.AdjustOriginYieldAmount(-1, 7);
    r.AdjustDestinationYieldAmount(2, -10);
    r.AdjustDestinationYieldAmount(3, 7);
    check(r.GetOriginYieldBonus(2) == 21 && r.GetDestinationYieldBonus(2) == -10 &&
          r.GetOriginYieldBonus(-1) == 0 && r.GetDestinationYieldBonus(3) == 0, "independent slots");
    r.AdjustOriginYieldAmount(2, std::numeric_limits<Int>::max());
    check(r.GetOriginYieldBonus(2) == std::numeric_limits<Int>::min() + 20, "32 bit wrap");
    r.finalizing = true;
    r.Initialize(1, 11, trader, home, foreign, 6);
    check(r.origin_bonus == eastl::vector<FixedPointT<8>>(6) && r.destination_bonus == eastl::vector<FixedPointT<8>>(6) && !r.finalizing, "reset");
    e.AddNewPathFromCacheResult(f.map, {{1, 0}});
    check(!g.GetPath(home, foreign), "discard short cache result");
    e.AddNewPathFromCacheResult(f.map, {{4, 0}, {-1, -1}, {3, 0}, {0, 0}});
    check(*g.GetPath(home, foreign) == Path{0, 3, 4} && !g.GetRoute(home, foreign) &&
          e.AdvancePathToNextPlot() == -1, "reverse cache and ignore invalid nodes");
    e.AddNewRoute(r);
    e.AddNewRoute({});
    check(e.starts == 1 && e.cursor == 0 && e.forward && e.active, "duplicate insertion ignored");
    check(g.GetEdge(home, foreign) == &e && g.GetEdge(foreign, home) != &e && g.GetRoute(home, foreign)->id == 1,
          "directed edge lookup");
    check(g.HasRoute(home, foreign) && !g.HasRoute(foreign, home) && g.HasRoute(home, foreign, trader) &&
          !g.HasRoute(home, foreign, {1, trader.id}), "trader identity includes owner");
    check(g.CountOutgoingRoutes(home) == 1 && g.CountIncomingRoutes(foreign) == 1 &&
          !g.CountIncomingRoutes(home), "directional active counts");
    check(e.AdvancePathToNextPlot() == 3 && e.AdvancePathToNextPlot() == 4 && e.forward &&
          e.AdvancePathToNextPlot() == 3 && !e.forward && e.AdvancePathToNextPlot() == 0 &&
          e.AdvancePathToNextPlot() == 3 && e.forward, "reverse only on departure from endpoint");
    GameCore::Trade::CityRouteInfo removed;
    check(!g.RemoveRouteByCityPair(foreign, home, removed) && removed.route.id == -1, "absent direction");
    check(g.RemoveRouteByCityPair(home, foreign, removed) && removed.route.id == 1 && !e.active &&
          e.path.size() == 3 && e.ends == 1 && e.cursor == 1, "removal leaves cached path");
    e.RemoveCurrentRoute();
    check(e.ends == 1 && !g.CountIncomingRoutes(foreign), "inactive no-op");
    g.AddRoute(home, foreign, r);
    check(g.EditRoute(home, foreign) == &e.route, "edit active route");
    e.RemoveCurrentRoute();
    check(e.starts == 2 && e.ends == 2 && e.cursor == 0, "replacement resets path index");
}

void graph_indexes() {
    Fixture f;
    auto& game = f.game;
    auto& g = game.graph;
    const GameCore::Trade::Vertex a(home), b(foreign);
    check(a.city == home && b.city == foreign && g.Validate() && !g.jobs && !g.next_id,
          "city vertex owner and local id survive conversion");
    auto* edge = g.AddEdge(home, foreign);
    check(edge && g.EditEdge(0) == edge && !g.EditEdge(-1) && g.EditEdge(a, b) == edge &&
          g.GetEdge(a, b) == edge && g.EditEdge(home, foreign) == edge && !g.AddEdge(a, b) &&
          !g.HasPath(home, foreign) && g.Validate(), "both adjacency tables populated once");
    g.AddPath(home, foreign, {0, 1, 4});
    g.AddPath(local, abroad, {2, 3, 6});
    check(g.HasPath(home, foreign) && !g.HasPath(foreign, home), "directed path");
    GameCore::Trade::Route route;
    route.Initialize(19, 1, trader, home, foreign, 6);
    route.AdjustOriginYieldAmount(gold, 131);
    g.AddRouteToCity(home, foreign, route);
    link(game, foreign, home, 23);
    check(g.HasRouteToCity(home, foreign) && g.HasRouteToCity(home, foreign, trader) &&
          !g.HasRouteToCity(home, foreign, {1, trader.id}) && !g.HasRouteToCity(local, abroad),
          "route wrappers compare both unit components");
    check(g.EditRoute(a, b) == &edge->route && g.GetRoute(a, b) == game.EditRoute(home, foreign) &&
          game.GetRoute(home, foreign) == &edge->route && !game.GetRoute(local, abroad),
          "all graph and manager views share the live route");
    auto& preview = game.CreateTempRoute(home, local, -1);
    check(game.GetTempRoute(home, local) == &preview && !game.GetTempRoute(local, home),
          "preview lookup is directed");
    std::vector<Int> seen;
    auto visit = [&](const GameCore::Trade::Route& r) { seen.push_back(r.id); };
    g.IterateRoutes(visit);
    game.IterateRoutes(visit);
    check(seen == std::vector<Int>{19, 23, 19, 23}, "all active directions without previews or cache");
    check(g.CountOutgoingRoutes(a) == 1 && g.CountIncomingRoutes(b) == 1 &&
          g.CountOutgoingRoutes(home) == 1 && g.CountIncomingRoutes(foreign) == 1 &&
          g.CountOutgoingRoutesYield(game, a, gold) == 131 &&
          g.CountOutgoingRoutesYield(game, home, gold) == 131 &&
          g.CountIncomingRoutesYield(game, b, gold) == 131 &&
          g.CountIncomingRoutesYield(game, foreign, gold) == 131, "city and vertex yield queries");
    check(g.CountRouteToCityStarts(home, foreign) == 1 && g.CountRouteStarts(a, b) == 1 &&
          !g.CountRouteToCityCompletions(home, foreign) && !g.CountRouteCompletions(a, b) &&
          !g.CountRouteToCityStarts(local, home), "start history");
    edge->RemoveCurrentRoute();
    check(g.CountRouteToCityCompletions(home, foreign) == 1 && g.CountRouteCompletions(a, b) == 1 &&
          !g.CountRouteToCityCompletions(local, home), "retained history after cancellation");
    check(!g.RemoveEdgeByID(8) && g.RemoveEdgeByID(1) && !g.EditEdge(1) && g.EditEdge(2) &&
          !g.GetEdge(local, abroad) && g.Validate() && g.next_id == 3,
          "middle removal preserves other indexed records and high water mark");
    auto* reverse = g.EditEdge(2);
    g.by_id[2] = edge;
    check(!g.Validate(), "wrong id mapping");
    g.by_id[2] = reverse;
    g.outgoing[a].Erase(b);
    check(!g.Validate(), "missing outgoing edge");
    g.outgoing[a].Set(b, edge);
    g.incoming[b].Set(a, reverse);
    check(!g.Validate(), "incoming edge points to wrong direction");
    g.incoming[b].Set(a, edge);
    g.incoming[a].Set(a, edge);
    check(!g.Validate(), "extra incoming mapping");
    g.incoming[a].Erase(a);
    g.outgoing[a].Set(a, edge);
    check(!g.Validate(), "extra outgoing mapping");
    g.outgoing[a].Erase(a);
    g.edges.emplace_back();
    check(!g.Validate(), "unregistered allocation");
    g.Initialize();
    check(g.Validate() && !g.next_id && g.edges.empty() && g.jobs, "initialize empty graph and jobs");
    g.AddEdge(a, b);
    g.Clear();
    check(g.jobs && g.edges.empty() && !g.next_id && g.Validate(), "clear keeps job list");
    g.AddEdge(a, b);
    g.Uninitialize();
    check(!g.jobs && g.edges.empty() && !g.next_id && g.Validate(), "uninitialize frees job list");
}

void graph_archives() {
    using GameCore::Trade::Edge;
    using GameCore::Trade::Vertex;
    Fixture source;
    auto& original = source.game;
    original.graph.next_id = 17;
    original.graph.AddPath(home, foreign, {0, 1, 3, 4});
    check(original.StartRoute(source.p.units.front(), home, foreign, -1), "live route for archive");
    auto* saved = original.graph.EditEdge(17);
    check(saved && saved->AdvancePathToNextPlot() == 1, "advance live route before capture");
    saved->route.SetResourceAttached(1, 7);
    saved->route.AdjustOriginYieldAmount(gold, -257);
    saved->route.AdjustDestinationYieldAmount(production, 513);
    saved->route.SetFinalizing();

    GameCore::AI::ValueManager definitions{};
    definitions.resources.resize(2);
    definitions.resources[1].hash = 0xf0001234;
    const std::array<std::uint32_t, 6> yields{101, 102, 103, 104, 105, 106};
    std::stringstream bytes;
    Serialization::OStream out{bytes, definitions, yields};
    const Vertex arbitrary(Vertex::Kind(0x8123), -4, 8);
    std::stringstream vertexBytes;
    Serialization::OStream writer{vertexBytes, definitions, yields};
    Serialization::IStream reader{vertexBytes, definitions, yields};
    Vertex decoded;
    check(&(writer << arbitrary) == &writer &&
          vertexBytes.str() == std::string("\1\0\0\0\x23\x81\xff\xff\xfc\xff\xff\xff\10\0\0\0", 16) &&
          &(reader >> decoded) == &reader && decoded.kind == arbitrary.kind && decoded.city == arbitrary.city,
          "vertex signed tag and payload words");
    saved->Write(out);
    const auto wire = bytes.str();
    check(wire.size() == 222 && wire[0] == 3 && wire[8] == 4 &&
          wire.substr(28, 4) == std::string("\x34\x12\x00\xf0", 4) &&
          wire[156] == 1 && wire[165] == 4 && wire[190] == 1 && wire[206] == 1,
          "edge and route versions, resource hash, active byte, path count and vertex offsets");
    bytes.put('!');
    Serialization::IStream in{bytes, definitions, yields};
    Edge round_trip;
    round_trip.Initialize(9, {}, {});
    round_trip.Read(in);
    check(bytes.get() == '!' && round_trip.GetAutoArchive().GetID() == 0x9000dffffULL &&
          round_trip.GetID() == 17 && !round_trip.route.finalizing && round_trip.route.trader == trader &&
          round_trip.origin == Vertex(home) && round_trip.destination == Vertex(foreign) &&
          round_trip.route.origin_bonus == saved->route.origin_bonus &&
          round_trip.route.destination_bonus == saved->route.destination_bonus,
          "versioned edge stream preserves binding and excludes transient finalization");

    Fixture receiver;
    auto& game = receiver.game;
    auto& graph = game.graph;
    check(graph.m_syncArchive.GetID() == 0xcffff && graph.m_syncArchive.debug_full_payload_delta_union &&
          graph.m_syncArchive.variables.at(0).value == &graph.next_id, "graph counter has its own archive");
    graph.AddPath(foreign, home, {4, 2, 0});
    auto* reverse = graph.EditEdge(0);
    auto& reverse_archive = reverse->GetAutoArchive();
    FAutoArchiveHeader header{0x55000dffffULL, "Trade::Edge"};
    // The host supplies the archive fields without the edge save version.
    bytes.seekg(4);
    auto* archive = game.CreateEdge(header, in);
    auto* edge = graph.EditEdge(17);
    check(bytes.get() == '!' && edge && graph.Validate() && !graph.EditEdge(85) &&
          graph.next_id == 1 && !game.next_id && archive == &edge->GetAutoArchive() &&
          archive->owner == edge && !archive->GetID() && archive->variables.size() == 10 &&
          archive->variables[8].value == &edge->origin && archive->variables[9].value == &edge->destination,
          "creation uses payload ID, returns permanent archive and leaves counters and header binding alone");
    auto* live = game.EditRoute(home, foreign);
    check(live == &edge->route && live->resource == 1 && live->resource_amount == 7 &&
          live->GetOriginYieldBonus(gold) == -257 && live->GetDestinationYieldBonus(production) == 513 &&
          game.HasOutgoingRoute(home, foreign, trader) && game.HasActiveRoute(3) &&
          edge->cursor == 1 && edge->forward && edge->starts == 1 && !edge->ends,
          "decoded edge drives live route, trader and path queries");
    check(!game.DestroyEdge(header) && graph.Validate(), "missing archive ID leaves indexes intact");
    const auto* path = game.GetExistingPath(home, foreign);
    edge->destination = Vertex(abroad);
    reverse->destination = Vertex(local);
    check(!graph.Validate(), "endpoint delta precedes reindex");
    archive->NotifyDeltaDesync(9);
    check(graph.Validate() && !game.HasExistingPath(home, foreign) && game.GetExistingPath(home, abroad) == path &&
          graph.CountIncomingRoutes(abroad) == 1 && !graph.CountIncomingRoutes(foreign) &&
          game.GetRoute(home, abroad) == live && graph.GetEdge(foreign, local) == reverse &&
          !graph.GetEdge(foreign, home), "one callback repairs all active and inactive endpoints");
    edge->origin = Vertex(local);
    archive->NotifyDeltaDesync(8);
    check(graph.Validate() && !graph.CountOutgoingRoutes(home) && graph.CountOutgoingRoutes(local) == 1 &&
          game.GetRoute(local, abroad) == live && live->origin == home && live->destination == foreign &&
          edge->AdvancePathToNextPlot() == 3 && saved->cursor == 1,
          "retarget keeps route payload and independent path progress");
    graph.AddPath(home, local, {0, 2});
    check(game.DestroyEdge(reverse_archive.getHeader()) && !game.HasExistingPath(foreign, local) &&
          graph.EditEdge(17) == edge && &edge->GetAutoArchive() == archive && graph.Validate(),
          "unrelated free retains archive and live edge addresses");
    header.m_id = 0x1100ab0007ULL;
    check(game.DestroyEdge(header) && !game.DestroyEdge(header) && !game.HasActiveRoute(3) &&
          !game.GetRoute(local, abroad) && !game.HasExistingPath(local, abroad) && graph.Validate() &&
          graph.next_id == 2 && game.HasExistingPath(home, local), "destroy uses component ID alone and drops path");
    std::istringstream short_body(bytes.str().substr(4, 12));
    Serialization::IStream truncated{short_body, definitions, yields};
    bool failed = false;
    try {
        graph.CreateEdge(header, truncated);
    } catch (const std::runtime_error&) {
        failed = true;
    }
    check(failed && graph.Validate() && graph.edges.size() == 1 && graph.next_id == 2,
          "incomplete archive load leaves graph unchanged");
}

void graph_removals() {
    Fixture f;
    auto& game = f.game;
    auto& g = game.graph;
    link(game, home, foreign, 11);
    link(game, local, abroad, 12);
    link(game, foreign, home, 13);
    link(game, abroad, foreign, 14);
    GameCore::Trade::CityRouteInfo removed;
    g.RemoveRouteByUnit({2, trader.id}, removed);
    check(removed.route.id == -1, "absent trader leaves output untouched");
    g.RemoveRouteByUnit(trader, removed);
    check(removed.route.id == 11 && !g.HasRoute(home, foreign) && g.HasRoute(local, abroad),
          "unit removes first active match only");
    std::vector<GameCore::Trade::CityRouteInfo> batch{removed};
    g.RemoveRoutesByCity(home, batch);
    check(batch.size() == 2 && batch[1].route.id == 13 && !g.HasRoute(foreign, home), "remove incoming city match");
    g.RemoveRoutesByPlayer(0, batch);
    check(batch.size() == 3 && batch[2].route.id == 12 && g.HasRoute(abroad, foreign), "player endpoint removal");
    g.RemoveRoutesByPlayer(1, batch);
    check(batch.size() == 4 && batch.back().route.id == 14 && g.HasPath(abroad, foreign) && g.Validate(),
          "domestic route removed once and paths retained");
}

void lifecycle() {
    Signals events;
    {
        Simulation::Map::LiveCityMap map{8, 6, false, false};
        auto manager = GameCore::Trade::Manager::CreateComponent(map);
        check(!manager->parent && &manager->map == &map, "factory creates a detached trade graph");
        manager->Initialize(&events);
    }
    check(events.war_declared.Empty() && events.city_destroyed.Empty() &&
          events.unit_destroyed.Empty() && events.player_destroyed.Empty(), "destructor releases all subscriptions");
    {
        Fixture f;
        auto& g = f.game;
        check(!g.next_id && g.temporary.empty() && !g.signals, "manager constructor");
        g.Initialize(static_cast<GameCore::Game::IInstance*>(nullptr));
        g.SubscribeToSignals();
        g.UnsubscribeFromSignals();
        link(g, home, foreign, 1);
        g.OnUnitDestroyed(&f.p.units[0]);
        g.OnCityDestroyed(&g.cities[0]);
        g.OnPlayerDestroyed(&f.p);
        check(g.HasOutgoingRoute(home, foreign), "no destruction processing without game");
        g.CreateTempRoute(home, local, -1);
        g.next_id = 30;
        g.Initialize(&events);
        check(g.graph.edges.empty() && g.graph.jobs && !g.next_id && g.CountTempRoutes() == 1 &&
              !events.war_declared.Empty() && !events.city_destroyed.Empty() &&
              !events.unit_destroyed.Empty() && !events.player_destroyed.Empty(), "four subscriptions");
        g.UnsubscribeFromSignals();
        check(events.war_declared.Empty() && events.unit_destroyed.Empty() &&
              events.city_destroyed.Empty() && events.player_destroyed.Empty(), "detach all");
        g.SubscribeToSignals();
        link(g, foreign, home, 3);
        link(g, home, foreign, 2);
        link(g, local, home, 4);
        std::vector<Int> ended;
        g.effects.ended = [&](const GameCore::Trade::Route& r, bool complete) {
            check(!complete && !g.HasOutgoingRoute(foreign, home) && !g.HasOutgoingRoute(home, foreign),
                  "war deactivates both directions before cleanup");
            ended.push_back(r.id);
        };
        g.OnWarDeclared(nullptr, &f.q, 0, false);
        g.OnWarDeclared(&f.p, nullptr, 0, false);
        check(ended.empty(), "missing war participant");
        events.war_declared.Emit(&f.p, &f.q, 9, true);
        check(ended == std::vector<Int>{2, 3} && g.HasOutgoingRoute(local, home),
              "declaring player first, domestic route remains");
        g.next_id = 88;
        g.Reset();
        check(g.signals == &events && !events.war_declared.Empty() && !g.next_id && g.graph.jobs &&
              g.graph.edges.empty() && g.CountTempRoutes() == 1 && ended.size() == 2,
              "reset retains game, external roster and previews");
        g.effects.ended = {};
        link(g, home, foreign, 5);
        g.OnWarDeclared(&f.p, &f.q, -1, false);
        check(!g.HasOutgoingRoute(home, foreign), "direct war dispatch");
        link(g, home, foreign, 6);
        g.Uninitialize();
        check(!g.graph.jobs && !g.next_id && g.graph.edges.empty() && events.war_declared.Empty() &&
              g.CountTempRoutes() == 1, "teardown preserves previews");
        g.Initialize(&events);
    }
    check(events.war_declared.Empty() && events.city_destroyed.Empty() &&
          events.player_destroyed.Empty() && events.unit_destroyed.Empty(), "destructor disconnects listeners");
}

void destruction() {
    Fixture f;
    Signals events;
    auto& g = f.game;
    g.Initialize(&events);
    auto& u = f.p.units.front();
    check(g.StartRoute(u, home, foreign, -1), "start for unit destruction");
    u.plot = 1;
    Int ended = 0;
    g.effects.ended = [&](const GameCore::Trade::Route&, bool complete) {
        check(!complete, "destruction cancels");
        ++ended;
    };
    events.uninitializing = true;
    events.unit_destroyed.Emit(&u);
    events.city_destroyed.Emit(&g.cities[0]);
    events.player_destroyed.Emit(&f.p);
    events.uninitializing = false;
    g.OnUnitDestroyed(nullptr);
    g.OnCityDestroyed(nullptr);
    g.OnPlayerDestroyed(nullptr);
    f.p.scratch = true;
    g.OnUnitDestroyed(&u);
    f.p.scratch = false;
    f.p.observer = true;
    g.OnUnitDestroyed(&u);
    f.p.observer = false;
    u.definition = false;
    g.OnUnitDestroyed(&u);
    u.definition = true;
    u.trader = false;
    g.OnUnitDestroyed(&u);
    u.trader = true;
    check(!ended && u.IsOnActiveRoute(&g), "teardown, missing objects and excluded units ignored");
    events.unit_destroyed.Emit(&u);
    g.OnUnitDestroyed(&u);
    check(ended == 1 && !u.IsOnActiveRoute(&g) && u.plot == 1 && g.cities[2].m_iNumForeignRoutesPassingThrough == 0,
          "destroyed unit cleaned once without relocation");
    link(g, home, local, 10);
    link(g, foreign, home, 11);
    link(g, abroad, foreign, 12);
    g.cities[0].delayed_death = true;
    f.p.units.push_back({{0, 23}, 0});
    f.p.units.push_back({{0, 24}, 0});
    f.p.units.back().trader = false;
    g.cities.push_back({{0, 10}, 42}); // tied with local
    g.cities.push_back({{0, 11}, 43});
    g.cities.back().delayed_death = true;
    std::vector<std::uint32_t> resets;
    g.effects.reset_operations = [&](UnitID id) { resets.push_back(id.id); };
    events.city_destroyed.Emit(&g.cities[0]);
    check(ended == 3 && g.HasOutgoingRoute(abroad, foreign) && f.p.units[0].plot == 2 &&
          f.p.units[1].plot == 2 && !f.p.units[1].can_move && f.p.units[2].plot == 0 &&
          resets == std::vector<std::uint32_t>{trader.id, 23},
          "city cleanup then idle trader evacuation, first closest living city wins");
    f.p.units[1].plot = 2;
    g.cities[4].delayed_death = true;
    g.OnCityDestroyed(&g.cities[1]);
    check(f.p.units[1].plot == 2 && resets.size() == 2, "no alternate city");
    events.player_destroyed.Emit(&f.q);
    check(ended == 4 && !g.HasOutgoingRoute(abroad, foreign), "player cleanup");
    link(g, local, foreign, 13);
    g.OnPlayerDestroyed(&f.q);
    check(ended == 5 && g.graph.Validate(), "direct player destruction removes incoming route");
}

void recorded_interruption() {
    namespace dip = Simulation::Diplomacy;
    Fixture f;
    auto& game = f.game;
    Signals events;
    game.Initialize(&events);
    auto& u = f.p.units.front();
    const auto from = f.map.GetPlotIndex(18, 11);
    const auto to = f.map.GetPlotIndex(16, 7);
    game.cities = {{home, from}, {foreign, to}};
    u.plot = from;
    f.p.capacity = 1;
    // Open land and range are synthetic. Compare the two unit positions in
    // linux-trade-war/native-1/action/route-round-{0,1}/after-unit-0-262147.bin.
    for (unsigned i = 0; i < game.map.GetPlotCount(); ++i) f.p.revealed.insert(i);
    game.base_range = 8;
    check(game.StartRoute(u, home, foreign, -1), "international trip for war interruption");
    MakeTradeRoute order{from, to, 1};
    order.Update(game, u);
    check(game.map.GetPlotXY(u.plot) == PlotCoord{18, 10} && u.IsOnActiveRoute(&game),
          "archived pre-war position");

    GameCore::Random random;
    random.Initialize(846759088);
    random.calls = 603;
    random.SetSynchronous(true);
    game.gameplay = &random;
    GameCore::Player::Treasury money{0};
    Simulation::TreasuryInputs income;
    GameCore::Player::Resources stock{Simulation::Economic{100}, {}};
    GameCore::Player::Diplomacy players[2];
    GameCore::Game::DiplomaticRelations relations{2};
    const std::array<Int, 2> alive{0, 1};
    Simulation::Deals::Treaties treaties{relations, {}, {}, alive};
    Simulation::Deals::Context context;
    context.treaties = &treaties;
    context.turn = game.turn;
    for (auto id : alive) {
        players[id].player = id;
        relations.players[id] = &players[id];
        context.players.emplace(id, Simulation::Deals::Player{money, income, stock});
    }
    dip::WarContext world{context};
    world.declared = [&](Int first, Int second, dip::Id type, bool joint) {
        check(relations.IsAtWar(first, second), "relation established before trade signal");
        game.players.at(first).war.insert(second);
        game.players.at(second).war.insert(first);
        events.war_declared.Emit(&game.players.at(first), &game.players.at(second), Int(type), joint);
    };
    players[0].DeclareWarOn(1, dip::War::formal, false, false, false, world);
    check(u.IsOnActiveRoute(&game), "rejected declaration leaves route active");
    players[0].DeclareWarOn(1, dip::War::surprise, false, true, false, world);
    check(game.map.GetPlotXY(u.plot) == PlotCoord{18, 11} && !u.IsOnActiveRoute(&game) &&
          game.graph.HasPath(home, foreign) && game.cities[1].m_iNumForeignRoutesPassingThrough == 0,
          "archived post-war position, retained path and passing count cleanup");
    check(random.seed == 846759088 && random.calls == 603 && random.resets == 0 && random.sync == 1,
          "unchanged gameplay RNG in both archived stages");
}

void road_queries() {
    Fixture f;
    auto& g = f.game;
    auto& graph = g.graph;
    const Path path{0, 1, 2};
    check(!g.IsInstantRoadPlacement(0) && !g.IsInstantRoadPlacement(-1), "no instant placement");
    g.road_placement = {{5, 21}, {2, 16}, {6, -5}};
    g.plots[0].road = 5;
    g.plots[1].road = 2;
    g.plots[1].pillaged = true;
    g.plots[2].road = 4;
    check(!g.CheckRoadAlongPath({}) && !g.CheckRoadAlongPath({0, -1}) &&
          !g.CheckRoadAlongPath({0, 3}) && !g.CheckRoadAlongPath({2}) &&
          g.CheckRoadAlongPath(path) == 16, "missing road stops, missing definition skips, pillage ignored");
    graph.AddPath(home, local, path);
    check(g.BestPathConnectingValue(home, local) == 16 && !g.BestPathConnectingValue(local, home),
          "cached directed path only");
    g.plots[0].road = 6;
    check(g.BestPathConnectingValue(home, local) == -5, "signed minimum includes start");
    check(!graph.HasActiveRoute(1) && !g.GetPlotRouteConnectivity({1, 0}), "untraveled cache");
    GameCore::Trade::Route route;
    route.Initialize(4, 1, trader, home, local, 6);
    graph.AddRouteToCity(home, local, route);
    auto* e = graph.EditEdge(home, local);
    check(graph.HasActiveRoute(0) && g.HasActiveRoute(1) && g.HasActiveRoute(*f.map.GetPlot(1)) &&
          g.HasActiveRoute(PlotCoord{2, 0}) && !g.HasActiveRoute(3) &&
          !graph.GetPlotRouteConnectivity(g, {0, 0}), "active path ahead of cursor");
    e->AdvancePathToNextPlot();
    check(g.GetPlotRouteConnectivity({0, 0}) == (10ull << 60) && !g.GetPlotRouteConnectivity({1, 0}),
          "first outward leg includes only departed plots");
    e->AdvancePathToNextPlot();
    check(graph.GetPlotRouteConnectivity(g, {1, 0}) == (1ull << 42) &&
          !g.GetPlotRouteConnectivity({2, 0}), "west to east turn encoded");
    e->AdvancePathToNextPlot();
    check(g.GetPlotRouteConnectivity({2, 0}) == (13ull << 60), "return path includes destination");
    e->RemoveCurrentRoute();
    check(!g.HasActiveRoute(0) && g.GetPlotRouteConnectivity({1, 0}) == (3ull << 42) &&
          g.GetPlotRouteConnectivity({2, 0}) == (5ull << 60), "inactive route history");
    e->path = {8, 1, 9};
    check(!g.GetPlotRouteConnectivity({1, 0}), "identical directions omitted");
    for (auto index : e->path) g.plots[index].portal.emplace();
    std::vector<Int> sources;
    g.effects.portal_source = [&](Int first, Int second) {
        sources.push_back(first);
        return second == 1 ? 0 : 2;
    };
    check(g.GetPlotRouteConnectivity({1, 0}) == (3ull << 42) && sources == std::vector<Int>{8, 1},
          "directed portal pairs substitute the first portal's shared-area source");
}

void batch_yields() {
    Fixture f;
    auto& g = f.game;
    g.yield_count = 3;
    const Amounts zero(3);
    g.cities[0].districts[1] = 2;
    g.cities[1].districts[1] = 1;
    g.cities[2].districts[1] = 2;
    g.district_rows = {{1, gold, 0.25f, 0.5f, 1.25f}, {1, production, -0.1f, 1, 2},
                       {1, production, 0.5f, 0, 0}, {1, -1, 3, 3, 3}, {1, 3, 3, 3, 3}};
    check(g.CalculateOriginYieldsFromPotentialRoute(home, local) == Amounts{0, 460, 256} &&
          g.CalculateOriginYieldsFromPotentialRoute(home, foreign) == Amounts{0, 1228, 768} &&
          g.CalculateOriginYieldsFromPotentialRoute(no_city, local) == zero,
          "all district yields, duplicate and invalid rows, signed fractions");
    check(g.CalculateDestinationYieldsFromPotentialRoute(home, foreign) == zero &&
          g.CalculateOriginYieldsFromAttachingResource(home, foreign, 5) == zero &&
          g.CalculateDestinationYieldsFromAttachingResource(home, local, -1) == zero &&
          g.CalculateDestinationYieldsFromPath(home, foreign) == zero &&
          g.CalculateOriginYieldsFromPath(home, no_city) == zero, "zero vectors sized by definitions");
    g.cities[1].m_vbConstructedTradingPosts[0] = true;
    g.cities[2].m_vbConstructedTradingPosts[0] = true;
    f.p.rates.foreign_post[gold].raw = 7;
    f.p.rates.own_post[gold].raw = 3;
    f.p.rates.path_tile[production].raw = -47;
    g.plots[1].water = true;
    g.plots[1].multiple_domains = true;
    f.p.revealed = {0, 1, 2, 3, 4};
    g.efficiency = {0, 0, 0, 2, 256};
    check(g.CalculateOriginYieldsFromPath(home, foreign) == Amounts{0, -512, 316},
          "one cold search shared across path yields");
    g.graph.AddPathToCity(home, foreign, {0, 1, 2, 3, 4});
    g.efficiency.max_ratio_q8 = 64;
    check(g.CalculateOriginYieldsFromPath(home, foreign) == Amounts{0, -512, 202},
          "cached path and efficiency cap");
    Amounts total{std::numeric_limits<Int>::max(), 4, 5};
    Add(total, {1, -1});
    check(total == Amounts{std::numeric_limits<Int>::min(), 3, 5}, "add wraps on the common prefix");
    Add(total, {0, 2, 1, 4});
    check(total == Amounts{std::numeric_limits<Int>::min(), 5, 6}, "longer source truncated");
    g.district_rows.clear();
    f.p.rates.Reset(f.p.definitions);
    auto& p = f.p.rates;
    auto& q = f.q.rates;
    p.origin_multiplier[production].raw = 257;
    p.international_multiplier[production].raw = 384;
    q.international_multiplier[production].raw = 257;
    q.destination_multiplier[production].raw = 384;
    g.effects.preview = [&](GameCore::Trade::Route& r) { r.AdjustOriginYieldAmount(production, 257); };
    check(g.CalculateTradeRouteOriginYields(home, foreign, -1, true) == zero &&
          g.CalculateTradeRouteDestinationYields(home, foreign, -1, true) == zero &&
          g.temporary.empty(), "skip suppresses preview");
    check(g.CalculateTradeRouteOriginYields(home, foreign, -1, false) == Amounts{0, 387, 0} &&
          g.CalculateTradeRouteDestinationYields(home, foreign, -1, false) == Amounts{0, 386, 0} &&
          g.CalculateTradeRouteDestinationYield(home, foreign, production, -1, false) == 387 &&
          g.CountTempRoutes() == 1, "batch destination factor precedes international factor");
    check(g.CalculateTradeRouteDestinationYields(home, local, -1, false) == Amounts{0, 257, 0} &&
          g.CalculateTradeRouteDestinationYield(home, local, production, -1, false) == 385,
          "batch compares owners, single yield compares complete city ids");
    p.flat[production].raw = 100;
    check(g.CalculateTradeRouteOriginYields(home, no_city, -1, false)[production] == 150 &&
          g.CalculateTradeRouteDestinationYields(no_city, foreign, -1, false) == zero,
          "invalid owner clearing falls through to modifier calculation");
    const ModifierCounts counts{g.cities[0], g.cities[2]};
    g.cities[0].specialties = 3;
    g.cities[0].strategic = 4;
    g.cities[0].luxury = 5;
    g.cities[0].bonus = 6;
    g.cities[2].specialties = 7;
    g.cities[2].strategic = 8;
    g.cities[2].luxury = 9;
    check(counts.OriginSpecialties() == 3 && counts.OriginStrategic() == 4 &&
          counts.OriginLuxury() == 5 && counts.OriginBonus() == 6 && counts.DestinationSpecialties() == 7 &&
          counts.DestinationStrategic() == 8 && counts.DestinationLuxury() == 9,
          "seven origin modifier queries distinguish endpoints and resource classes");
}

void pressure() {
    Fixture f;
    auto& g = f.game;
    GameCore::City::Religion a, b;
    a.SetMajorityReligion(3);
    b.SetMajorityReligion(5);
    g.cities[0].religion = &a;
    g.cities[2].religion = &b;
    g.pressure_origin = 1.25f;
    g.pressure_destination = 2.5f;
    NoEffects effects;
    GameCore::Game::Religion religion{f.map, effects};
    GameCore::Player::Religion first{0}, second{1};
    rel::ReligionStats first_stats{first, religion}, second_stats{second, religion};
    f.p.religion = &first_stats;
    f.q.religion = &second_stats;
    first.ChangeSpreadTradeRoutePressureOriginModifier(33);
    first.ChangeSpreadTradeRoutePressureDestinationModifier(-33);
    second.ChangeSpreadTradeRoutePressureOriginModifier(50);
    check(g.CalculateOriginReligiousPressureFromPotentialRoute(home, foreign, 5) == 425 &&
          g.CalculateDestinationReligiousPressureFromPotentialRoute(home, foreign, 3) == 429 &&
          !g.CalculateOriginReligiousPressureFromPotentialRoute(home, foreign, 3) &&
          !g.CalculateDestinationReligiousPressureFromPotentialRoute(home, foreign, 5),
          "opposite majority, both modifiers belong to the route owner, signed truncation");
    check(g.CalculateOriginReligiousPressureFromPotentialRoute(no_city, foreign, 5) == 320 &&
          !g.CalculateDestinationReligiousPressureFromPotentialRoute(no_city, foreign, 3) &&
          !g.CalculateOriginReligiousPressureFromPotentialRoute(home, no_city, 3), "missing player or city");
    check(!g.TradePressure(a, b, 3, false), "no pressure without active edge");
    link(g, home, foreign, 1);
    link(g, foreign, home, 2);
    check(g.TradePressure(a, b, 3, false) == 429 && g.TradePressure(a, b, 3, true) == 480,
          "two routes can exert pressure in the same direction");
    a.SetMajorityReligion(5);
    check(!g.TradePressure(a, b, 3, true), "live majority change");
}

void activation() {
    Fixture f;
    auto& g = f.game;
    auto& graph = g.graph;
    auto& u = f.p.units.front();
    int reports = 0;
    u.SetActiveRoute(home, no_city, [&](UnitID) { ++reports; });
    check(reports == 0 && u.origin == no_city && !u.IsOnActiveRoute(&g), "invalid active pair");
    u.SetActiveRoute(home, foreign, [&](UnitID id) {
        check(id == trader && u.destination == foreign, "unit state before event");
        ++reports;
    });
    check(reports == 1 && !u.IsOnActiveRoute(nullptr) && !u.IsOnActiveRoute(&g), "stale route pair");
    check(g.StartRoute(u, home, foreign, -1) && u.IsOnActiveRoute(&g), "active trader");
    g.UpdatePathsForIdleTrader(u);
    graph.UpdatePaths(g, home, -1);
    graph.UpdatePaths(g, {0, 999}, 0);
    check(!graph.GetPath(home, local) && !graph.GetEdge(home, abroad),
          "active, invalid owner and missing city skip cache");
    graph.UpdatePaths(g, home, 0);
    check(graph.GetPath(home, local) && graph.GetPath(home, abroad) &&
          graph.GetEdge(home, abroad), "inactive edges use live path search");
    f.q.alive = false;
    graph.UpdatePathsFromCity(g, home);
    check(graph.GetPath(home, local), "alive cities only");
    f.p.revealed.clear();
    graph.UpdatePathsFromCity(g, home);
    check(graph.GetPath(home, local), "failed refresh preserves cached path");
    f.q.alive = true;
    f.p.revealed.clear();
    for (unsigned i = 0; i < g.map.GetPlotCount(); ++i) f.p.revealed.insert(i);
    GameCore::Unit::Trade idle{{0, 4}, 0};
    g.UpdatePathsForIdleTrader(idle);
    f.p.units.push_back(idle);
    f.p.units.push_back(idle);
    idle.plot = 4;
    f.p.units.push_back(idle);
    idle.plot = 0;
    idle.delayed_death = true;
    f.p.units.push_back(idle);
    idle.delayed_death = false;
    idle.definition = false;
    f.p.units.push_back(idle);
    idle.definition = true;
    idle.trader = false;
    f.p.units.push_back(idle);
    g.DoTurnActivate(0);
    check(g.graph.GetPath(home, local) && g.graph.GetPath(home, abroad), "each eligible trader refreshes city paths");
    g.effects.available_capacity = [&](Int owner) {
        check(owner == 0 && f.p.last_capacity == 1, "capacity report before write");
        f.p.capacity = 3;
        ++reports;
    };
    f.p.capacity = 1;
    g.CheckCapacityNotification(0);
    check(reports == 1 && f.p.last_capacity == 1, "full capacity suppresses report");
    f.p.capacity = 2;
    g.CheckCapacityNotification(0);
    g.CheckCapacityNotification(0);
    check(reports == 2 && f.p.last_capacity == 3, "reread capacity after notification");
    f.p.capacity = 0;
    g.CheckCapacityNotification(0);
    check(reports == 2 && f.p.last_capacity == 0, "decrease without report");
}

void eligibility() {
    Fixture f;
    auto& g = f.game;
    auto& u = f.p.units.front();
    check(!g.IsRouteAllowed(home, home, true) && !g.IsRouteAllowed(home, no_city, true), "invalid endpoints");
    f.p.domestic_disabled = true;
    check(!g.IsRouteAllowed(home, local, false), "domestic embargo");
    f.p.capacity = 0;
    check(!g.CanStartRoute(home, foreign, false) && g.CanStartRoute(home, foreign, true), "ignore capacity");
    f.p.capacity = 4;
    f.p.met.clear();
    check(!g.IsRouteAllowed(home, foreign, false), "unmet");
    f.p.met.insert(1);
    f.p.war.insert(1);
    check(!g.IsRouteAllowed(home, foreign, false), "war");
    f.p.war.clear();
    f.q.major = false;
    f.q.majors_disabled = true;
    check(!g.IsRouteAllowed(home, foreign, false), "one major");
    f.q.majors_disabled = false;
    f.p.minors_disabled = true;
    check(!g.IsRouteAllowed(home, foreign, false), "one minor");
    f.p.minors_disabled = false;
    f.p.revealed.erase(4);
    check(!g.IsRouteAllowed(home, foreign, false), "major needs destination revealed");
    f.p.major = false;
    check(g.IsRouteAllowed(home, foreign, false), "minor only needs origin");
    f.p.revealed.erase(0);
    check(!g.IsRouteAllowed(home, foreign, false), "origin required");
    f.p.revealed = {0, 4, 6};
    f.p.major = f.q.major = true;
    check(!g.HasAnyPath(home, foreign) && !g.CanStartRouteWithResource(home, foreign, -1), "missing path");
    for (unsigned i = 0; i < g.map.GetPlotCount(); ++i) f.p.revealed.insert(i);
    check(g.HasAnyPath(home, foreign) && !g.CanStartRouteWithResource(home, foreign, 0),
          "resource rejected after live path search");
    check(!g.StartRoute(u, home, foreign, 4) && g.graph.edges.empty() &&
          g.next_id == 0 && u.origin == no_city, "invalid resource rejected before route creation");
    check(g.StartRoute(u, home, foreign, -1) && !g.StartRoute(u, home, foreign, -1) &&
          g.HasAnyPath(home, foreign), "cached path and duplicate rejection");
    GameCore::Unit::Trade other{{0, 12}, 0};
    check(g.StartRoute(other, home, abroad, -1) && g.CountOutgoingRoutes(0) == 2 &&
          g.CountOutgoingRoutesTo(home, 1) == 2 && g.CountOutgoingMajorTradingPartners(home) == 1 &&
          g.CountOutgoingMajorTradingPartners(no_city) == 0, "distinct partner count");
    f.q.alive = false;
    check(!g.CountOutgoingMajorTradingPartners(home), "exclude dead major");
    check(g.HasOutgoingRoute(home, foreign) && g.HasOutgoingRoute(home, foreign, trader) &&
          !g.HasOutgoingRoute(home, foreign, other.key), "manager direction and unit");

    Fixture cold;
    auto& missing = cold.game;
    missing.base_range = 0;
    missing.land_refuel = missing.water_refuel = 0;
    bool signalled = false;
    missing.effects.started = [&](const GameCore::Trade::Route&) { signalled = true; };
    auto& idle = cold.p.units.front();
    check(!missing.StartRoute(idle, home, local, -1) && !signalled && !missing.next_id &&
          idle.origin == no_city && idle.destination == no_city && !missing.graph.GetPath(home, local),
          "unreachable destination is rejected before route creation");
}

void expiration() {
    Fixture f;
    auto& g = f.game;
    auto& u = f.p.units.front();
    auto& a = g.cities[0];
    auto& b = g.cities[2];
    g.economic = Simulation::Economic(50);
    g.base_duration = 5;
    g.era_change = 3;
    check(g.GetEarliestEndTurnForRoute(10) == 13, "scale and floor separately");
    g.era_change = -12;
    check(g.GetEarliestEndTurnForRoute(10) == 11, "one turn minimum");
    g.era_change.reset();
    check(g.GetEarliestEndTurnForRoute(10) == 12, "optional era row");
    std::string order;
    g.effects.active_route = [&](UnitID) { check(!u.IsOnActiveRoute(&g), "before insert"); order += 'U'; };
    g.effects.resource = [&](Int resource, CityID from, CityID to) {
        check(resource == -1 && (from == home ? to == foreign : to == home), "resource reversal");
        check(u.IsOnActiveRoute(&g) == (from == home) && b.m_iNumForeignRoutesPassingThrough == 0, "resource timing");
        order += from == home ? 'S' : 'E';
    };
    g.effects.started = [&](const GameCore::Trade::Route&) { check(b.m_iNumForeignRoutesPassingThrough == 1, "start after count"); order += 'A'; };
    g.effects.creating_post = [&](CityID id, Int owner) {
        check(owner == 0 && !u.IsOnActiveRoute(&g) && b.m_iNumForeignRoutesPassingThrough == 1, "posts before path decrement");
        order += id == home ? 'H' : 'D';
    };
    g.effects.post_changed = [&](CityID id, Int owner, bool value) {
        check(value && (id == home ? a : b).m_vbConstructedTradingPosts[owner], "post visible during signal");
        order += 'P';
    };
    g.effects.notify_post = [&](CityID, Int) { order += 'N'; };
    g.effects.ended = [&](const GameCore::Trade::Route&, bool success) {
        check(u.plot == 0 && !b.m_iNumForeignRoutesPassingThrough, "end follows relocation");
        order += success ? 'Y' : 'X';
    };
    g.plots[3].road = 2;
    g.effects.connectivity = [&](Int plot) { check(plot == 3, "only roads"); order += 'R'; };
    g.effects.reset_operations = [&](UnitID) { order += 'M'; };
    g.StartRoute(u, home, foreign, -1);
    u.plot = 3;
    g.ExpireRoute(home, foreign);
    g.ExpireRoute(home, foreign);
    check(order == "USAHPNDPNEMYR", "ordered expiration");
    check(!u.can_move && b.HasActiveTradingPost(0, g) && !b.HasInactiveTradingPost(0, g) &&
          !b.HasActiveTradingPost(-1, g) && !b.HasInactiveTradingPost(2, g), "active post bounds");
    f.q.war.insert(0);
    check(!b.HasActiveTradingPost(0, g) && b.HasInactiveTradingPost(0, g), "war makes post inactive");
    b.SetHasConstructedTradingPost(0, true, &g);
    b.SetHasConstructedTradingPost(-1, false, &g);
    b.SetHasConstructedTradingPost(1, true, nullptr);
    check(order == "USAHPNDPNEMYR" && b.m_vbConstructedTradingPosts[1], "no duplicate signal");
    order.clear();
    g.StartRoute(u, home, foreign, -1);
    g.ExpireRoute(home, foreign);
    check(order == "USAEYR", "no replacement of existing posts");
    order.clear();
    g.StartRoute(u, home, foreign, -1);
    g.CancelRoute(home, foreign);
    g.CancelRoute(home, foreign);
    check(order == "USAEXR", "cancellation bypasses posts");
    GameCore::Trade::CityRouteInfo bad;
    g.CleanupRemovedRoute(bad, true, 0);
    check(order == "USAEXR", "invalid cleanup refused");
    g.UpdateCitiesAlongPath({0, 2, 4, 4, -1, 7}, 0, 8);
    check(a.m_iNumForeignRoutesPassingThrough == 0 && b.m_iNumForeignRoutesPassingThrough == 2, "clamp per plot, preserve repeats");
    b.ChangeNumForeignRoutesPassingThrough(-9);
    check(b.m_iNumForeignRoutesPassingThrough == 0, "foreign count lower bound");
    GameCore::Trade::CityRouteInfo cancelled;
    cancelled.origin = home;
    cancelled.destination = foreign;
    cancelled.route.Initialize(77, 1, trader, home, foreign, 6);
    u.plot = 3;
    g.effects.ended = {};
    order.clear();
    g.CleanupRemovedRoute(cancelled, false, 1);
    check(order == "ER" && u.plot == 3, "cleanup with relocation disabled");
}

void movement() {
    Fixture f;
    auto& g = f.game;
    auto& u = f.p.units.front();
    check(g.GetNearestPlayerCity(0, 1, 1)->key == home && !g.GetNearestPlayerCity(0, 1, 0) &&
          !g.GetNearestPlayerCity(8, 1, 99), "nearest tie, radius and invalid player");
    f.p.gain_radius = 1;
    g.place_roads = true;
    auto& plot = g.plots[1];
    plot.buildable_road = plot.road = 7;
    plot.pillaged = true;
    std::string order;
    g.effects.placement = [&](GameCore::Unit::Trade& actor, Int dest, Int mode) {
        order += mode == 2 ? 'M' : 'R';
        actor.plot = dest;
    };
    g.effects.connectivity = [&](Int dest) {
        check(dest == 1 && !plot.pillaged && !u.can_move, "finish and repair before connectivity");
        order += 'C';
    };
    g.effects.annex = [&](CityID id, Int dest) {
        check(id == home && dest == 1, "annex near origin");
        order += 'A';
    };
    g.MoveTo(u, 1);
    g.MoveTo(u, 2);
    check(order == "MCA" && u.plot == 1, "movement consumed once");
    g.RelocateTrader(&u, 2);
    check(order == "MCAR" && u.plot == 2, "explicit destination beats nearest tie");
    u.plot = 1;
    g.RelocateTrader(&u, -1);
    check(u.plot == 0, "nearest fallback");
    g.StartRoute(u, home, foreign, -1);
    g.RelocateTrader(&u, 2);
    check(u.plot == 0, "active route blocks relocation");
    MakeTradeRoute op{0, 4, 1};
    bool done = false;
    u.formation = false;
    check(op.Update(g, u) == 0 && g.graph.edges.front().cursor == 0, "missing formation");
    u.formation = true;
    op.Update(g, u);
    check(u.plot == 0 && g.graph.edges.front().cursor == 1, "cursor advances before CanMove");
    GameCore::Unit::Trade wrong{{0, 88}, 4};
    check(op.CheckComplete(g, wrong, done) == 0 && done && u.IsOnActiveRoute(&g), "stale operation");
    done = false;
    MakeTradeRoute{-1, 4, 1}.CheckComplete(g, u, done);
    check(done && u.IsOnActiveRoute(&g), "missing origin completes without expiring another route");
}

// Original Linux native-2 trader trace. The caller supplies each update opportunity.
void recorded_trip() {
    Fixture f;
    auto& g = f.game;
    auto& u = f.p.units.front();
    Path path;
    for (PlotCoord p : std::vector<PlotCoord>{{18,11}, {18,10}, {17,9}, {17,8}, {16,7}})
        path.push_back(g.map.GetPlotIndex(p));
    u.plot = g.cities[0].plot = path.front();
    g.cities[1].plot = path.back();
    // Synthetic open land and visibility. Only the endpoints enter the search.
    for (unsigned i = 0; i < g.map.GetPlotCount(); ++i) f.p.revealed.insert(i);
    g.base_range = 8;
    f.p.capacity = 1;
    g.base_duration = 20;
    g.era_change = 0;
    check(g.StartRoute(u, home, local, -1) && *g.GetExistingPath(home, local) == path,
          "computed domestic path agrees with archived outbound steps");
    MakeTradeRoute op{path.front(), path.back(), 1};
    constexpr Int positions[] = {1,1,2,3,4,3,2,1,0,1,2,3,4,3,2,1,0,1,2,3,4,3,2,1,0};
    bool complete = false;
    for (g.turn = 1; g.turn <= 25; ++g.turn) {
        if (g.turn != 2) {
            u.can_move = true;
            op.Update(g, u);
        }
        check(op.CheckComplete(g, u, complete) == 0 && complete == (g.turn == 25) &&
              u.plot == path[positions[g.turn - 1]], "archived position and pending operation");
    }
    check(g.cities[0].m_vbConstructedTradingPosts[0] && g.cities[1].m_vbConstructedTradingPosts[0] && !u.IsOnActiveRoute(&g), "domestic completion");
}

void path_yields() {
    Fixture f;
    auto& g = f.game;
    g.cities[0].districts[3] = 2;
    g.cities[1].districts[3] = 1;
    g.cities[2].districts[3] = 2;
    g.district_rows = {{3, gold, 0.25f, 0.5f, 1.25f}, {3, production, -0.1f, 1, 2}};
    check(g.CalculateOriginYieldFromPotentialRoute(home, foreign, gold) == 768 &&
          g.CalculateOriginYieldFromPotentialRoute(home, local, gold) == 256 &&
          g.CalculateOriginYieldFromPotentialRoute(home, local, production) == 204 &&
          g.CalculateOriginYieldFromPotentialRoute(home, no_city, gold) == 0,
          "district rates, separate signed float conversion");
    check(!g.CalculateDestinationYieldFromPotentialRoute(home, foreign, gold) &&
          !g.CalculateOriginYieldFromAttachingResource(home, local, production, 5) &&
          !g.CalculateDestinationYieldFromAttachingResource(home, foreign, gold, 2) &&
          !g.CalculateDestinationYieldFromPath(home, foreign, gold), "native zero components");
    for (auto& c : g.cities) c.m_vbConstructedTradingPosts[0] = true;
    g.plots[1].water = true;
    g.plots[1].multiple_domains = true;
    g.plots[2].multiple_domains = true;
    g.plots[2].road = g.best_road = 5;
    g.plots[4].road = 5;
    g.plots[4].pillaged = true;
    g.efficiency = {15, 15, 2, 2, 256};
    GameCore::Trade::PathTransportationFeatures counts;
    check(!counts.own_posts && !counts.foreign_posts && !counts.domains && !counts.portals &&
          !counts.best_route && !counts.water, "all six transportation counts start at zero");
    g.CountTransportationFeaturesAlongPath({0, 1, 2, 4, -1}, 0, counts, false);
    check(counts.own_posts == 1 && counts.foreign_posts == 1 && counts.domains == 1 &&
          counts.portals == 1 && counts.best_route == 1 && counts.water == 1, "path feature classification");
    check(counts.CalculateTransportationEfficiencyScore(&g.efficiency) == 34 &&
          !counts.CalculateTransportationEfficiencyScore(nullptr), "transport weights");
    g.CountTransportationFeaturesAlongPath({0}, 0, counts, true);
    check(counts.own_posts == 2, "counts accumulate with optional start");
    auto& rates = f.p.rates;
    rates.foreign_post[gold].raw = 3;
    rates.own_post[gold].raw = 7;
    rates.path_tile[gold].raw = 47;
    g.foreign_post_gold = 1;
    check(g.CalculateOriginYieldFromPath(home, foreign, gold) == 3 + 7 + 256 + 256 + 768,
          "post gold, five tiles plus half tile and capped efficiency");
    g.graph.AddPathToCity(home, foreign, {0, 1, 2, 3, 4});
    g.plots[1].multiple_domains = false;
    g.plots[2].road = -1;
    rates.path_tile[gold].raw = 46;
    check(g.CalculateOriginYieldFromPath(home, foreign, gold) == 266 + 306,
          "per-tile floor, efficiency truncates before multiplication");
    f.p.rates.path_tile[production].raw = -47;
    check(g.CalculateOriginYieldFromPath(home, foreign, production) == -512 &&
          !g.CalculateOriginYieldFromPath(no_city, foreign, gold), "negative floor and no efficiency");
    g.StartRoute(f.p.units.front(), home, foreign, -1);
    check(g.CalculateOriginYieldFromPath(home, foreign, gold) == 572, "live path cache");
}

void modifiers() {
    Fixture f;
    auto& g = f.game;
    auto& a = g.cities[0];
    auto& b = g.cities[1];
    auto& c = g.cities[2];
    a.specialties = 4;
    b.specialties = c.specialties = 2;
    a.bonus = 2;
    b.strategic = c.strategic = 3;
    a.strategic = a.luxury = 1;
    c.luxury = 2;
    b.continent = c.continent = 7;
    a.followers[4] = 3;
    f.p.follower_religion = 4;
    a.hexspace = {{home, 8, 7}, {local, 8, 7}};
    b.hexspace = {{local, 3, 9}, {home, 3, 9}};
    c.hexspace = {{foreign, 3, 9}, {home, 3, 9}};
    auto& r = f.p.rates;
    r.flat[gold].raw = 1;
    r.domestic[gold].raw = 2;
    r.domestic_specialty[gold].raw = 3;
    r.domestic_overseas[gold].raw = 4;
    a.m_axFlatYieldBonusForDomestic[gold].raw = 5;
    b.m_axFlatYieldBonusToOthersForDomestic[gold].raw = 6;
    a.m_axYieldPerLocalBonusResourceForDomestic[gold].raw = -7;
    a.m_axYieldPerDestinationStrategicResourceForDomestic[gold].raw = 8;
    r.per_follower[gold].raw = 9;
    r.origin_improvement[9][gold].raw = 10;
    r.origin_domestic_terrain[8][gold].raw = 11;
    r.destination_improvement[9][gold].raw = 12;
    r.destination_domestic_terrain[8][gold].raw = 13;
    f.p.rates.flat[production].raw = 17;
    const auto origin = g.CalculateOriginYieldsFromModifiers(home, local, -1, false, -1);
    const auto dest = g.CalculateDestinationYieldsFromModifiers(home, local, -1, false, gold);
    check(origin[gold] == 1+2+6+4+5+6+24+27+10+11 && origin[production] == 17 &&
          dest[gold] == 25 && dest[production] == 0, "domestic modifier terms and filter");
    check(g.CalculateOriginYieldFromModifiers(home, no_city, gold, -1, true) == 1 &&
          g.CalculateDestinationYieldFromModifiers(home, no_city, gold, -1, true) == 0 &&
          !g.CalculateOriginYieldFromModifiers(home, foreign, -1, -1, true) &&
          !g.CalculateDestinationYieldFromModifiers(home, foreign, -1, -1, true) &&
          g.temporary.empty(), "missing city and no yield");
    f.q.allied.insert(0);
    f.q.suzerain = 0;
    f.p.dominant.insert(1);
    f.q.major = false;
    f.q.city_state = true;
    f.q.minor_bonus = 3;
    g.dominance_gold = 1;
    r.international[gold].raw = 2;
    r.international_specialty[gold].raw = 3;
    g.culture = 4;
    g.science = 3;
    f.p.progress_divisor = 3;
    f.q.civics = 7;
    f.q.technologies = 6;
    check(!g.GetYieldBonusForProgressDifference(0, 4, 1), "exclude minor progress");
    f.q.rates.give_foreign[gold].raw = 5;
    c.m_axFlatYieldBonusToOthers[gold].raw = 100;
    r.international_overseas[gold].raw = 6;
    r.cultural[gold].raw = 7;
    a.m_axFlatYieldBonusForInternational[gold].raw = 8;
    a.m_axYieldPerLocalBonusResourceForInternational[gold].raw = 9;
    a.m_axYieldPerDestinationLuxuryResourceForInternational[gold].raw = 10;
    a.m_axYieldPerDestinationStrategicResourceForInternational[gold].raw = 11;
    a.m_axYieldPerLocalLuxuryResourceForInternational[gold].raw = 12;
    a.m_axYieldPerLocalStrategicResourceForInternational[gold].raw = 13;
    r.city_state_district[gold].raw = 14;
    r.city_state[gold].raw = 15;
    r.ally_origin[gold].raw = 16;
    r.suzerain_origin[gold].raw = 17;
    r.origin_international_terrain[8][gold].raw = 18;
    r.local_improvement[7][gold].raw = 19;
    constexpr Int total = 1+2+6+5+6+256+7+8+18+20+33+12+13+56+15+27+16+17+10+18+38;
    check(g.CalculateOriginYieldFromModifiers(home, foreign, gold, -1, false) == total,
          "foreign origin rates including unowned hexspace improvement and zero congress percent");
    f.p.congress_percent[3] = 25;
    check(g.CalculateOriginYieldFromModifiers(home, foreign, gold, -1, false) == total + 125,
          "positive congress percent");
    c.m_axFlatYieldBonusFromOthers[gold].raw = 23;
    r.ally_destination[gold].raw = 24;
    r.suzerain_destination[gold].raw = 25;
    f.q.rates.destination_improvement[9][gold].raw = 26;
    f.q.rates.destination_international_terrain[8][gold].raw = 27;
    check(g.CalculateDestinationYieldFromModifiers(home, foreign, gold, -1, false) == 125,
          "destination uses origin player's relationship bonuses");
    f.q.major = true;
    f.q.city_state = false;
    check(g.GetYieldBonusForProgressDifference(0, 4, 1) == 768 &&
          g.GetYieldBonusForProgressDifference(0, 3, 1) == 512 &&
          !g.GetYieldBonusForProgressDifference(0, gold, 1) &&
          !g.GetYieldBonusForProgressDifference(1, 4, 0), "positive major progress gap, round up");
    f.p.progress_divisor = 0;
    check(!g.GetYieldBonusForProgressDifference(0, 3, 1), "disabled progress bonus");
}

void preview() {
    Fixture f;
    auto& g = f.game;
    auto& first = g.CreateTempRoute(home, local, 5);
    check(first.id == -1 && first.resource == -1 && first.turn == g.turn &&
          g.EditTempRoute(home, local) == &first && !g.EditTempRoute(local, home), "preview identity");
    auto& second = g.CreateTempRoute(home, foreign, -1);
    g.DestroyTempRoute(second);
    check(g.temporary.size() == 1 && g.temporary.front().destination == foreign, "first matching ID removed");
    g.DestroyTempRoute(g.temporary.front());
    int previews = 0;
    g.effects.preview = [&](GameCore::Trade::Route& route) {
        ++previews;
        route.AdjustOriginYieldAmount(production, 257);
        route.AdjustDestinationYieldAmount(production, 512);
    };
    auto& p = f.p.rates;
    auto& q = f.q.rates;
    p.origin_multiplier[production].raw = 257;
    p.international_multiplier[production].raw = 384;
    q.international_multiplier[production].raw = 257;
    q.destination_multiplier[production].raw = 384;
    check(!g.CalculateTradeRouteOriginYield(home, foreign, production, -1, true) &&
          !g.CalculateTradeRouteDestinationYield(home, foreign, production, -1, true) &&
          !previews, "skip path suppresses temporary route");
    check(g.CalculateTradeRouteOriginYield(home, foreign, production, -1, false) == 387 &&
          g.CalculateTradeRouteDestinationYield(home, foreign, production, -1, false) == 387 &&
          previews == 1, "origin bonus both ways and distinct multiplier order");
    check(!g.CalculateTradeRouteOriginYield(no_city, foreign, production, -1, false) &&
          !g.CalculateTradeRouteDestinationYield(home, no_city, production, -1, false), "invalid owner");
    bool finalized = false;
    g.effects.finalizing = [&](GameCore::Trade::Route& r) {
        finalized = r.finalizing && g.HasOutgoingRoute(home, foreign);
    };
    f.p.immediate_post = true;
    g.StartRoute(f.p.units.front(), home, foreign, -1);
    check(finalized && g.temporary.empty() && g.cities[2].m_vbConstructedTradingPosts[0] && !g.cities[0].m_vbConstructedTradingPosts[0],
          "preview finalized and immediate destination post");
    check(g.CalculateTradeRouteOriginYield(home, local, production, -1, false) == 258 &&
          g.CalculateTradeRouteDestinationYield(home, local, production, -1, false) == 385,
          "only destination compares complete city IDs on domestic trade");
}

void city_yields() {
    Fixture f;
    auto& g = f.game;
    g.StartRoute(f.p.units.front(), home, foreign, -1);
    g.StartRoute(f.q.units.front(), foreign, home, -1);
    GameCore::Unit::Trade additional{{0, 11}, 0};
    g.StartRoute(additional, home, abroad, -1);
    g.graph.EditEdge(0)->route.AdjustOriginYieldAmount(production, 31);
    g.graph.EditEdge(1)->route.AdjustOriginYieldAmount(production, 11);
    g.graph.EditEdge(2)->route.AdjustOriginYieldAmount(production, 19);
    f.p.rates.flat[production].raw = 40;
    g.cities[0].m_axFlatYieldBonusFromOthers[production].raw = 20;
    check(g.graph.EditEdge(0)->route.GetOriginYieldAmount(g, production) == 71 &&
          g.graph.EditEdge(1)->route.GetDestinationYieldAmount(g, production) == 31, "live route query");
    check(g.graph.CountOutgoingRoutesYield(g, home, production) == 130 &&
          g.graph.CountIncomingRoutesYield(g, home, production) == 31 &&
          g.CalculateYieldFromOutgoingRoutes(home, production) == 130 &&
          g.CalculateYieldFromIncomingRoutes(home, production) == 31, "two outbound and one inbound");
    namespace py = Simulation::PlotYield;
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
    GameCore::Map::Improvement::Yields rules{f.map, defs};
    py::Player player;
    rules.players.slots[0] = {0, &player};
    Simulation::City city{1, 0};
    GameCore::City::Citizens citizens;
    GameCore::City::Buildings buildings;
    GameCore::City::BuildQueue queue;
    py::CityState state{home, 0, &buildings};
    Simulation::CityYields yields{city, citizens, queue, rules, state};
    g.cities[0].ChangeYieldPerMajorTradePartner(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(5));
    g.cities[0].ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(7));
    g.Bind(yields);
    check(yields.GetYieldFromOutgoingTradeRoutes(production) == 130 &&
          yields.GetYieldFromIncomingTradeRoutes(production) == 31 &&
          yields.CalculateYield(production).Value() == 173, "production includes both directions and counts");
    g.ExpireRoute(home, foreign);
    check(yields.GetYieldFromOutgoingTradeRoutes(production) == 59, "manager binding reads live edges");
    g.CancelRoute(foreign, home);
    check(yields.CalculateYield(production).Value() == 64, "refresh counts after cancellation");
    g.cities[0].ChangeYieldPerMajorTradePartner(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(-5));
    g.cities[0].ChangeYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(-7));
    g.cities[0].ChangeFlatYieldBonusForInternational(GameCore::YieldTypes{production}, GameCore::FixedPoint::FromRaw(12));
    check(yields.GetYieldFromOutgoingTradeRoutes(production) == 71 &&
          yields.GetYieldFromMajorTradePartners(production) == 0, "live city and partner rates");
    check(yields.CalculateYield(production).Value() == 71 &&
          !yields.GetYieldFromForeignRoutesPassingThrough(production) && !yields.GetYieldFromMajorTradePartners(production),
          "both city rates removed");
}
} // namespace

int main() {
    try {
        ArchiveOwnership();
        route_records();
        trader_state();
        vertices();
        edge_state();
        player_state();
        city_routes();
        Simulation::Test::city_rates();
        restrictions();
        partners();
        player_rates();
        follower_yield();
        player_events();
        post_boosts();
        graph();
        graph_indexes();
        graph_archives();
        Simulation::Test::trade_manager_stream();
        graph_removals();
        lifecycle();
        destruction();
        recorded_interruption();
        road_queries();
        batch_yields();
        pressure();
        activation();
        eligibility();
        expiration();
        movement();
        recorded_trip();
        path_yields();
        modifiers();
        preview();
        city_yields();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}



// XP2 test 0x2c11a50 Route::toString
// XP2 test 0x2c11b40 Route::toLogString

// XP2 test 0x2bf8580 Vertex::toString
