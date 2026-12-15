#include "GameEffects/Effects/Trade.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "CityProductionFixture.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace Simulation::TradeEffects;
using namespace Simulation::Trade;
constexpr CityID home{0, 7}, local{0, 9}, foreign{1, 8};
constexpr Int gold = 2;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

// A negative fraction distinguishes arithmetic shift from truncation and raw Q8.
template<class Effect, class Target, class Row>
void verify(Effect effect, Target& target, Row field, Int expected, bool result, Arguments args = {}) {
    auto& value = [&]() -> Int& {
        if constexpr (std::is_same_v<Target, GameCore::City::Trade>) return (target.*field)[gold].raw;
        else return target.rates[gold].*field;
    }();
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
    GameCore::Map::IInstance map{8, 1, false, false};
    GameCore::Trade::Manager game{map};
    auto& player = game.players[0];
    auto& other = game.players[1];
    player.Initialize(0, true, {});
    other.Initialize(1, true, {});
    player.major = other.major = true;
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.trade.emplace(game, 0);
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>(live, "1");
    check(effect->SupportsRemove() && effect->Apply(live.recipient, 0) && effect->Apply(live.recipient, 0) &&
          player.GetTradeRouteCapacityIncreaseOnMeeting() == 2 && player.capacity == 0, "stack future meeting bonuses");
    player.OnPlayersMet(game, &other, &player);
    check(player.capacity == 2 && effect->Remove(live.recipient, 0) && player.capacity == 2, "keep capacity already earned");
    player.OnPlayersMet(game, &player, &other);
    check(player.capacity == 3 && effect->Remove(live.recipient, 0) && player.GetTradeRouteCapacityIncreaseOnMeeting() == 0,
          "one remaining Joao bonus");
    live.definition->arguments.front().value = "-1.25";
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) && player.meeting_capacity == -2 &&
          effect->Remove(live.recipient, 0) && player.meeting_capacity == 0, "negative fractions floor before negation");
    live.definition->arguments.clear();
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) && player.meeting_capacity == 0,
          "missing Amount resets the effect");
}

void route_limits() {
    GameCore::Map::IInstance map{8, 1, false, false};
    GameCore::Trade::Manager game{map};
    game.plots[0].owner = 0;
    game.plots[1].owner = 1;
    auto& player = game.players[0];
    Simulation::Modifiers::ModifierArguments values;
    GameEffects::ArgumentProcessor args(values, {});
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.trade.emplace(game, 0);
    using Limit = GameEffects::Effects::AdjustForbidLandRoute;
    auto international = Simulation::Test::CreateAmount<Limit>(live, nullptr);
    auto domestic = Simulation::Test::CreateAmount<Limit>(live, "true", "Domestic");
    check(international->SupportsRemove() && international->Apply(live.recipient, 0) &&
          game.IsLandRouteAllowed(0, {0, 0}) && !game.IsLandRouteAllowed(0, {1, 0}),
          "missing Domestic restricts only foreign destinations");
    check(domestic->Apply(live.recipient, 0) && domestic->Apply(live.recipient, 1) &&
          domestic->Remove(live.recipient, 1) && !game.IsLandRouteAllowed(0, {0, 0}) &&
          !game.IsLandRouteAllowed(0, {1, 0}) && domestic->Remove(live.recipient, 0) &&
          game.IsLandRouteAllowed(0, {0, 0}) && !game.IsLandRouteAllowed(0, {1, 0}) &&
          international->Remove(live.recipient, 0) && game.IsLandRouteAllowed(0, {1, 0}),
          "independent land restriction stacks");

    game.water_refuel = 6;
    std::vector<Int> reports;
    player.range_changed = [&] { reports.push_back(game.GetWaterTileRange(0)); };
    GameEffects::Effects::AdjustTradeRouteWaterRange water;
    check(water.Initialize(args) && water.Apply(player) && reports.empty(), "missing Amount has no signal");
    values.emplace_back("Amount", "49.75");
    check(water.Initialize(args) && water.Apply(player) && !water.SupportsRemove() && !water.Remove() &&
          game.GetWaterTileRange(0) == 55 && reports == std::vector<Int>{55}, "water range change persists");
    values.back().value = "-1.25";
    check(water.Initialize(args) && water.Apply(player) && reports == std::vector<Int>{55, 53},
          "signed water range rounds down before signaling");
}

void restrictions() {
    GameCore::Map::IInstance map{12, 8, true, false};
    GameCore::Trade::Manager game{map};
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
    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.trade.emplace(game, 0);
    auto capacity = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustTradeRouteCapacity>(live, nullptr);
    check(capacity->Apply(live.recipient, 0) && capacities.empty(), "missing Amount sends no report");
    live.definition->arguments = {{"Amount", "-1.00390625"}};
    check(capacity->Initialize(live.params) && capacity->Apply(live.recipient, 0) &&
          capacity->Remove(live.recipient, 0) && capacities == std::vector<Int>{-2, 0},
          "whole trade capacity changes visible before reports");

    const CityID minor{2, 5};
    for (const auto to : {local, minor, foreign}) {
        GameCore::Trade::Route active;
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
    GameEffects::Effects::TradeRouteDisable effect;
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
    GameCore::Trade::Route route;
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
    GameCore::City::Trade c{home};
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic{}, c, &GameCore::City::Trade::m_axFlatYieldBonusForDomestic, -512, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldForInternational{}, c, &GameCore::City::Trade::m_axFlatYieldBonusForInternational, -512, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational{},
           c, &GameCore::City::Trade::m_axYieldPerDestinationLuxuryResourceForInternational, -257, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic{},
           c, &GameCore::City::Trade::m_axYieldPerDestinationStrategicResourceForDomestic, -512, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational{},
           c, &GameCore::City::Trade::m_axYieldPerDestinationStrategicResourceForInternational, -512, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic{}, c, &GameCore::City::Trade::m_axYieldPerLocalBonusResourceForDomestic, -512, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational{},
           c, &GameCore::City::Trade::m_axYieldPerLocalBonusResourceForInternational, -257, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational{},
           c, &GameCore::City::Trade::m_axYieldPerLocalLuxuryResourceForInternational, -257, true);
    verify(GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational{},
           c, &GameCore::City::Trade::m_axYieldPerLocalStrategicResourceForInternational, -257, true);
    verify(GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough{}, c, &GameCore::City::Trade::m_axYieldFromForeignRoutesPassingThrough, -512, true);
    verify(GameEffects::Effects::AdjustCityYieldPerMajorTradePartner{}, c, &GameCore::City::Trade::m_axYieldPerMajorTradePartner, -257, true);
    verify(GameEffects::Effects::AdjustTradeRouteYieldFromOthers{}, c, &GameCore::City::Trade::m_axFlatYieldBonusFromOthers, -257, false);
    verify(GameEffects::Effects::AdjustTradeRouteYieldToOthers{}, c, &GameCore::City::Trade::m_axFlatYieldBonusToOthersForDomestic, -257, false, {.domestic = true});
    verify(GameEffects::Effects::AdjustTradeRouteYieldToOthers{}, c, &GameCore::City::Trade::m_axFlatYieldBonusToOthers, -257, false);

    GameEffects::Effects::AdjustTradeRouteYieldFromOthers receive;
    constexpr Int low = std::numeric_limits<Int>::min();
    check(receive.Initialize({gold, low}) && !receive.Apply(c) && c.GetFlatYieldBonusFromOthers(GameCore::YieldTypes{gold}).raw == low &&
          !receive.Remove(c) && !c.GetFlatYieldBonusFromOthers(GameCore::YieldTypes{gold}).raw, "Q8 minimum negation wraps");
}

void player_bonuses() {
    GameCore::Map::IInstance map{44, 26, true, false};
    GameCore::Trade::Manager g{map};
    auto& p = g.players[0];
    verify(GameEffects::Effects::AdjustCityStateTradeRouteDistrictYield{}, p, &PlayerRates::city_state_district, -512, true);
    verify(GameEffects::Effects::AdjustCityStateTradeRouteFlatYield{}, p, &PlayerRates::city_state, -512, true);
    verify(GameEffects::Effects::AdjustTradeRouteYield{}, p, &PlayerRates::flat, -512, false);
    verify(GameEffects::Effects::AdjustTradeRouteYieldForDomestic{}, p, &PlayerRates::domestic, -512, false);
    verify(GameEffects::Effects::AdjustTradeRouteYieldForDomestic{}, p, &PlayerRates::domestic_overseas,
           -512, false, {.intercontinental = true});
    verify(GameEffects::Effects::AdjustTradeRouteYieldForInternational{}, p, &PlayerRates::international, -512, false);
    verify(GameEffects::Effects::AdjustTradeRouteYieldForInternational{}, p, &PlayerRates::international_overseas,
           -512, false, {.intercontinental = true});
    verify(GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic{}, p, &PlayerRates::domestic_specialty, -257, false);
    verify(GameEffects::Effects::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational{},
           p, &PlayerRates::international_specialty, -257, true);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForAllyRoute{}, p, &PlayerRates::ally_destination, -257, false);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute{},
           p, &PlayerRates::suzerain_destination, -257, false);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForAllyRoute{}, p, &PlayerRates::ally_origin, -257, false);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute{}, p, &PlayerRates::suzerain_origin, -257, false);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerFollower{}, p, &PlayerRates::per_follower, -257, true);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPathTile{}, p, &PlayerRates::path_tile, -257, true);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInForeignCity{}, p, &PlayerRates::foreign_post, -512, true);
    verify(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerPostInOwnCity{}, p, &PlayerRates::own_post, -512, true);

    Simulation::Test::PlayerAmountFixture live;
    live.upkeep.trade.emplace(g, 0);
    auto progress = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>(
        live, "3.5", "TechCivicsPerYield");
    g.players[1].technologies = 8;
    g.science = 3;
    p.progress_divisor = 10;
    check(progress->Apply(live.recipient, 0) && p.progress_divisor == 3 &&
          g.GetYieldBonusForProgressDifference(0, 3, 1) == 768 && progress->Remove(live.recipient, 0) &&
          p.progress_divisor == -3 && g.GetYieldBonusForProgressDifference(0, 3, 1) == -256,
          "progress effect and removal both replace divisor");
}

void route_endpoints() {
    GameCore::Trade::Route route;
    route.Initialize(1, 3, {0, 10}, home, foreign, 6);
    GameEffects::Effects::AdjustTradeRouteYieldChange effect;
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
    GameCore::Player::Trade p;
    p.Initialize(0, true, {6, 4, 6});
    GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity local_improvement;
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
    verify_ends(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity{},
                &GameCore::Player::Trade::GetOriginYieldPerImprovementAtDestination,
                &GameCore::Player::Trade::GetDestinationYieldPerImprovementAtDestination, 3);
    verify_ends(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic{},
                &GameCore::Player::Trade::GetOriginYieldPerTerrainForDomestic, &GameCore::Player::Trade::GetDestinationYieldPerTerrainForDomestic, 5);
    verify_ends(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational{},
                &GameCore::Player::Trade::GetOriginYieldPerTerrainForInternational,
                &GameCore::Player::Trade::GetDestinationYieldPerTerrainForInternational, 5);
}

void percentages() {
    GameCore::Player::Trade p;
    GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier ends;
    for (int mask : {0, 1, 2, 3}) {
        const bool origin = mask & 1, destination = mask & 2;
        check(ends.Initialize({.yield = gold, .amount_q8 = -3 * 256 + 51,
                               .origin = origin, .destination = destination}) &&
              ends.Apply(p) && p.GetOriginYieldModifier(gold) == (origin ? 249 : 256) &&
              p.GetDestinationYieldModifier(gold) == (destination ? 249 : 256) &&
              ends.Remove(p) && p.GetOriginYieldModifier(gold) == 256 &&
              p.GetDestinationYieldModifier(gold) == 256, "floor percentage before signed division");
    }

    using Effect = GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldModifier;
    static_assert(sizeof(Effect) == 56 && std::is_base_of_v<GameEffects::Effects::PlayerEffect, Effect>);
    Simulation::Test::CityProductionFixture f;
    auto& subject = f.game.players[0];
    subject.id = 0;
    auto object = std::make_shared<GameEffects::Objects::Player>(f.objects, &subject, 0, 0);
    Effect fresh;
    check(fresh.Apply(&subject) && fresh.Remove(&subject), "empty trade effects need no trade manager");
    auto& yields = const_cast<GameCore::Definition::YieldCollection&>(GameCore::Definitions::GetYieldDefinitions());
    for (auto index : {gold, 0, 1}) {
        auto row = std::make_unique<GameCore::Definition::Yield>();
        row->SetYieldType(("Y" + std::to_string(index)).c_str());
        row->SetCollectionIndex(index);
        yields.push_back(std::move(row));
    }
    f.definition->arguments = {{"YieldType", "Y2, unknown, Y2, Y0, Y1"}, {"Amount", "0.77734375, 0.77734375, -1.55859375"}};
    GameEffects::Factories::EffectFactory<Effect> factory;
    auto international = factory.Create(f.params);
    check(international && f.owner.use_count() == 2 && f.ref.use_count() == 2 &&
          !international->Apply(f.owner, 9) && !international->Remove(f.owner, 9) &&
          !international->Apply(object, 9) && !international->Remove(object, 9),
          "missing player interface or unbound trade cannot apply a populated effect");

    auto& owner = f.roster.grants;
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    Simulation::PlayerUpkeep upkeep{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, resources};
    GameCore::Trade::Manager manager{f.map};
    f.roster.manager.upkeep = &upkeep;
    upkeep.trade.emplace(manager, 0);
    check(!international->Apply(object, 9) && manager.players.empty(), "trade lookup does not create a player");
    auto& target = manager.players[0];
    check(international->Apply(object, 9) && target.GetInternationalYieldModifier(gold) == 258 &&
          target.GetInternationalYieldModifier(0) == 253 && target.GetInternationalYieldModifier(1) == 256 &&
          international->Remove(f.subject, 9) && target.GetInternationalYieldModifier(gold) == 256 &&
          target.GetInternationalYieldModifier(0) == 256, "divide duplicates separately and skip unmatched yields");

    std::string types, amounts;
    for (int i = 0; i < 34; ++i) {
        types += "Y2,";
        amounts += "0.390625,";
    }
    f.definition->arguments = {{"YieldType", types}, {"Amount", amounts}};
    check(international->Initialize(f.params) && international->Apply(object, 9) &&
          target.GetInternationalYieldModifier(gold) == 288 && international->Remove(object, 9),
          "lists truncate at 32 entries");
    f.definition->arguments = {{"Amount", "7"}};
    check(international->Initialize(f.params) && international->Apply(object, 9) &&
          target.GetInternationalYieldModifier(gold) == 256, "empty yield reinitialization");
    f.roster.manager.upkeep = nullptr;
}

void live_yields() {
    GameCore::Map::IInstance map{44, 26, true, false};
    GameCore::Trade::Manager g{map};
    g.cities = {{home, 0}, {local, 2}, {foreign, 4}};
    auto& a = g.cities[0];
    auto& b = g.cities[1];
    auto& c = g.cities[2];
    a.bonus = 3;
    c.luxury = 2;
    auto& p = g.players[0];
    g.players[1].major = true;
    GameCore::Trade::Route route;
    route.Initialize(1, 0, {0, 10}, home, foreign, 6);
    g.graph.AddPath(home, foreign, {0, 1, 2, 3, 4});
    g.graph.AddRoute(home, foreign, route);
    auto& active = *g.graph.EditRoute(home, foreign);

    GameEffects::Effects::AdjustTradeRouteYield flat;
    GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational bonus;
    GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational luxury;
    GameEffects::Effects::AdjustTradeRouteYieldToOthers gift;
    GameEffects::Effects::AdjustTradeRouteYieldFromOthers receive;
    GameEffects::Effects::AdjustTradeRouteYieldChange ends;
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

// XP2 test 0x2478f50 AdjustCityStateTradeRouteDistrictYield::AdjustCityStateTradeRouteDistrictYield

// XP2 test 0x24794b0 AdjustCityStateTradeRouteFlatYield::AdjustCityStateTradeRouteFlatYield

// XP2 test 0x2479f70 AdjustCityTradeRouteYieldForDomestic::AdjustCityTradeRouteYieldForDomestic

// XP2 test 0x247a4d0 AdjustCityTradeRouteYieldForInternational::AdjustCityTradeRouteYieldForInternational

// XP2 test 0x247aa60 AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational::AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational

// XP2 test 0x247afd0 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic

// XP2 test 0x247b530 AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational

// XP2 test 0x247ba90 AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic

// XP2 test 0x247c020 AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational::AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational

// XP2 test 0x247c5c0 AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational::AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational

// XP2 test 0x247cb60 AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational::AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational

// XP2 test 0x247d6d0 AdjustCityYieldFromForeignTradeRoutesPassingThrough::AdjustCityYieldFromForeignTradeRoutesPassingThrough

// XP2 test 0x247ed20 AdjustCityYieldPerMajorTradePartner::AdjustCityYieldPerMajorTradePartner

// XP2 test 0x24972c0 AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity

// XP2 test 0x249eb10 AdjustPlayerTradeRouteDestinationYieldForAllyRoute::AdjustPlayerTradeRouteDestinationYieldForAllyRoute

// XP2 test 0x249f0b0 AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute::AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute

// XP2 test 0x249f650 AdjustPlayerTradeRouteOriginYieldForAllyRoute::AdjustPlayerTradeRouteOriginYieldForAllyRoute

// XP2 test 0x249fbf0 AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute

// XP2 test 0x25906f0 AdjustPlayerTradeRouteYieldModifier::AdjustPlayerTradeRouteYieldModifier

// XP2 test 0x24a06f0 AdjustPlayerTradeRouteYieldPerFollower::AdjustPlayerTradeRouteYieldPerFollower

// XP2 test 0x24a0c60 AdjustPlayerTradeRouteYieldPerImprovementInTargetCity::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity

// XP2 test 0x24a11f0 AdjustPlayerTradeRouteYieldPerPathTile::AdjustPlayerTradeRouteYieldPerPathTile

// XP2 test 0x24a1760 AdjustPlayerTradeRouteYieldPerPostInForeignCity::AdjustPlayerTradeRouteYieldPerPostInForeignCity

// XP2 test 0x24a1cc0 AdjustPlayerTradeRouteYieldPerPostInOwnCity::AdjustPlayerTradeRouteYieldPerPostInOwnCity

// XP2 test 0x2607c80 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic

// XP2 test 0x26081e0 AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational

// XP2 test 0x24adf80 AdjustTradeRouteWaterRange::AdjustTradeRouteWaterRange

// XP2 test 0x24ae510 AdjustTradeRouteYield::AdjustTradeRouteYield

// XP2 test 0x2592770 AdjustTradeRouteYieldChange::AdjustTradeRouteYieldChange

// XP2 test 0x24aeac0 AdjustTradeRouteYieldForDomestic::AdjustTradeRouteYieldForDomestic

// XP2 test 0x24af070 AdjustTradeRouteYieldForInternational::AdjustTradeRouteYieldForInternational

// XP2 test 0x24af610 AdjustTradeRouteYieldFromOthers::AdjustTradeRouteYieldFromOthers

// XP2 test 0x24afbb0 AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic::AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic

// XP2 test 0x2592d20 AdjustTradeRouteYieldPerSpecialtyDistrictForInternational::AdjustTradeRouteYieldPerSpecialtyDistrictForInternational

// XP2 test 0x25932d0 AdjustTradeRouteYieldToOthers::AdjustTradeRouteYieldToOthers

// XP2 test 0x24e2f00 GrantCityRoadToCapital::GrantCityRoadToCapital

// XP2 test 0x24e3440 GrantCityTradingPost::GrantCityTradingPost

// XP2 test 0x261fa80 GrantRouteInRadius::GrantRouteInRadius

// XP2 test 0x2621740 TradeRouteDisable::TradeRouteDisable
