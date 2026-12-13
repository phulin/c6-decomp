#include "c6/trade.hpp"
#include "c6/city_yield.hpp"
#include "c6/congress.hpp"
#include "c6/research_init.hpp"
#include "c6/religion.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {
using namespace c6::trade;
using c6::Map;
using c6::PlotCoord;
constexpr CityID home{0, 7}, local{0, 9}, foreign{1, 7}, abroad{1, 9};
constexpr UnitID trader{0, 262147};
constexpr Int production = 1, gold = 2;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Map map{44, 26, true, false};
    Manager game{map};
    Player& p = game.players[0];
    Player& q = game.players[1];

    Fixture() {
        p.Initialize(0, true, {game.yield_count, 10, 9});
        q.Initialize(1, true, {game.yield_count, 10, 9});
        game.gold = gold;
        p.met.insert(1);
        q.met.insert(0);
        p.capacity = q.capacity = 4;
        p.revealed = q.revealed = {0, 2, 4, 6};
        p.units = {{trader, 0}};
        q.units = {{{1, 262147}, 4}};
        game.cities = {{home, 0}, {local, 2}, {foreign, 4}, {abroad, 6}};
        for (auto& c : game.cities) c.posts = std::vector<bool>(2);
        game.effects.has_new_path = [](CityID, CityID) { return true; };
        game.effects.find_path = [](CityID, CityID) { return Path{0, 1, 2, 3, 4}; };
    }
};

void player_state() {
    Player unbound;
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
    p.rates[gold].origin_multiplier = 1;
    p.rates[gold].origin_improvement[5] = 3;
    p.Reset({3, 2, 1});
    check(p.archive_id == 0x230000 && p.GetPlayer() == 0 && p.units.size() == 1 && p.met.contains(1)
          && p.CountOutgoingRoutes(&f.game) == 1, "reset preserves parent and world");
    check(!p.capacity && !p.last_capacity && !p.extra_range && !p.extra_land && !p.extra_water &&
          !p.improved_level && !p.immediate_post && !p.gain_radius && !p.progress_divisor &&
          !p.free_civic && !p.free_tech && !p.meeting_capacity && !p.majors_disabled &&
          !p.minors_disabled && !p.domestic_disabled && !p.forbid_domestic_land &&
          !p.forbid_international_land && !p.anyone_trade_to_favor && !p.anyone_plunder_favor &&
          !p.granted_civic[63] && !p.granted_tech[0] && p.rates.empty() &&
          p.definitions.yields == 3 && p.definitions.improvements == 2 && p.definitions.terrains == 1,
          "trade counters, boost flags and yield dimensions reset");
    p.capacity = 3;
    p.Uninitialize();
    check(p.archive_id == UINT32_MAX && p.capacity == 3 && p.GetPlayer() == 0,
          "uninitialize only clears archive ID");
    p.Initialize(2, false, {});
    check(p.GetPlayer() == 2 && p.archive_id == UINT32_MAX && !p.capacity, "nonparticipant reset");
}

void link(Manager& game, CityID from, CityID to, Int id) {
    Route route;
    route.Initialize(id, game.turn, {from.owner, 262147}, from, to, game.yield_count);
    game.graph.AddPath(from, to, {1, 3});
    game.graph.AddRoute(from, to, route);
}

void city_routes() {
    Fixture f;
    auto& g = f.game;
    const auto& c = g.cities[0];
    std::vector<Int> order;
    auto visit = [&](const Route& route) { order.push_back(route.id); };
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

void city_rates() {
    CityTrade c;
    check(c.GetCity() == no_city && c.posts == std::vector<bool>(64) &&
          c.rates.empty() && !c.GetNumForeignRoutesPassingThrough(), "empty city trade component");
    c.ChangeFlatYieldBonusForDomestic(0, 83);
    c.posts[63] = true;
    c.ChangeNumForeignRoutesPassingThrough(3);
    c.Initialize(home, 3);
    check(c.GetCity() == home && c.posts[63] && c.GetNumForeignRoutesPassingThrough() == 3 &&
          c.rates.size() == 3 && !c.GetFlatYieldBonusForDomestic(0), "initialization keeps post state");

    auto verify = [&](auto get, auto change, Int CityRates::*field) {
        check(!(c.*get)(-1) && !(c.*get)(3) && !(c.*get)(2), "city rate bounds and zero fill");
        (c.*change)(-1, 4);
        (c.*change)(3, 5);
        (c.*change)(2, std::numeric_limits<Int>::max());
        (c.*change)(2, 2);
        check((c.*get)(2) == std::numeric_limits<Int>::min() + 1 && c.rates[2].*field == (c.*get)(2) &&
              !(c.*get)(1) && !(c.*get)(3) && c.rates.size() == 3, "independent wrapping city rate");
    };
    verify(&CityTrade::GetFlatYieldBonusToOthersForDomestic,
           &CityTrade::ChangeFlatYieldBonusToOthersForDomestic, &CityRates::give_domestic);
    verify(&CityTrade::GetFlatYieldBonusToOthers,
           &CityTrade::ChangeFlatYieldBonusToOthers, &CityRates::give_foreign);
    verify(&CityTrade::GetFlatYieldBonusFromOthers,
           &CityTrade::ChangeFlatYieldBonusFromOthers, &CityRates::receive_foreign);
    verify(&CityTrade::GetFlatYieldBonusForDomestic,
           &CityTrade::ChangeFlatYieldBonusForDomestic, &CityRates::domestic);
    verify(&CityTrade::GetFlatYieldBonusForInternational,
           &CityTrade::ChangeFlatYieldBonusForInternational, &CityRates::international);
    verify(&CityTrade::GetYieldPerLocalBonusResourceForDomestic,
           &CityTrade::ChangeYieldPerLocalBonusResourceForDomestic, &CityRates::domestic_bonus);
    verify(&CityTrade::GetYieldPerLocalBonusResourceForInternational,
           &CityTrade::ChangeYieldPerLocalBonusResourceForInternational, &CityRates::foreign_bonus);
    verify(&CityTrade::GetYieldPerDestinationLuxuryResourceForInternational,
           &CityTrade::ChangeYieldPerDestinationLuxuryResourceForInternational, &CityRates::foreign_destination_luxury);
    verify(&CityTrade::GetYieldPerLocalLuxuryResourceForInternational,
           &CityTrade::ChangeYieldPerLocalLuxuryResourceForInternational, &CityRates::foreign_luxury);
    verify(&CityTrade::GetYieldPerDestinationStrategicResourceForDomestic,
           &CityTrade::ChangeYieldPerDestinationStrategicResourceForDomestic, &CityRates::domestic_destination_strategic);
    verify(&CityTrade::GetYieldPerDestinationStrategicResourceForInternational,
           &CityTrade::ChangeYieldPerDestinationStrategicResourceForInternational, &CityRates::foreign_destination_strategic);
    verify(&CityTrade::GetYieldPerLocalStrategicResourceForInternational,
           &CityTrade::ChangeYieldPerLocalStrategicResourceForInternational, &CityRates::foreign_strategic);
    verify(&CityTrade::GetYieldPerMajorTradePartner,
           &CityTrade::ChangeYieldPerMajorTradePartner, &CityRates::per_major_partner);
    c.ChangeYieldFromForeignRoutesPassingThrough(-1, 3);
    c.ChangeYieldFromForeignRoutesPassingThrough(3, 9);
    c.ChangeYieldFromForeignRoutesPassingThrough(1, 17);
    c.ChangeYieldFromForeignRoutesPassingThrough(1, -20);
    c.InitializeLists(2);
    c.Initialize(local, 4);
    check(c.GetCity() == local && c.rates.size() == 4 && c.rates[1].per_foreign_route == -3 &&
          !c.rates[3].per_foreign_route && !c.GetYieldPerMajorTradePartner(2) &&
          !c.GetFlatYieldBonusToOthers(2) && c.posts[63], "resize keeps common prefix and zeroes tail");
    c.InitializeLists(0);
    check(c.rates.empty() && !c.GetFlatYieldBonusForDomestic(0), "zero yield definitions");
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
    g.effects.ended = [&](const Route& r, bool complete) {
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
    std::vector<Route> removed(1);
    g.graph.RemoveRoutesByPlayerPair(0, 1, removed);
    g.graph.RemoveRoutesByPlayerPair(0, 1, removed);
    check(removed.size() == 3 && removed[1].id == 10 && removed[2].id == 11 &&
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
    c6::congress::Manager congress;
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
    check(!p.rates.contains(3) && !p.rates.at(gold).origin_improvement.contains(5) &&
          !p.rates.at(gold).origin_domestic_terrain.contains(7) && !p.rates.at(gold).per_player.contains(64),
          "invalid writes leave sparse tables unchanged");
    p.ChangeFlatYieldBonus(gold, std::numeric_limits<Int>::max());
    check(p.GetFlatYieldBonus(gold) == std::numeric_limits<Int>::min(), "Q8 addition wraps");
    p.Reset({3, 5, 7});
    check(p.GetOriginYieldModifier(gold) == 256 && p.GetDestinationYieldModifier(gold) == 256 &&
          p.GetInternationalYieldModifier(gold) == 256 && !p.GetYieldPerFollower(gold) &&
          !p.GetYieldForPlayer(gold, 63), "unit factors and cleared rates after reset");
}

void follower_yield() {
    namespace rel = c6::religion;
    struct NoEffects final : rel::Effects {
        void GiveFreeTokenToPlayer(Int, Int) override {}
        void CityChangedReligion(rel::CityReligion&, Int, Int) override {}
        void ReportReligion(const rel::CityReligion&, Int) override {}
        void PlayerSignal(Int, Int, Int) override {}
        void SetHasCityConvertedBy(Int, Int, const rel::CityReligion&) override {}
        void ReportFollowers(const rel::CityReligion&) override {}
        bool ReligiousAlliance(Int, Int) const override { return false; }
        Int TradePressure(const rel::CityReligion&, const rel::CityReligion&, Int, bool) const override {
            return 0;
        }
    } effects;
    Fixture f;
    rel::GameReligion religion{f.map, effects};
    rel::PlayerReligion owner{0};
    rel::ReligionStats stats{owner, religion};
    c6::City city{3, 0};
    rel::CityView origin{city, owner, {0, 0}};
    rel::CityReligion faith{&origin};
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
    c6::research::GameTechs techs;
    techs.definitions = {{50, 0}};
    techs.nodes = {{0}};
    techs.iteration = {0};
    techs.eras = {{0, {0}}};
    techs.boosts = {{0, 50}};
    c6::civics::GameCulture culture;
    culture.definitions = {{30, 0}};
    culture.nodes = {{0}};
    culture.iteration = {0};
    culture.eras = {{0, {0}}};
    culture.boosts = {{0, 50}};
    c6::research::PlayerTechs technology{techs};
    c6::civics::PlayerCulture civics{culture};
    c6::research::ResearchEffects science;
    c6::civics::CivicEffects civic;
    civics.effects = &civic;
    c6::research::BoostWorld world{techs, culture};
    world.player = [&](Int id) {
        check(id == 0, "trading post grant recipient");
        return c6::research::BoostPlayer{technology, civics, science};
    };
    c6::Random random;
    random.Initialize(1);
    g.gameplay = &random;
    g.boosts = &world;
    std::string order;
    science.boost = [&](c6::research::BoostReport event, Int, Int, Int source) {
        if (event != c6::research::BoostReport::triggered) return;
        check(source == 8 && !p.granted_tech[1] && !p.granted_civic[1], "tech grant before flags");
        order += 'T';
    };
    civic.boost = [&](c6::civics::BoostReport event, Int, Int, Int source) {
        if (event != c6::civics::BoostReport::triggered) return;
        check(source == 8 && p.granted_tech[1] && !p.granted_civic[1], "civic after tech flag");
        order += 'C';
    };
    p.ChangeFreeTechBoostFirstTradingPostEachCiv(1);
    p.ChangeFreeCivicBoostFirstTradingPostEachCiv(2);
    p.ChangeFreeCivicBoostFirstTradingPostEachCiv(-1);
    check(p.GetFreeTechBoostFirstTradingPostEachCiv() == 1 &&
          p.GetFreeCivicBoostFirstTradingPostEachCiv() == 1, "independent boost counts");
    CityTrade invalid{{64, 4}};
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
    check(order == "TC" && p.granted_tech[1] && p.granted_civic[1] && g.cities[2].posts[0] &&
          random.calls == 2 && random.seed == 2524885223u &&
          technology.progress_q8[0] == 25 * 256 && civics.progress_q8[0] == 15 * 256,
          "post grants through research and civics with shared gameplay RNG");
    technology.ReverseBoost(techs, 0);
    civics.ReverseBoost(culture, 0);
    p.OnTradePostToBeCreated(g, &g.cities[3], 0);
    check(random.calls == 2 && !technology.boost_triggered[0] && !civics.boost_triggered[0],
          "another city of the same player cannot grant again");
    g.players[63].Initialize(63, true, {});
    CityTrade another{{63, 3}};
    p.ChangeFreeTechBoostFirstTradingPostEachCiv(-1);
    culture.iteration.clear();
    p.OnTradePostToBeCreated(g, &another, 0);
    check(!p.granted_tech[63] && p.granted_civic[63] && random.calls == 2,
          "an empty candidate pool still consumes its flag");
    p.ChangeFreeTechBoostFirstTradingPostEachCiv(1);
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
    Route r;
    r.Initialize(42, 10, trader, home, foreign, 3);
    check(r.id == 42 && r.turn == 10 && r.trader == trader && r.destination == foreign &&
          r.origin == home && r.origin_bonus == Amounts(3), "initialize directed route");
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
    check(r.origin_bonus == Amounts(6) && r.destination_bonus == Amounts(6) && !r.finalizing, "reset");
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
    Route removed;
    check(!g.RemoveRouteByCityPair(foreign, home, removed) && removed.id == -1, "absent direction");
    check(g.RemoveRouteByCityPair(home, foreign, removed) && removed.id == 1 && !e.active &&
          e.path.size() == 3 && e.ends == 1 && e.cursor == 1, "removal leaves cached path");
    e.RemoveCurrentRoute();
    check(e.ends == 1 && !g.CountIncomingRoutes(foreign), "inactive no-op");
    g.AddRoute(home, foreign, r);
    check(g.EditRoute(home, foreign) == &e.route, "edit active route");
    e.RemoveCurrentRoute();
    check(e.starts == 2 && e.ends == 2 && e.cursor == 0, "replacement resets path index");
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
    std::vector<CityID> visits;
    g.effects.test_path = [&](CityID from, CityID to) -> std::optional<std::vector<PlotCoord>> {
        check(from == home, "activation can only refresh its own city");
        visits.push_back(to);
        if (to == abroad) return std::nullopt;
        return std::vector<PlotCoord>{{2, 0}, {1, 0}, {0, 0}};
    };
    g.UpdatePathsForIdleTrader(u);
    graph.UpdatePaths(g, home, -1);
    graph.UpdatePaths(g, {0, 999}, 0);
    check(visits.empty(), "active, invalid owner and missing city skip cache");
    graph.UpdatePaths(g, home, 0);
    check(visits == std::vector{local, abroad} && *graph.GetPath(home, local) == Path{0, 1, 2} &&
          !graph.GetPath(home, abroad) && graph.GetEdge(home, abroad), "inactive edges only");
    visits.clear();
    f.q.alive = false;
    graph.UpdatePathsFromCity(g, home);
    check(visits == std::vector{local}, "alive cities only");
    auto saved = g.effects.test_path;
    g.effects.test_path = [](CityID, CityID) { return std::nullopt; };
    graph.UpdatePathsFromCity(g, home);
    check(*graph.GetPath(home, local) == Path{0, 1, 2}, "failed refresh preserves cache");
    g.effects.test_path = saved;
    f.q.alive = true;
    visits.clear();
    Unit idle{{0, 4}, 0};
    g.UpdatePathsForIdleTrader(idle);
    check(visits == std::vector{local, abroad}, "idle cache refresh");
    visits.clear();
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
    check(visits == std::vector{local, abroad, local, abroad}, "each eligible trader in order");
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
    g.effects.has_new_path = {};
    check(!g.HasAnyPath(home, foreign) && !g.CanStartRouteWithResource(home, foreign, -1), "missing path");
    int searches = 0;
    g.effects.has_new_path = [&](CityID, CityID) { ++searches; return true; };
    check(g.HasAnyPath(home, foreign) && !g.CanStartRouteWithResource(home, foreign, 0) &&
          !g.StartRoute(u, home, foreign, 4) && searches == 3 &&
          g.graph.edges.empty() && g.next_id == 0 && u.origin == no_city, "resource rejected after path");
    check(g.StartRoute(u, home, foreign, -1) && !g.StartRoute(u, home, foreign, -1) &&
          g.HasAnyPath(home, foreign) && searches == 4, "cache and duplicate rejection");
    Unit other{{0, 12}, 0};
    check(g.StartRoute(other, home, abroad, -1) && g.CountOutgoingRoutes(0) == 2 &&
          g.CountOutgoingRoutesTo(home, 1) == 2 && g.CountOutgoingMajorTradingPartners(home) == 1 &&
          g.CountOutgoingMajorTradingPartners(no_city) == 0, "distinct partner count");
    f.q.alive = false;
    check(!g.CountOutgoingMajorTradingPartners(home), "exclude dead major");
    check(g.HasOutgoingRoute(home, foreign) && g.HasOutgoingRoute(home, foreign, trader) &&
          !g.HasOutgoingRoute(home, foreign, other.key), "manager direction and unit");

    Fixture cold;
    auto& missing = cold.game;
    missing.effects.find_path = [](CityID, CityID) { return Path{}; };
    bool signalled = false;
    missing.effects.started = [&](const Route&) { signalled = true; };
    auto& idle = cold.p.units.front();
    check(missing.StartRoute(idle, home, local, -1) && signalled && missing.next_id == 1 &&
          idle.destination == local && !idle.IsOnActiveRoute(&missing) && !missing.graph.GetPath(home, local),
          "failed second search leaves assigned endpoints but no active edge");
}

void expiration() {
    Fixture f;
    auto& g = f.game;
    auto& u = f.p.units.front();
    auto& a = g.cities[0];
    auto& b = g.cities[2];
    g.economic = c6::Economic(50);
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
        check(u.IsOnActiveRoute(&g) == (from == home) && b.foreign_routes == 0, "resource timing");
        order += from == home ? 'S' : 'E';
    };
    g.effects.started = [&](const Route&) { check(b.foreign_routes == 1, "start after count"); order += 'A'; };
    g.effects.creating_post = [&](CityID id, Int owner) {
        check(owner == 0 && !u.IsOnActiveRoute(&g) && b.foreign_routes == 1, "posts before path decrement");
        order += id == home ? 'H' : 'D';
    };
    g.effects.post_changed = [&](CityID id, Int owner, bool value) {
        check(value && (id == home ? a : b).posts[owner], "post visible during signal");
        order += 'P';
    };
    g.effects.notify_post = [&](CityID, Int) { order += 'N'; };
    g.effects.ended = [&](const Route&, bool success) {
        check(u.plot == 0 && !b.foreign_routes, "end follows relocation");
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
    check(order == "USAHPNDPNEMYR" && b.posts[1], "no duplicate signal");
    order.clear();
    g.StartRoute(u, home, foreign, -1);
    g.ExpireRoute(home, foreign);
    check(order == "USAEYR", "no replacement of existing posts");
    order.clear();
    g.StartRoute(u, home, foreign, -1);
    g.CancelRoute(home, foreign);
    g.CancelRoute(home, foreign);
    check(order == "USAEXR", "cancellation bypasses posts");
    Route bad;
    g.CleanupRemovedRoute(bad, true, 0);
    check(order == "USAEXR", "invalid cleanup refused");
    g.UpdateCitiesAlongPath({0, 2, 4, 4, -1, 7}, 0, 8);
    check(a.foreign_routes == 0 && b.foreign_routes == 2, "clamp per plot, preserve repeats");
    b.ChangeNumForeignRoutesPassingThrough(-9);
    check(b.foreign_routes == 0, "foreign count lower bound");
    Route cancelled;
    cancelled.Initialize(77, 1, trader, home, foreign, 6);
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
    g.effects.placement = [&](Unit& actor, Int dest, Int mode) {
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
    Unit wrong{{0, 88}, 4};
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
    g.effects.find_path = {};
    g.effects.has_new_path = {};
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
    check(g.cities[0].posts[0] && g.cities[1].posts[0] && !u.IsOnActiveRoute(&g), "domestic completion");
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
    for (auto& c : g.cities) c.posts[0] = true;
    g.plots[1].water = true;
    g.plots[1].multiple_domains = true;
    g.plots[2].multiple_domains = true;
    g.plots[2].road = g.best_road = 5;
    g.plots[4].road = 5;
    g.plots[4].pillaged = true;
    g.efficiency = {15, 15, 2, 2, 256};
    Features counts;
    g.CountTransportationFeaturesAlongPath({0, 1, 2, 4, -1}, 0, counts, false);
    check(counts.own_posts == 1 && counts.foreign_posts == 1 && counts.domains == 1 &&
          counts.portals == 1 && counts.best_route == 1 && counts.water == 1, "path feature classification");
    check(counts.CalculateTransportationEfficiencyScore(&g.efficiency) == 34 &&
          !counts.CalculateTransportationEfficiencyScore(nullptr), "transport weights");
    g.CountTransportationFeaturesAlongPath({0}, 0, counts, true);
    check(counts.own_posts == 2, "counts accumulate with optional start");
    auto& rates = f.p.rates[gold];
    rates.foreign_post = 3;
    rates.own_post = 7;
    rates.path_tile = 47;
    g.foreign_post_gold = 1;
    check(g.CalculateOriginYieldFromPath(home, foreign, gold) == 3 + 7 + 256 + 256 + 768,
          "post gold, five tiles plus half tile and capped efficiency");
    g.plots[1].multiple_domains = false;
    g.plots[2].road = -1;
    rates.path_tile = 46;
    check(g.CalculateOriginYieldFromPath(home, foreign, gold) == 266 + 306,
          "per-tile floor, efficiency truncates before multiplication");
    f.p.rates[production].path_tile = -47;
    check(g.CalculateOriginYieldFromPath(home, foreign, production) == -512 &&
          !g.CalculateOriginYieldFromPath(no_city, foreign, gold), "negative floor and no efficiency");
    g.StartRoute(f.p.units.front(), home, foreign, -1);
    g.effects.find_path = [](CityID, CityID) -> Path { throw std::runtime_error("expected cached path"); };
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
    auto& r = f.p.rates[gold];
    r.flat = 1;
    r.domestic = 2;
    r.domestic_specialty = 3;
    r.domestic_overseas = 4;
    a.rates[gold].domestic = 5;
    b.rates[gold].give_domestic = 6;
    a.rates[gold].domestic_bonus = -7;
    a.rates[gold].domestic_destination_strategic = 8;
    r.per_follower = 9;
    r.origin_improvement[9] = 10;
    r.origin_domestic_terrain[8] = 11;
    r.destination_improvement[9] = 12;
    r.destination_domestic_terrain[8] = 13;
    f.p.rates[production].flat = 17;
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
    r.international = 2;
    r.international_specialty = 3;
    g.culture = 4;
    g.science = 3;
    f.p.progress_divisor = 3;
    f.q.civics = 7;
    f.q.technologies = 6;
    check(!g.GetYieldBonusForProgressDifference(0, 4, 1), "exclude minor progress");
    f.q.rates[gold].give_foreign = 5;
    c.rates[gold].give_foreign = 100;
    r.international_overseas = 6;
    r.cultural = 7;
    auto& source = a.rates[gold];
    source.international = 8;
    source.foreign_bonus = 9;
    source.foreign_destination_luxury = 10;
    source.foreign_destination_strategic = 11;
    source.foreign_luxury = 12;
    source.foreign_strategic = 13;
    r.city_state_district = 14;
    r.city_state = 15;
    r.ally_origin = 16;
    r.suzerain_origin = 17;
    r.origin_international_terrain[8] = 18;
    r.local_improvement[7] = 19;
    constexpr Int total = 1+2+6+5+6+256+7+8+18+20+33+12+13+56+15+27+16+17+10+18+38;
    check(g.CalculateOriginYieldFromModifiers(home, foreign, gold, -1, false) == total,
          "foreign origin rates including unowned hexspace improvement and zero congress percent");
    f.p.congress_percent[3] = 25;
    check(g.CalculateOriginYieldFromModifiers(home, foreign, gold, -1, false) == total + 125,
          "positive congress percent");
    c.rates[gold].receive_foreign = 23;
    r.ally_destination = 24;
    r.suzerain_destination = 25;
    f.q.rates[gold].destination_improvement[9] = 26;
    f.q.rates[gold].destination_international_terrain[8] = 27;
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
    g.effects.preview = [&](Route& route) {
        ++previews;
        route.AdjustOriginYieldAmount(production, 257);
        route.AdjustDestinationYieldAmount(production, 512);
    };
    auto& p = f.p.rates[production];
    auto& q = f.q.rates[production];
    p.origin_multiplier = 257;
    p.international_multiplier = 384;
    q.international_multiplier = 257;
    q.destination_multiplier = 384;
    check(!g.CalculateTradeRouteOriginYield(home, foreign, production, -1, true) &&
          !g.CalculateTradeRouteDestinationYield(home, foreign, production, -1, true) &&
          !previews, "skip path suppresses temporary route");
    check(g.CalculateTradeRouteOriginYield(home, foreign, production, -1, false) == 387 &&
          g.CalculateTradeRouteDestinationYield(home, foreign, production, -1, false) == 387 &&
          previews == 1, "origin bonus both ways and distinct multiplier order");
    check(!g.CalculateTradeRouteOriginYield(no_city, foreign, production, -1, false) &&
          !g.CalculateTradeRouteDestinationYield(home, no_city, production, -1, false), "invalid owner");
    bool finalized = false;
    g.effects.finalizing = [&](Route& r) {
        finalized = r.finalizing && g.HasOutgoingRoute(home, foreign);
    };
    f.p.immediate_post = true;
    g.StartRoute(f.p.units.front(), home, foreign, -1);
    check(finalized && g.temporary.empty() && g.cities[2].posts[0] && !g.cities[0].posts[0],
          "preview finalized and immediate destination post");
    check(g.CalculateTradeRouteOriginYield(home, local, production, -1, false) == 258 &&
          g.CalculateTradeRouteDestinationYield(home, local, production, -1, false) == 385,
          "only destination compares complete city IDs on domestic trade");
}

void city_yields() {
    Fixture f;
    auto& g = f.game;
    g.effects.find_path = [](CityID a, CityID b) {
        return Path{a.owner == 0 ? 0 : 4, b.owner == 0 ? 0 : 4};
    };
    g.StartRoute(f.p.units.front(), home, foreign, -1);
    g.StartRoute(f.q.units.front(), foreign, home, -1);
    Unit additional{{0, 11}, 0};
    g.StartRoute(additional, home, abroad, -1);
    g.graph.edges[0].route.AdjustOriginYieldAmount(production, 31);
    g.graph.edges[1].route.AdjustOriginYieldAmount(production, 11);
    g.graph.edges[2].route.AdjustOriginYieldAmount(production, 19);
    f.p.rates[production].flat = 40;
    g.cities[0].rates[production].receive_foreign = 20;
    check(g.graph.edges[0].route.GetOriginYieldAmount(g, production) == 71 &&
          g.graph.edges[1].route.GetDestinationYieldAmount(g, production) == 31, "live route query");
    check(g.graph.CountOutgoingRoutesYield(g, home, production) == 130 &&
          g.graph.CountIncomingRoutesYield(g, home, production) == 31 &&
          g.CalculateYieldFromOutgoingRoutes(home, production) == 130 &&
          g.CalculateYieldFromIncomingRoutes(home, production) == 31, "two outbound and one inbound");
    namespace py = c6::plot_yield;
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
    py::Rules rules{f.map, defs};
    py::Player player;
    rules.players.slots[0] = {0, &player};
    c6::City city{1, 0};
    c6::CityCitizens citizens;
    c6::CityBuildings buildings;
    c6::CityBuildQueue queue;
    py::CityState state{home, 0, &buildings};
    c6::CityYields yields{city, citizens, queue, rules, state};
    g.cities[0].ChangeYieldPerMajorTradePartner(production, 5);
    g.cities[0].ChangeYieldFromForeignRoutesPassingThrough(production, 7);
    g.Bind(yields);
    check(yields.GetYieldFromOutgoingTradeRoutes(production) == 130 &&
          yields.GetYieldFromIncomingTradeRoutes(production) == 31 &&
          yields.CalculateYield(production).Value() == 173, "production includes both directions and counts");
    g.ExpireRoute(home, foreign);
    check(yields.GetYieldFromOutgoingTradeRoutes(production) == 59, "callbacks read live edges");
    g.CancelRoute(foreign, home);
    g.Bind(yields);
    check(yields.CalculateYield(production).Value() == 64, "refresh counts after cancellation");
    g.cities[0].ChangeYieldPerMajorTradePartner(production, -5);
    g.cities[0].ChangeYieldFromForeignRoutesPassingThrough(production, -7);
    g.cities[0].ChangeFlatYieldBonusForInternational(production, 12);
    check(yields.GetYieldFromOutgoingTradeRoutes(production) == 71 &&
          yields.GetYieldFromMajorTradePartners(production) == 5, "live city bonus and copied partner rate");
    g.Bind(yields);
    check(yields.CalculateYield(production).Value() == 71 &&
          !yields.effects[production].per_foreign_route_q8 && !yields.effects[production].per_major_partner_q8,
          "refresh both copied city rates after removal");
}
} // namespace

int main() {
    try {
        player_state();
        city_routes();
        city_rates();
        restrictions();
        partners();
        player_rates();
        follower_yield();
        player_events();
        post_boosts();
        graph();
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
