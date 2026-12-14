#include "c6/trade_effects/trade_effects.hpp"
#include "c6/modifiers/modifier_arguments.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6::trade_effects;
using namespace c6::trade;
constexpr CityID home{0, 7}, local{0, 9}, foreign{1, 8};
constexpr Int gold = 2;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

// A negative fraction distinguishes arithmetic shift from truncation and raw Q8.
template<class Effect, class Target, class Row>
void verify(Effect effect, Target& target, Int Row::*field, Int expected, bool result, Arguments args = {}) {
    auto& value = target.rates[gold].*field;
    value = 13;
    check(effect.Initialize({}) && effect.yield == -1 && effect.Apply(target) == result && value == 13,
          "default yield sentinel");
    args.yield = gold;
    args.amount_q8 = -257;
    check(effect.Initialize(args) && effect.yield == gold, "yield argument");
    check(effect.Apply(target) == result && value == 13 + expected, "apply delta and return value");
    check(effect.Apply(target) == result && value == 13 + 2 * expected, "stack delta");
    check(effect.Remove(target) == result && value == 13 + expected &&
          effect.Remove(target) == result && value == 13, "remove signed delta");
    value = 0;
}

void meeting_capacity() {
    c6::Map map{8, 1, false, false};
    Manager game{map};
    auto& player = game.players[0];
    auto& other = game.players[1];
    player.Initialize(0, true, {});
    other.Initialize(1, true, {});
    player.major = other.major = true;
    c6::modifiers::ModifierArguments values{{"Amount", "1"}};
    c6::modifiers::ArgumentProcessor args(values, {});
    AdjustTradeRouteCapacityOnMeeting effect;
    check(effect.Initialize(args) && effect.SupportsRemove() && effect.Apply(player) && effect.Apply(player) &&
          player.GetTradeRouteCapacityIncreaseOnMeeting() == 2 && player.capacity == 0, "stack future meeting bonuses");
    player.OnPlayersMet(game, &other, &player);
    check(player.capacity == 2 && effect.Remove(player) && player.capacity == 2, "keep capacity already earned");
    player.OnPlayersMet(game, &player, &other);
    check(player.capacity == 3 && effect.Remove(player) && player.GetTradeRouteCapacityIncreaseOnMeeting() == 0,
          "one remaining Joao bonus");
    values.front().value = "-1.25";
    check(effect.Initialize(args) && effect.Apply(player) && player.meeting_capacity == -2 &&
          effect.Remove(player) && player.meeting_capacity == 0, "negative fractions floor before negation");
    values.clear();
    check(effect.Initialize(args) && effect.amount == 0 && effect.Apply(player) && player.meeting_capacity == 0,
          "missing Amount resets the effect");
}

void route_limits() {
    c6::Map map{8, 1, false, false};
    Manager game{map};
    game.plots[0].owner = 0;
    game.plots[1].owner = 1;
    auto& player = game.players[0];
    c6::modifiers::ModifierArguments values;
    c6::modifiers::ArgumentProcessor args(values, {});
    AdjustForbidLandRoute international, domestic;
    check(international.Initialize(args) && international.SupportsRemove() && international.Apply(player) &&
          game.IsLandRouteAllowed(0, {0, 0}) && !game.IsLandRouteAllowed(0, {1, 0}),
          "missing Domestic restricts only foreign destinations");
    values.emplace_back("Domestic", "true");
    check(domestic.Initialize(args) && domestic.Apply(player) && domestic.Apply(player) &&
          domestic.Remove(player) && international.Remove(player) &&
          !game.IsLandRouteAllowed(0, {0, 0}) && game.IsLandRouteAllowed(0, {1, 0}) &&
          domestic.Remove(player) && game.IsLandRouteAllowed(0, {0, 0}), "independent land restriction stacks");

    game.water_refuel = 6;
    std::vector<Int> reports;
    player.range_changed = [&] { reports.push_back(game.GetWaterTileRange(0)); };
    AdjustTradeRouteWaterRange water;
    check(water.Initialize(args) && water.Apply(player) && reports.empty(), "missing Amount has no signal");
    values.emplace_back("Amount", "49.75");
    check(water.Initialize(args) && water.Apply(player) && !water.SupportsRemove() && !water.Remove() &&
          game.GetWaterTileRange(0) == 55 && reports == std::vector<Int>{55}, "water range change persists");
    values.back().value = "-1.25";
    check(water.Initialize(args) && water.Apply(player) && reports == std::vector<Int>{55, 53},
          "signed water range rounds down before signaling");
}

void restrictions() {
    c6::Map map{12, 8, true, false};
    Manager game{map};
    auto& player = game.players[0];
    player.Initialize(0, true, {});
    game.players[1].Initialize(1, true, {});
    game.players[2].Initialize(2, true, {});
    game.players[2].major = false;
    std::vector<Int> capacities;
    game.effects.report_capacity = [&](Int id) {
        check(id == 0, "capacity report owner");
        capacities.push_back(player.capacity);
    };
    AdjustTradeRouteCapacity capacity;
    check(capacity.Initialize({}) && capacity.Apply(player, game) && capacities.empty() &&
          capacity.Initialize({.amount_q8 = -257}) && capacity.Apply(player, game) &&
          capacity.Remove(player, game) && capacities == std::vector<Int>{-2, 0},
          "whole trade capacity changes visible before reports");

    const CityID minor{2, 5};
    for (const auto to : {local, minor, foreign}) {
        Route active;
        active.Initialize(to.owner, 10, {0, 15}, home, to, 6);
        active.SetResourceAttached(to.owner + 10, 4);
        game.graph.AddPath(home, to, {1, 2});
        game.graph.AddRoute(home, to, active);
    }
    std::vector<Int> ended;
    game.effects.resource = [&](Int type, CityID from, CityID to) {
        check(to == home && type == from.owner + 10, "cleanup reverses the resource endpoints");
        ended.push_back(from.owner);
    };
    TradeRouteDisable effect;
    check(effect.Initialize({}) && effect.Apply(player, game) && ended.empty() &&
          effect.Initialize({.domestic = true, .international_majors = true, .international_minors = true}) &&
          effect.Apply(player, game) && ended == std::vector<Int>{1, 2, 0} &&
          !game.CountOutgoingRoutes(0), "disable majors before minors and domestic routes");
    check(effect.Apply(player, game) && effect.Remove(player, game) &&
          player.IsDomesticTradeDisabled() && player.IsInternationalMajorsTradeDisabled() &&
          player.IsInternationalMinorsTradeDisabled() && effect.Remove(player, game) &&
          !player.IsDomesticTradeDisabled() && !player.IsInternationalMajorsTradeDisabled() &&
          !player.IsInternationalMinorsTradeDisabled() && !game.CountOutgoingRoutes(0),
          "unstacking leaves cancelled routes inactive");
    check(effect.Initialize({.international_minors = true}) && effect.Apply(player, game) &&
          player.IsInternationalMinorsTradeDisabled() && !player.IsDomesticTradeDisabled() &&
          !player.IsInternationalMajorsTradeDisabled() && effect.Remove(player, game),
          "independent restriction flags");
}

void route_state() {
    Route route;
    check(route.GetID() == -1 && route.GetResourceTypeAttached() == -1 &&
          !route.GetResourceAmountAttached() && route.GetTraderUnit() == UnitID{}, "empty route");
    route.SetResourceAttached(8, -3);
    route.SetFinalizing();
    check(route.finalizing && route.GetResourceTypeAttached() == 8 &&
          route.GetResourceAmountAttached() == -3, "attached amount retained as a signed integer");
    route.Initialize(42, 3, {0, 100}, home, foreign, 2);
    auto key = route.GetTraderUnit();
    key.id = 900;
    check(route.GetID() == 42 && !route.finalizing && key != route.GetTraderUnit() &&
          route.GetTraderUnit() == UnitID{0, 100} && route.GetResourceTypeAttached() == 8 &&
          route.GetResourceAmountAttached() == -3, "initialization preserves attachment and copies unit ID");
}

void city_bonuses() {
    CityTrade c{home};
    verify(AdjustCityTradeRouteYieldForDomestic{}, c, &CityRates::domestic, -512, true);
    verify(AdjustCityTradeRouteYieldForInternational{}, c, &CityRates::international, -512, true);
    verify(AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational{},
           c, &CityRates::foreign_destination_luxury, -257, true);
    verify(AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic{},
           c, &CityRates::domestic_destination_strategic, -512, true);
    verify(AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational{},
           c, &CityRates::foreign_destination_strategic, -512, true);
    verify(AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic{}, c, &CityRates::domestic_bonus, -512, true);
    verify(AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational{},
           c, &CityRates::foreign_bonus, -257, true);
    verify(AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational{},
           c, &CityRates::foreign_luxury, -257, true);
    verify(AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational{},
           c, &CityRates::foreign_strategic, -257, true);
    verify(AdjustCityYieldFromForeignTradeRoutesPassingThrough{}, c, &CityRates::per_foreign_route, -512, true);
    verify(AdjustCityYieldPerMajorTradePartner{}, c, &CityRates::per_major_partner, -257, true);
    verify(AdjustTradeRouteYieldFromOthers{}, c, &CityRates::receive_foreign, -257, false);
    verify(AdjustTradeRouteYieldToOthers{}, c, &CityRates::give_domestic, -257, false, {.domestic = true});
    verify(AdjustTradeRouteYieldToOthers{}, c, &CityRates::give_foreign, -257, false);

    AdjustTradeRouteYieldFromOthers receive;
    constexpr Int low = std::numeric_limits<Int>::min();
    check(receive.Initialize({gold, low}) && !receive.Apply(c) && c.GetFlatYieldBonusFromOthers(gold) == low &&
          !receive.Remove(c) && !c.GetFlatYieldBonusFromOthers(gold), "Q8 minimum negation wraps");
}

void player_bonuses() {
    c6::Map map{44, 26, true, false};
    Manager g{map};
    auto& p = g.players[0];
    verify(AdjustCityStateTradeRouteDistrictYield{}, p, &PlayerRates::city_state_district, -512, true);
    verify(AdjustCityStateTradeRouteFlatYield{}, p, &PlayerRates::city_state, -512, true);
    verify(AdjustTradeRouteYield{}, p, &PlayerRates::flat, -512, false);
    verify(AdjustTradeRouteYieldForDomestic{}, p, &PlayerRates::domestic, -512, false);
    verify(AdjustTradeRouteYieldForDomestic{}, p, &PlayerRates::domestic_overseas,
           -512, false, {.intercontinental = true});
    verify(AdjustTradeRouteYieldForInternational{}, p, &PlayerRates::international, -512, false);
    verify(AdjustTradeRouteYieldForInternational{}, p, &PlayerRates::international_overseas,
           -512, false, {.intercontinental = true});
    verify(AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic{}, p, &PlayerRates::domestic_specialty, -257, false);
    verify(AdjustTradeRouteYieldPerSpecialtyDistrictForInternational{},
           p, &PlayerRates::international_specialty, -257, true);
    verify(AdjustPlayerTradeRouteDestinationYieldForAllyRoute{}, p, &PlayerRates::ally_destination, -257, false);
    verify(AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute{},
           p, &PlayerRates::suzerain_destination, -257, false);
    verify(AdjustPlayerTradeRouteOriginYieldForAllyRoute{}, p, &PlayerRates::ally_origin, -257, false);
    verify(AdjustPlayerTradeRouteOriginYieldForSuzerainRoute{}, p, &PlayerRates::suzerain_origin, -257, false);
    verify(AdjustPlayerTradeRouteYieldPerFollower{}, p, &PlayerRates::per_follower, -257, true);
    verify(AdjustPlayerTradeRouteYieldPerPathTile{}, p, &PlayerRates::path_tile, -257, true);
    verify(AdjustPlayerTradeRouteYieldPerPostInForeignCity{}, p, &PlayerRates::foreign_post, -512, true);
    verify(AdjustPlayerTradeRouteYieldPerPostInOwnCity{}, p, &PlayerRates::own_post, -512, true);

    AdjustPlayerProgressDiffTradeBonus progress;
    g.players[1].technologies = 8;
    g.science = 3;
    p.progress_divisor = 10;
    check(progress.Initialize(3 * 256 + 128) && progress.Apply(p) && p.progress_divisor == 3 &&
          g.GetYieldBonusForProgressDifference(0, 3, 1) == 768 && progress.Remove(p) &&
          p.progress_divisor == -3 && g.GetYieldBonusForProgressDifference(0, 3, 1) == -256,
          "progress effect and removal both replace divisor");
}

void route_endpoints() {
    Route route;
    route.Initialize(1, 3, {0, 10}, home, foreign, 6);
    AdjustTradeRouteYieldChange effect;
    check(!effect.Initialize({.yield = gold, .amount_q8 = 512, .origin = true, .destination = true}) &&
          effect.amount == 2 && !effect.Initialize({.affect_origin = true}) && effect.yield == -1,
          "route effect rejects absent endpoint or yield after storing arguments");
    for (int mask : {1, 2, 3}) {
        const bool origin = mask & 1, destination = mask & 2;
        check(effect.Initialize({.yield = gold, .amount_q8 = -1, .affect_origin = origin,
                                 .affect_destination = destination}) &&
              effect.Apply(route) && route.GetOriginYieldBonus(gold) == (origin ? -256 : 0) &&
              route.GetDestinationYieldBonus(gold) == (destination ? -256 : 0) &&
              effect.Remove(route) && !route.GetOriginYieldBonus(gold) && !route.GetDestinationYieldBonus(gold),
              "route endpoint flags and arithmetic shift");
    }
    check(effect.Initialize({.yield = 6, .amount_q8 = 300, .affect_destination = true}) &&
          effect.Apply(route) && !route.GetDestinationYieldBonus(6) && effect.Remove(route),
          "route accepts non-sentinel unknown definition but ignores out-of-range changes");
}

void plot_bonuses() {
    Player p;
    p.Initialize(0, true, {6, 4, 6});
    AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity local_improvement;
    check(local_improvement.Initialize({.yield = gold, .amount_q8 = 511, .improvement = 3}) &&
          local_improvement.Apply(p) && p.GetInternationalYieldPerImprovementAtOrigin(gold, 3) == 256 &&
          local_improvement.Remove(p) && !p.GetInternationalYieldPerImprovementAtOrigin(gold, 3),
          "international improvement at origin");

    auto verify_ends = [&](auto effect, auto from, auto to, Int type) {
        check(effect.Initialize({.yield = gold, .amount_q8 = 512, .origin = true}) &&
              effect.Apply(p) && !(p.*from)(gold, type) && effect.Remove(p), "missing plot definition");
        for (int mask : {0, 1, 2, 3}) {
            const bool origin = mask & 1, destination = mask & 2;
            check(effect.Initialize({.yield = gold, .amount_q8 = -257, .origin = origin,
                                     .destination = destination, .improvement = 3, .terrain = 5}) &&
                  effect.Apply(p) && (p.*from)(gold, type) == (origin ? -512 : 0) &&
                  (p.*to)(gold, type) == (destination ? -512 : 0) && effect.Remove(p) &&
                  !(p.*from)(gold, type) && !(p.*to)(gold, type), "plot effect endpoint selection");
        }
    };
    verify_ends(AdjustPlayerTradeRouteYieldPerImprovementInTargetCity{},
                &Player::GetOriginYieldPerImprovementAtDestination,
                &Player::GetDestinationYieldPerImprovementAtDestination, 3);
    verify_ends(AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic{},
                &Player::GetOriginYieldPerTerrainForDomestic, &Player::GetDestinationYieldPerTerrainForDomestic, 5);
    verify_ends(AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational{},
                &Player::GetOriginYieldPerTerrainForInternational,
                &Player::GetDestinationYieldPerTerrainForInternational, 5);
}

void percentages() {
    Player p;
    AdjustPlayerTradeRouteYieldModifier ends;
    for (int mask : {0, 1, 2, 3}) {
        const bool origin = mask & 1, destination = mask & 2;
        check(ends.Initialize({.yield = gold, .amount_q8 = -3 * 256 + 51,
                               .origin = origin, .destination = destination}) &&
              ends.Apply(p) && p.GetOriginYieldModifier(gold) == (origin ? 249 : 256) &&
              p.GetDestinationYieldModifier(gold) == (destination ? 249 : 256) &&
              ends.Remove(p) && p.GetOriginYieldModifier(gold) == 256 &&
              p.GetDestinationYieldModifier(gold) == 256, "floor percentage before signed division");
    }

    AdjustPlayerInternationalTradeRouteYieldModifier international;
    check(international.Initialize({gold, -1, gold, 0, 1}, {199, 3000, 199, -399}) &&
          international.Apply(p) && p.GetInternationalYieldModifier(gold) == 258 &&
          p.GetInternationalYieldModifier(0) == 253 && p.GetInternationalYieldModifier(1) == 256 &&
          international.Remove(p) && p.GetInternationalYieldModifier(gold) == 256 &&
          p.GetInternationalYieldModifier(0) == 256, "divide each matching row before adding duplicates");
    check(international.Initialize(std::vector<Int>(34, gold), std::vector<Int>(35, 100)) &&
          international.yields.size() == 32 && international.amounts_q8.size() == 32 &&
          international.Apply(p) && p.GetInternationalYieldModifier(gold) == 288 &&
          international.Remove(p) && international.Initialize({}, {700}) && international.Apply(p) &&
          p.GetInternationalYieldModifier(gold) == 256, "two independent 32-entry lists and reset");
}

void live_yields() {
    c6::Map map{44, 26, true, false};
    Manager g{map};
    g.cities = {{home, 0}, {local, 2}, {foreign, 4}};
    auto& a = g.cities[0];
    auto& b = g.cities[1];
    auto& c = g.cities[2];
    a.bonus = 3;
    c.luxury = 2;
    auto& p = g.players[0];
    g.players[1].major = true;
    Route route;
    route.Initialize(1, 0, {0, 10}, home, foreign, 6);
    g.graph.AddPath(home, foreign, {0, 1, 2, 3, 4});
    g.graph.AddRoute(home, foreign, route);
    auto& active = *g.graph.EditRoute(home, foreign);

    AdjustTradeRouteYield flat;
    AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational bonus;
    AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational luxury;
    AdjustTradeRouteYieldToOthers gift;
    AdjustTradeRouteYieldFromOthers receive;
    AdjustTradeRouteYieldChange ends;
    check(flat.Initialize({gold, 511}) && !flat.Apply(p) &&
          bonus.Initialize({gold, 35}) && bonus.Apply(a) && luxury.Initialize({gold, 19}) && luxury.Apply(a) &&
          gift.Initialize({gold, 7}) && !gift.Apply(c) && receive.Initialize({gold, 51}) && !receive.Apply(c) &&
          ends.Initialize({.yield = gold, .amount_q8 = 257, .affect_destination = true}) && ends.Apply(active),
          "attach foreign effects to live cities, player and edge");
    check(g.CalculateYieldFromOutgoingRoutes(home, gold) == 256 + 3 * 35 + 2 * 19 + 7 &&
          g.CalculateYieldFromIncomingRoutes(foreign, gold) == 51,
          "destination-only edge bonus is stored but neither route calculation reads it");
    check(ends.Remove(active) && ends.Initialize({.yield = gold, .amount_q8 = 257, .affect_origin = true}) &&
          ends.Apply(active) && g.CalculateYieldFromIncomingRoutes(foreign, gold) == 307 &&
          g.CalculateYieldFromOutgoingRoutes(home, gold) == 662, "both calculations read live origin bonus");
    check(!gift.Remove(c) && gift.Initialize({.yield = gold, .amount_q8 = 57, .domestic = true}) &&
          !gift.Apply(b) && bonus.Remove(a) && luxury.Remove(a) && ends.Remove(active) &&
          g.CalculateYieldFromOutgoingRoutes(home, gold) == 256 &&
          g.CalculateOriginYieldFromModifiers(home, local, gold, -1, false) == 313,
          "domestic gift and removal on live foreign edge");
}
} // namespace

int main() {
    try {
        meeting_capacity();
        route_limits();
        restrictions();
        route_state();
        city_bonuses();
        player_bonuses();
        route_endpoints();
        plot_bonuses();
        percentages();
        live_yields();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2347c10 AdjustCityStateTradeRouteDistrictYield::GetTypeName
// XP2 test 0x2347c20 AdjustCityStateTradeRouteDistrictYield::GetTypeInfo
// XP2 test 0x24314c0 AdjustCityStateTradeRouteDistrictYield::~AdjustCityStateTradeRouteDistrictYield
// XP2 test 0x2478f50 AdjustCityStateTradeRouteDistrictYield::AdjustCityStateTradeRouteDistrictYield

// XP2 test 0x2347d90 AdjustCityStateTradeRouteFlatYield::GetTypeName
// XP2 test 0x2347da0 AdjustCityStateTradeRouteFlatYield::GetTypeInfo
// XP2 test 0x24314e0 AdjustCityStateTradeRouteFlatYield::~AdjustCityStateTradeRouteFlatYield
// XP2 test 0x24794b0 AdjustCityStateTradeRouteFlatYield::AdjustCityStateTradeRouteFlatYield

// XP2 test 0x2348030 AdjustCityTradeRouteYieldForDomestic::GetTypeName
// XP2 test 0x2348040 AdjustCityTradeRouteYieldForDomestic::GetTypeInfo
// XP2 test 0x2431520 AdjustCityTradeRouteYieldForDomestic::~AdjustCityTradeRouteYieldForDomestic
// XP2 test 0x2479f70 AdjustCityTradeRouteYieldForDomestic::AdjustCityTradeRouteYieldForDomestic

// XP2 test 0x23481b0 AdjustCityTradeRouteYieldForInternational::GetTypeName
// XP2 test 0x23481c0 AdjustCityTradeRouteYieldForInternational::GetTypeInfo
// XP2 test 0x2431540 AdjustCityTradeRouteYieldForInternational::~AdjustCityTradeRouteYieldForInternational
// XP2 test 0x247a4d0 AdjustCityTradeRouteYieldForInternational::AdjustCityTradeRouteYieldForInternational

// XP2 test 0x2348330 AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeName
// XP2 test 0x2348340 AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::GetTypeInfo
// XP2 test 0x2431560 AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::~AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational
// XP2 test 0x247aa60 AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational

// XP2 test 0x23484b0 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeName
// XP2 test 0x23484c0 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::GetTypeInfo
// XP2 test 0x2431580 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic
// XP2 test 0x247afd0 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic

// XP2 test 0x2348630 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeName
// XP2 test 0x2348640 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::GetTypeInfo
// XP2 test 0x24315a0 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::~AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational
// XP2 test 0x247b530 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational

// XP2 test 0x23487b0 AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeName
// XP2 test 0x23487c0 AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::GetTypeInfo
// XP2 test 0x24315c0 AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::~AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic
// XP2 test 0x247ba90 AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic

// XP2 test 0x2348930 AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeName
// XP2 test 0x2348940 AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::GetTypeInfo
// XP2 test 0x24315e0 AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::~AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational
// XP2 test 0x247c020 AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational

// XP2 test 0x2348ab0 AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeName
// XP2 test 0x2348ac0 AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::GetTypeInfo
// XP2 test 0x2431600 AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::~AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational
// XP2 test 0x247c5c0 AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational

// XP2 test 0x2348c30 AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeName
// XP2 test 0x2348c40 AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::GetTypeInfo
// XP2 test 0x2431620 AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::~AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational
// XP2 test 0x247cb60 AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational

// XP2 test 0x2349050 AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeName
// XP2 test 0x2349060 AdjustCityYieldFromForeignTradeRoutesPassingThrough::GetTypeInfo
// XP2 test 0x2431690 AdjustCityYieldFromForeignTradeRoutesPassingThrough::~AdjustCityYieldFromForeignTradeRoutesPassingThrough
// XP2 test 0x247d6d0 AdjustCityYieldFromForeignTradeRoutesPassingThrough::AdjustCityYieldFromForeignTradeRoutesPassingThrough

// XP2 test 0x23496b0 AdjustCityYieldPerMajorTradePartner::GetTypeName
// XP2 test 0x23496c0 AdjustCityYieldPerMajorTradePartner::GetTypeInfo
// XP2 test 0x2431740 AdjustCityYieldPerMajorTradePartner::~AdjustCityYieldPerMajorTradePartner
// XP2 test 0x247ed20 AdjustCityYieldPerMajorTradePartner::AdjustCityYieldPerMajorTradePartner

// XP2 test 0x234c500 AdjustForbidLandRoute::GetTypeName
// XP2 test 0x234c510 AdjustForbidLandRoute::GetTypeInfo
// XP2 test 0x2431ca0 AdjustForbidLandRoute::~AdjustForbidLandRoute
// XP2 test 0x248aa60 AdjustForbidLandRoute::AdjustForbidLandRoute

// XP2 test 0x234c5f0 AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeName
// XP2 test 0x234c600 AdjustFreeCivicBoostFirstTradingPostEachCiv::GetTypeInfo
// XP2 test 0x2431cc0 AdjustFreeCivicBoostFirstTradingPostEachCiv::~AdjustFreeCivicBoostFirstTradingPostEachCiv
// XP2 test 0x248afc0 AdjustFreeCivicBoostFirstTradingPostEachCiv::AdjustFreeCivicBoostFirstTradingPostEachCiv

// XP2 test 0x234c7d0 AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName
// XP2 test 0x234c7e0 AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo
// XP2 test 0x2431d00 AdjustFreeTechBoostFirstTradingPostEachCiv::~AdjustFreeTechBoostFirstTradingPostEachCiv
// XP2 test 0x248ba80 AdjustFreeTechBoostFirstTradingPostEachCiv::AdjustFreeTechBoostFirstTradingPostEachCiv

// XP2 test 0x234ecb0 AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeName
// XP2 test 0x234ecc0 AdjustPlayerInternationalTradeRouteYieldModifier::GetTypeInfo
// XP2 test 0x2432120 AdjustPlayerInternationalTradeRouteYieldModifier::~AdjustPlayerInternationalTradeRouteYieldModifier
// XP2 test 0x2432150 AdjustPlayerInternationalTradeRouteYieldModifier::~AdjustPlayerInternationalTradeRouteYieldModifier
// XP2 test 0x2496d20 AdjustPlayerInternationalTradeRouteYieldModifier::AdjustPlayerInternationalTradeRouteYieldModifier

// XP2 test 0x234efd0 AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeName
// XP2 test 0x234efe0 AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::GetTypeInfo
// XP2 test 0x2432170 AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::~AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity
// XP2 test 0x24972c0 AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity

// XP2 test 0x234f9a0 AdjustPlayerProgressDiffTradeBonus::GetTypeName
// XP2 test 0x234f9b0 AdjustPlayerProgressDiffTradeBonus::GetTypeInfo
// XP2 test 0x24322b0 AdjustPlayerProgressDiffTradeBonus::~AdjustPlayerProgressDiffTradeBonus
// XP2 test 0x249a880 AdjustPlayerProgressDiffTradeBonus::AdjustPlayerProgressDiffTradeBonus

// XP2 test 0x2350df0 AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeName
// XP2 test 0x2350e00 AdjustPlayerTradeRouteDestinationYieldForAllyRoute::GetTypeInfo
// XP2 test 0x2432470 AdjustPlayerTradeRouteDestinationYieldForAllyRoute::~AdjustPlayerTradeRouteDestinationYieldForAllyRoute
// XP2 test 0x249eb10 AdjustPlayerTradeRouteDestinationYieldForAllyRoute::AdjustPlayerTradeRouteDestinationYieldForAllyRoute

// XP2 test 0x2350f70 AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeName
// XP2 test 0x2350f80 AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::GetTypeInfo
// XP2 test 0x2432490 AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::~AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute
// XP2 test 0x249f0b0 AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute

// XP2 test 0x23510f0 AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeName
// XP2 test 0x2351100 AdjustPlayerTradeRouteOriginYieldForAllyRoute::GetTypeInfo
// XP2 test 0x24324b0 AdjustPlayerTradeRouteOriginYieldForAllyRoute::~AdjustPlayerTradeRouteOriginYieldForAllyRoute
// XP2 test 0x249f650 AdjustPlayerTradeRouteOriginYieldForAllyRoute::AdjustPlayerTradeRouteOriginYieldForAllyRoute

// XP2 test 0x2351270 AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName
// XP2 test 0x2351280 AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo
// XP2 test 0x24324d0 AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::~AdjustPlayerTradeRouteOriginYieldForSuzerainRoute
// XP2 test 0x249fbf0 AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute

// XP2 test 0x23a8000 AdjustPlayerTradeRouteYieldModifier::GetTypeName
// XP2 test 0x23a8010 AdjustPlayerTradeRouteYieldModifier::GetTypeInfo
// XP2 test 0x2436370 AdjustPlayerTradeRouteYieldModifier::~AdjustPlayerTradeRouteYieldModifier
// XP2 test 0x25906f0 AdjustPlayerTradeRouteYieldModifier::AdjustPlayerTradeRouteYieldModifier

// XP2 test 0x23514d0 AdjustPlayerTradeRouteYieldPerFollower::GetTypeName
// XP2 test 0x23514e0 AdjustPlayerTradeRouteYieldPerFollower::GetTypeInfo
// XP2 test 0x2432510 AdjustPlayerTradeRouteYieldPerFollower::~AdjustPlayerTradeRouteYieldPerFollower
// XP2 test 0x24a06f0 AdjustPlayerTradeRouteYieldPerFollower::AdjustPlayerTradeRouteYieldPerFollower

// XP2 test 0x2351660 AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeName
// XP2 test 0x2351670 AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::GetTypeInfo
// XP2 test 0x2432530 AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::~AdjustPlayerTradeRouteYieldPerImprovementInTargetCity
// XP2 test 0x24a0c60 AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity

// XP2 test 0x2351910 AdjustPlayerTradeRouteYieldPerPathTile::GetTypeName
// XP2 test 0x2351920 AdjustPlayerTradeRouteYieldPerPathTile::GetTypeInfo
// XP2 test 0x2432550 AdjustPlayerTradeRouteYieldPerPathTile::~AdjustPlayerTradeRouteYieldPerPathTile
// XP2 test 0x24a11f0 AdjustPlayerTradeRouteYieldPerPathTile::AdjustPlayerTradeRouteYieldPerPathTile

// XP2 test 0x2351aa0 AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeName
// XP2 test 0x2351ab0 AdjustPlayerTradeRouteYieldPerPostInForeignCity::GetTypeInfo
// XP2 test 0x2432570 AdjustPlayerTradeRouteYieldPerPostInForeignCity::~AdjustPlayerTradeRouteYieldPerPostInForeignCity
// XP2 test 0x24a1760 AdjustPlayerTradeRouteYieldPerPostInForeignCity::AdjustPlayerTradeRouteYieldPerPostInForeignCity

// XP2 test 0x2351c20 AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeName
// XP2 test 0x2351c30 AdjustPlayerTradeRouteYieldPerPostInOwnCity::GetTypeInfo
// XP2 test 0x2432590 AdjustPlayerTradeRouteYieldPerPostInOwnCity::~AdjustPlayerTradeRouteYieldPerPostInOwnCity
// XP2 test 0x24a1cc0 AdjustPlayerTradeRouteYieldPerPostInOwnCity::AdjustPlayerTradeRouteYieldPerPostInOwnCity

// XP2 test 0x23d5940 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeName
// XP2 test 0x23d5950 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::GetTypeInfo
// XP2 test 0x2438140 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic
// XP2 test 0x2607c80 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic

// XP2 test 0x23d5bf0 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeName
// XP2 test 0x23d5c00 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::GetTypeInfo
// XP2 test 0x2438160 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::~AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational
// XP2 test 0x26081e0 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational

// XP2 test 0x23547d0 AdjustTradeRouteCapacity::GetTypeName
// XP2 test 0x23547e0 AdjustTradeRouteCapacity::GetTypeInfo
// XP2 test 0x2432a70 AdjustTradeRouteCapacity::~AdjustTradeRouteCapacity
// XP2 test 0x24ad4c0 AdjustTradeRouteCapacity::AdjustTradeRouteCapacity

// XP2 test 0x23548b0 AdjustTradeRouteCapacityOnMeeting::GetTypeName
// XP2 test 0x23548c0 AdjustTradeRouteCapacityOnMeeting::GetTypeInfo
// XP2 test 0x2432a90 AdjustTradeRouteCapacityOnMeeting::~AdjustTradeRouteCapacityOnMeeting
// XP2 test 0x24ada20 AdjustTradeRouteCapacityOnMeeting::AdjustTradeRouteCapacityOnMeeting

// XP2 test 0x23549a0 AdjustTradeRouteWaterRange::GetTypeName
// XP2 test 0x23549b0 AdjustTradeRouteWaterRange::GetTypeInfo
// XP2 test 0x2432ab0 AdjustTradeRouteWaterRange::~AdjustTradeRouteWaterRange
// XP2 test 0x24adf80 AdjustTradeRouteWaterRange::AdjustTradeRouteWaterRange

// XP2 test 0x2354a80 AdjustTradeRouteYield::GetTypeName
// XP2 test 0x2354a90 AdjustTradeRouteYield::GetTypeInfo
// XP2 test 0x2432ad0 AdjustTradeRouteYield::~AdjustTradeRouteYield
// XP2 test 0x24ae510 AdjustTradeRouteYield::AdjustTradeRouteYield

// XP2 test 0x23a88e0 AdjustTradeRouteYieldChange::GetTypeName
// XP2 test 0x23a88f0 AdjustTradeRouteYieldChange::GetTypeInfo
// XP2 test 0x2436430 AdjustTradeRouteYieldChange::~AdjustTradeRouteYieldChange
// XP2 test 0x2592770 AdjustTradeRouteYieldChange::AdjustTradeRouteYieldChange

// XP2 test 0x2354c00 AdjustTradeRouteYieldForDomestic::GetTypeName
// XP2 test 0x2354c10 AdjustTradeRouteYieldForDomestic::GetTypeInfo
// XP2 test 0x2432af0 AdjustTradeRouteYieldForDomestic::~AdjustTradeRouteYieldForDomestic
// XP2 test 0x24aeac0 AdjustTradeRouteYieldForDomestic::AdjustTradeRouteYieldForDomestic

// XP2 test 0x2354db0 AdjustTradeRouteYieldForInternational::GetTypeName
// XP2 test 0x2354dc0 AdjustTradeRouteYieldForInternational::GetTypeInfo
// XP2 test 0x2432b10 AdjustTradeRouteYieldForInternational::~AdjustTradeRouteYieldForInternational
// XP2 test 0x24af070 AdjustTradeRouteYieldForInternational::AdjustTradeRouteYieldForInternational

// XP2 test 0x2354f60 AdjustTradeRouteYieldFromOthers::GetTypeName
// XP2 test 0x2354f70 AdjustTradeRouteYieldFromOthers::GetTypeInfo
// XP2 test 0x2432b30 AdjustTradeRouteYieldFromOthers::~AdjustTradeRouteYieldFromOthers
// XP2 test 0x24af610 AdjustTradeRouteYieldFromOthers::AdjustTradeRouteYieldFromOthers

// XP2 test 0x23550e0 AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeName
// XP2 test 0x23550f0 AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::GetTypeInfo
// XP2 test 0x2432b50 AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::~AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic
// XP2 test 0x24afbb0 AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic

// XP2 test 0x23a8bc0 AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeName
// XP2 test 0x23a8bd0 AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::GetTypeInfo
// XP2 test 0x2436450 AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::~AdjustTradeRouteYieldPerSpecialtyDistrictForInternational
// XP2 test 0x2592d20 AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational

// XP2 test 0x23a8d40 AdjustTradeRouteYieldToOthers::GetTypeName
// XP2 test 0x23a8d50 AdjustTradeRouteYieldToOthers::GetTypeInfo
// XP2 test 0x2436470 AdjustTradeRouteYieldToOthers::~AdjustTradeRouteYieldToOthers
// XP2 test 0x25932d0 AdjustTradeRouteYieldToOthers::AdjustTradeRouteYieldToOthers

// XP2 test 0x2369cb0 GrantCityRoadToCapital::GetTypeName
// XP2 test 0x2369cc0 GrantCityRoadToCapital::GetTypeInfo
// XP2 test 0x24343b0 GrantCityRoadToCapital::~GrantCityRoadToCapital
// XP2 test 0x24e2f00 GrantCityRoadToCapital::GrantCityRoadToCapital

// XP2 test 0x2369d60 GrantCityTradingPost::GetTypeName
// XP2 test 0x2369d70 GrantCityTradingPost::GetTypeInfo
// XP2 test 0x24343d0 GrantCityTradingPost::~GrantCityTradingPost
// XP2 test 0x24e3440 GrantCityTradingPost::GrantCityTradingPost

// XP2 test 0x23dd170 GrantRouteInRadius::GetTypeName
// XP2 test 0x23dd180 GrantRouteInRadius::GetTypeInfo
// XP2 test 0x2438bc0 GrantRouteInRadius::~GrantRouteInRadius
// XP2 test 0x261fa80 GrantRouteInRadius::GrantRouteInRadius

// XP2 test 0x23dd900 TradeRouteDisable::GetTypeName
// XP2 test 0x23dd910 TradeRouteDisable::GetTypeInfo
// XP2 test 0x2438c60 TradeRouteDisable::~TradeRouteDisable
// XP2 test 0x2621740 TradeRouteDisable::TradeRouteDisable
