#include "Simulation/CityTransfer/Roster.hpp"
#include "RegisteredEffectFixture.hpp"
#include "GameEffects/Effects/Trade.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "YieldEffectFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "CityProductionFixture.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace {
using Simulation::Test::RegisteredEffect;
using namespace Simulation::Trade;
constexpr CityID home{0, 7}, local{0, 9}, foreign{1, 8};
constexpr Int gold = 2;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void meeting_capacity() {
    Simulation::Map::LiveCityMap map{8, 1, false, false};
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
    Simulation::Map::LiveCityMap map{8, 1, false, false};
    GameCore::Trade::Manager game{map};
    game.plots[0].owner = 0;
    game.plots[1].owner = 1;
    auto& player = game.players[0];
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
    auto water = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustTradeRouteWaterRange>(live, nullptr);
    check(water->Apply(live.recipient, 0) && reports.empty(), "missing Amount has no signal");
    live.definition->arguments.emplace_back("Amount", "49.75");
    check(water->Initialize(live.params), "initialize water range");
    live.definition->arguments.back().value = "-1.25";
    check(water->Apply(live.recipient, 0) && !water->SupportsRemove() && !water->Remove(live.recipient, 0) &&
          game.GetWaterTileRange(0) == 55 && reports == std::vector<Int>{55}, "cached water range change persists");
    check(water->Initialize(live.params) && water->Apply(live.recipient, 0) && reports == std::vector<Int>{55, 53},
          "signed water range rounds down before signaling");
}

void restrictions() {
    Simulation::Map::LiveCityMap map{12, 8, true, false};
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
    auto effect = Simulation::Test::CreateAmount<GameEffects::Effects::TradeRouteDisable>(live, nullptr);
    check(effect->Apply(live.recipient, 0) && ended.empty(), "missing restrictions");
    live.definition->arguments = {{"InternationalMajors", "1"}, {"InternationalMinors", "true"}, {"Domestic", "1"}};
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) && ended == std::vector<Int>{1, 2, 0} &&
          !game.CountOutgoingRoutes(0), "disable majors before minors and domestic routes");
    check(effect->Apply(live.recipient, 0) && effect->Remove(live.recipient, 0) &&
          player.IsDomesticTradeDisabled() && player.IsInternationalMajorsTradeDisabled() &&
          player.IsInternationalMinorsTradeDisabled() && effect->Remove(live.recipient, 0) &&
          !player.IsDomesticTradeDisabled() && !player.IsInternationalMajorsTradeDisabled() &&
          !player.IsInternationalMinorsTradeDisabled() && !game.CountOutgoingRoutes(0),
          "unstacking leaves cancelled routes inactive");
    live.definition->arguments = {{"InternationalMinors", "1"}};
    check(effect->Initialize(live.params) && effect->Apply(live.recipient, 0) &&
          player.IsInternationalMinorsTradeDisabled() && !player.IsDomesticTradeDisabled() &&
          !player.IsInternationalMajorsTradeDisabled() && effect->Remove(live.recipient, 0),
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
    Simulation::Test::PlayerAmountFixture f;
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    GameCore::Trade::Manager game{f.map};
    game.Bind(f.cities);
    game.players[0].major = true;
    game.players[1].city_state = true;
    auto& target = f.cities.players[1].cities.try_emplace(foreign.id, foreign, f.grants.State(1).religion).first->second;
    target.EditTrade().plot = 1;
    auto& from = f.city.EditTrade();
    target.EditTrade().strategic = 3;
    from.plot = 0;
    from.bonus = 2;
    from.ChangeNumForeignRoutesPassingThrough(2);
    auto& local_city = f.cities.players[0].cities.try_emplace(local.id, local, f.grants.State(0).religion).first->second;
    local_city.EditTrade().plot = 2;
    local_city.EditTrade().strategic = 3;
    const auto verify_city = [&]<class Product>(auto field, CityID to, int count) {
        static_assert(sizeof(Product) == 16);
        auto& value = (from.*field)[gold].raw;
        f.definition->arguments = {{"YieldType", "UNKNOWN"}, {"Amount", "1.25"}};
        auto effect = GameEffects::Factories::EffectFactory<Product>().Create(f.params);
        check(effect && effect->SupportsRemove() && !effect->Apply(f.owner, 0) && !effect->Remove(f.owner, 0) &&
              effect->Apply(f.subject, 0) && !value, "unknown yield is ignored");
        f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "-1.00390625"}};
        check(effect->Initialize(f.params) && Simulation::Test::ApplyAmount(f, effect, "m_kTrade") &&
              value == -512 && effect->Apply(f.subject, 0) && value == -1024 &&
              Simulation::Test::RemoveAmount(f, effect, "m_kTrade") && effect->Remove(f.subject, 0) &&
              !value, Product::GetTypeName());
        f.definition->arguments.back().value = "1.75";
        check(effect->Initialize(f.params), "positive route bonus");
        f.definition->arguments.clear();
        check(effect->Apply(f.subject, 1), "cached argument dispatch");
        const auto result = to == no_city ? from.GetYieldFromForeignRoutesPassingThrough(GameCore::YieldTypes(gold)).GetRaw()
                                          : game.CalculateOriginYieldFromModifiers(f.city.key, to, gold, -1, false);
        check(result == count * 256 && effect->Remove(f.subject, 1) && !value, "live trade calculation");
        std::weak_ptr<GameEffects::IModifierEffect> probe = effect;
        effect.reset();
        check(probe.expired(), "last reference releases the product");
    };
    verify_city.operator()<GameEffects::Effects::AdjustCityTradeRouteYieldForDomestic>(
        &GameCore::City::Trade::m_axFlatYieldBonusForDomestic, local, 1);
    verify_city.operator()<GameEffects::Effects::AdjustCityTradeRouteYieldForInternational>(
        &GameCore::City::Trade::m_axFlatYieldBonusForInternational, foreign, 1);
    verify_city.operator()<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForDomestic>(
        &GameCore::City::Trade::m_axYieldPerDestinationStrategicResourceForDomestic, local, 3);
    verify_city.operator()<GameEffects::Effects::AdjustCityTradeRouteYieldPerDestinationStrategicResourceForInternational>(
        &GameCore::City::Trade::m_axYieldPerDestinationStrategicResourceForInternational, foreign, 3);
    verify_city.operator()<GameEffects::Effects::AdjustCityTradeRouteYieldPerLocalBonusResourceForDomestic>(
        &GameCore::City::Trade::m_axYieldPerLocalBonusResourceForDomestic, local, 2);
    verify_city.operator()<GameEffects::Effects::AdjustCityYieldFromForeignTradeRoutesPassingThrough>(
        &GameCore::City::Trade::m_axYieldFromForeignRoutesPassingThrough, no_city, 2);

    auto city_object = f.objects.MakeObject(&f.city);
    const auto verify_fraction = [&]<class Product>(auto field, bool result = true, bool domestic = false) {
        static_assert(sizeof(Product) == (std::is_same_v<Product, GameEffects::Effects::AdjustTradeRouteYieldToOthers> ? 24 : 16));
        auto& value = (from.*field)[gold].raw;
        value = 13;
        auto missing = RegisteredEffect<Product>(f, city_object, {{"YieldType", "UNKNOWN"}, {"Amount", "1"}});
        check(missing.apply(city_object, 0) == result && value == 13, "unknown trade yield");
        auto effect = RegisteredEffect<Product>(f, city_object, {{"YieldType", "YIELD_GOLD"}, {"Amount", "-1.00390625"},
                                                              {"Domestic", domestic ? "true" : "false"}});
        check(effect.apply(city_object, 0) == result && value == 13 - 257 &&
              effect.apply(city_object, 1) == result && value == 13 - 514 &&
              effect.remove(city_object, 0) == result && value == 13 - 257 &&
              effect.remove(city_object, 1) == result && value == 13, Product::GetTypeName());
        value = 0;
    };
    using namespace GameEffects::Effects;
    using Trade = GameCore::City::Trade;
    verify_fraction.operator()<AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>(
        &Trade::m_axYieldPerDestinationLuxuryResourceForInternational);
    verify_fraction.operator()<AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>(
        &Trade::m_axYieldPerLocalBonusResourceForInternational);
    verify_fraction.operator()<AdjustCityTradeRouteYieldPerLocalLuxuryResourceForInternational>(
        &Trade::m_axYieldPerLocalLuxuryResourceForInternational);
    verify_fraction.operator()<AdjustCityTradeRouteYieldPerLocalStrategicResourceForInternational>(
        &Trade::m_axYieldPerLocalStrategicResourceForInternational);
    verify_fraction.operator()<AdjustCityYieldPerMajorTradePartner>(&Trade::m_axYieldPerMajorTradePartner);
    verify_fraction.operator()<AdjustTradeRouteYieldFromOthers>(&Trade::m_axFlatYieldBonusFromOthers, false);
    verify_fraction.operator()<AdjustTradeRouteYieldToOthers>(&Trade::m_axFlatYieldBonusToOthersForDomestic, false, true);
    verify_fraction.operator()<AdjustTradeRouteYieldToOthers>(&Trade::m_axFlatYieldBonusToOthers, false);

    auto receive = RegisteredEffect<AdjustTradeRouteYieldFromOthers>(
        f, city_object, {{"YieldType", "YIELD_GOLD"}, {"Amount", "-8388608"}});
    check(!receive.apply(city_object, 0) && from.GetFlatYieldBonusFromOthers(GameCore::YieldTypes{gold}).raw == std::numeric_limits<Int>::min() &&
          !receive.remove(city_object, 0) && !from.GetFlatYieldBonusFromOthers(GameCore::YieldTypes{gold}).raw, "Q8 minimum negation wraps");
}

void player_yield_products() {
    using namespace GameEffects::Effects;
    Simulation::Test::PlayerAmountFixture f;
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    GameCore::Trade::Manager game{f.map};
    f.upkeep.trade.emplace(game, 0);
    auto& player = game.players[0];
    auto& rates = player.rates;
    auto verify_product = [&](auto effect, PlayerRates::Column PlayerRates::*field, Int delta, bool result, bool overseas = false) {
        static_assert(std::is_base_of_v<PlayerEffect, decltype(effect)>);
        auto& value = (rates.*field)[gold].raw;
        value = 13;
        f.definition->arguments = {{"Amount", "-1.00390625"}, {"YieldType", "YIELD_GOLD"}};
        if (overseas) f.definition->arguments.emplace_back("Intercontinental", "1");
        auto* subject = f.game.GetPlayer(0);
        check(effect.Initialize(f.params) && effect.SupportsRemove() &&
              !effect.Apply(f.owner, 0) && !effect.Remove(f.owner, 0) && value == 13 &&
              effect.Apply(subject) == result && value == 13 + delta &&
              effect.Apply(f.recipient, 1) == result && value == 13 + 2 * delta &&
              effect.Remove(f.recipient, 1) == result && value == 13 + delta &&
              effect.Remove(subject) == result && value == 13, effect.GetTypeName());
        f.definition->arguments[1].value = "UNKNOWN";
        check(effect.Initialize(f.params) && effect.Apply(subject) == result && value == 13 &&
              (player.rates.*field)[0].raw == 0, "unresolved yield resets the previous index");
        f.definition->arguments = {{"YieldType", "YIELD_GOLD"}};
        check(effect.Initialize(f.params) && effect.Apply(subject) == result && value == 13,
              "missing amount defaults to zero");
        value = 0;
    };
    verify_product(AdjustPlayerTradeRouteYieldPerFollower{}, &PlayerRates::per_follower, -257, true);
    verify_product(AdjustPlayerTradeRouteYieldPerPathTile{}, &PlayerRates::path_tile, -257, true);
    verify_product(AdjustCityStateTradeRouteDistrictYield{}, &PlayerRates::city_state_district, -512, true);
    verify_product(AdjustCityStateTradeRouteFlatYield{}, &PlayerRates::city_state, -512, true);
    verify_product(AdjustTradeRouteYield{}, &PlayerRates::flat, -512, false);
    verify_product(AdjustTradeRouteYieldForDomestic{}, &PlayerRates::domestic, -512, false);
    verify_product(AdjustTradeRouteYieldForDomestic{}, &PlayerRates::domestic_overseas, -512, false, true);
    verify_product(AdjustTradeRouteYieldForInternational{}, &PlayerRates::international, -512, false);
    verify_product(AdjustTradeRouteYieldForInternational{}, &PlayerRates::international_overseas, -512, false, true);
    verify_product(AdjustTradeRouteYieldPerSpecialtyDistrictForDomestic{}, &PlayerRates::domestic_specialty, -257, false);
    verify_product(AdjustTradeRouteYieldPerSpecialtyDistrictForInternational{}, &PlayerRates::international_specialty, -257, true);
    verify_product(AdjustPlayerTradeRouteDestinationYieldForAllyRoute{}, &PlayerRates::ally_destination, -257, false);
    verify_product(AdjustPlayerTradeRouteDestinationYieldForSuzerainRoute{}, &PlayerRates::suzerain_destination, -257, false);
    verify_product(AdjustPlayerTradeRouteOriginYieldForAllyRoute{}, &PlayerRates::ally_origin, -257, false);
    verify_product(AdjustPlayerTradeRouteOriginYieldForSuzerainRoute{}, &PlayerRates::suzerain_origin, -257, false);
    verify_product(AdjustPlayerTradeRouteYieldPerPostInForeignCity{}, &PlayerRates::foreign_post, -512, true);
    verify_product(AdjustPlayerTradeRouteYieldPerPostInOwnCity{}, &PlayerRates::own_post, -512, true);
}

void player_bonuses() {
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::Trade::Manager g{map};
    auto& p = g.players[0];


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
    Simulation::Test::PlayerAmountFixture f;
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    GameCore::Trade::Manager game{f.map};
    GameCore::Trade::Route route;
    route.Initialize(1, 3, {0, 10}, home, foreign, 6);
    game.graph.AddPath(home, foreign, {0, 1});
    game.graph.AddRoute(home, foreign, route);
    auto link = std::make_shared<GameEffects::Objects::TradeRoute>(f.objects, game, home, foreign);
    auto& active = *game.EditRoute(home, foreign);
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange> factory;
    f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Origin", "1"}, {"Destination", "1"}};
    check(!factory.Create(f.params), "route requires AffectOrigin or AffectDestination");
    f.definition->arguments = {{"YieldType", "UNKNOWN"}, {"AffectOrigin", "1"}};
    check(!factory.Create(f.params), "route rejects unknown yield");
    for (int mask : {1, 2, 3}) {
        const bool origin = mask & 1, destination = mask & 2;
        f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "-0.00390625"},
                                   {"AffectOrigin", origin ? "true" : "false"},
                                   {"AffectDestination", destination ? "1" : "0"}};
        auto effect = factory.Create(f.params);
        f.definition->arguments.clear();
        check(effect && !effect->Apply(f.recipient, 0) && !effect->Remove(f.recipient, 0) &&
              effect->Apply(link, 0) && active.GetOriginYieldBonus(gold) == (origin ? -256 : 0) &&
              active.GetDestinationYieldBonus(gold) == (destination ? -256 : 0) &&
              effect->Remove(link, 0) && !active.GetOriginYieldBonus(gold) && !active.GetDestinationYieldBonus(gold),
              "cached route endpoints and arithmetic shift");
    }
}

void plot_bonuses() {
    Simulation::Test::PlayerAmountFixture f;
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    auto improvement = std::make_unique<GameCore::Definition::Improvement>();
    improvement->SetImprovementType("IMPROVEMENT_MINE");
    improvement->SetCollectionIndex(3);
    const_cast<GameCore::Definition::ImprovementCollection&>(GameCore::Definitions::GetImprovementDefinitions())
        .push_back(std::move(improvement));
    auto terrain = std::make_unique<GameCore::Definition::Terrain>();
    terrain->SetTerrainType("TERRAIN_GRASS");
    terrain->SetCollectionIndex(5);
    const_cast<GameCore::Definition::TerrainCollection&>(GameCore::Definitions::GetTerrainDefinitions())
        .push_back(std::move(terrain));
    GameCore::Trade::Manager game{f.map};
    f.upkeep.trade.emplace(game, 0);
    auto& p = game.players[0];
    p.Initialize(0, true, {6, 4, 6});
    game.players[1].city_state = true;
    game.cities = {{home, 0}, {foreign, 1}, {local, 2}};
    game.cities[0].hexspace = {{home, 5, 3}};
    game.cities[1].hexspace = {{foreign, 5, 3}};
    game.cities[2].hexspace = {{local, 5, 3}};
    using Origin = GameEffects::Effects::AdjustPlayerInternationalTradeRouteYieldPerImprovementInOriginCity;
    f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "1.99609375"}, {"ImprovementType", "IMPROVEMENT_MINE"}};
    auto local_improvement = GameEffects::Factories::EffectFactory<Origin>().Create(f.params);
    check(local_improvement && !local_improvement->Apply(f.owner, 0) && local_improvement->Apply(f.recipient, 0) &&
          game.CalculateOriginYieldFromModifiers(home, foreign, gold, -1, false) == 256 &&
          local_improvement->Remove(f.recipient, 0) && !p.GetInternationalYieldPerImprovementAtOrigin(gold, 3),
          "international improvement at origin");

    auto verify_ends = [&](auto product, auto from, auto to, Int type, CityID endpoint) {
        static_assert(sizeof(product) == 24);
        f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "2"}, {"Origin", "1"}};
        auto effect = GameEffects::Factories::EffectFactory<decltype(product)>().Create(f.params);
        check(effect && !effect->Apply(f.owner, 0) && effect->Apply(f.recipient, 0) && !(p.*from)(gold, type) &&
              effect->Remove(f.recipient, 0), "missing plot definition");
        for (int mask : {0, 1, 2, 3}) {
            const bool origin = mask & 1, destination = mask & 2;
            f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "-1.00390625"},
                                       {"Origin", origin ? "1" : "0"}, {"Destination", destination ? "true" : "false"},
                                       {"ImprovementType", "IMPROVEMENT_MINE"}, {"TerrainType", "TERRAIN_GRASS"}};
            check(effect->Initialize(f.params) && effect->Apply(f.recipient, 0) &&
                  (p.*from)(gold, type) == (origin ? -512 : 0) && (p.*to)(gold, type) == (destination ? -512 : 0) &&
                  game.CalculateOriginYieldFromModifiers(home, endpoint, gold, -1, false) == (origin ? -512 : 0) &&
                  effect->Remove(f.recipient, 0) && !(p.*from)(gold, type) && !(p.*to)(gold, type),
                  "plot effect endpoint selection");
        }
    };
    verify_ends(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerImprovementInTargetCity{},
                &GameCore::Player::Trade::GetOriginYieldPerImprovementAtDestination,
                &GameCore::Player::Trade::GetDestinationYieldPerImprovementAtDestination, 3, local);
    verify_ends(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForDomestic{},
                &GameCore::Player::Trade::GetOriginYieldPerTerrainForDomestic, &GameCore::Player::Trade::GetDestinationYieldPerTerrainForDomestic, 5, local);
    verify_ends(GameEffects::Effects::AdjustPlayerTradeRouteYieldPerTerrainInTargetCityForInternational{},
                &GameCore::Player::Trade::GetOriginYieldPerTerrainForInternational,
                &GameCore::Player::Trade::GetDestinationYieldPerTerrainForInternational, 5, foreign);
}

void percentages() {
    {
        Simulation::Test::PlayerAmountFixture f;
        Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
        GameCore::Trade::Manager game{f.map};
        f.upkeep.trade.emplace(game, 0);
        auto& p = game.players[0];
        GameEffects::Effects::AdjustPlayerTradeRouteYieldModifier ends;
        for (int mask : {3, 1, 2, 0}) {
            const bool origin = mask & 1, destination = mask & 2;
            f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "-2.8"}};
            if (origin) f.definition->arguments.emplace_back("Origin", "1");
            if (destination) f.definition->arguments.emplace_back("Destination", "true");
            check(ends.Initialize(f.params) && ends.Apply(f.game.GetPlayer(0)) &&
                  p.GetOriginYieldModifier(gold) == (origin ? 249 : 256) &&
                  p.GetDestinationYieldModifier(gold) == (destination ? 249 : 256) &&
                  ends.Remove(f.recipient, 0) && p.GetOriginYieldModifier(gold) == 256 &&
                  p.GetDestinationYieldModifier(gold) == 256, "floor percentage before signed division");
        }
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

void registered_yields() {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    Simulation::Test::PlayerAmountFixture f;
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    GameCore::Trade::Manager game{f.map};
    f.upkeep.trade.emplace(game, 0);
    auto& p = game.players[0];
    game.players[1].allied.insert(0);
    game.cities = {{home, 0}, {foreign, 2}};

    // The international percentage effect has a stock type but needs a supplied dynamic row.
    constexpr std::array names{
        "EFFECT_ADJUST_CITY_STATE_TRADE_ROUTE_DISTRICT_YIELD",
        "EFFECT_ADJUST_CITY_STATE_TRADE_ROUTE_FLAT_YIELD",
        "EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_MODIFIER",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_SUZERAIN_ROUTE",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_SUZERAIN_ROUTE",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_POST_IN_FOREIGN_CITY",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_PER_POST_IN_OWN_CITY",
        "EFFECT_ADJUST_TRADE_ROUTE_YIELD",
        "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_DOMESTIC",
        "EFFECT_ADJUST_TRADE_ROUTE_YIELD_FOR_INTERNATIONAL",
        "EFFECT_ADJUST_TRADE_ROUTE_YIELD_PER_SPECIALTY_DISTRICT_FOR_DOMESTIC",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_YIELD_MODIFIER",
        "EFFECT_ADJUST_TRADE_ROUTE_YIELD_PER_SPECIALTY_DISTRICT_FOR_INTERNATIONAL",
    };
    ModifierRegistry registry;
    for (auto it = names.rbegin(); it != names.rend(); ++it)
        registry.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash(*it), MakeHash(*it)});
    RegisterEffects(registry, f.effects);
    RegisterEffects(registry, f.effects);
    check(registry.effects.size() == names.size(), "one factory per requested trade yield product");
    f.definition->arguments = {{"YieldType", "YIELD_GOLD"}, {"Amount", "25"}};
    auto subject = f.objects.MakeObject(f.game.GetPlayer(0));
    for (unsigned i = 0; i < names.size(); ++i) {
        const auto& factory = registry.effects[i];
        check(factory->type == MakeHash(names[i]), "trade yield startup order");
        auto product = factory->create(f.definition, subject);
        check(product && !product->apply(f.owner, 0) && !product->remove(f.owner, 0), names[i]);
        if (factory->type == MakeHash("EFFECT_ADJUST_PLAYER_INTERNATIONAL_TRADE_ROUTE_YIELD_MODIFIER"))
            check(product->apply(subject, 0) && p.GetInternationalYieldModifier(gold) == 320 &&
                  product->remove(subject, 0) && p.GetInternationalYieldModifier(gold) == 256,
                  "registered international percentage");
    }

    EffectBindings bindings;
    const auto row = [&](const char* type, const char* effect) {
        bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash(effect), MakeHash(type)});
    };
    row("MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_YIELD", "EFFECT_ADJUST_TRADE_ROUTE_YIELD");
    row("MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE");
    row("MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE",
        "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE");
    GameEffects::Instance effects{f.objects.pool, std::move(bindings)};
    auto& system = effects.GetModifierSystem();
    auto player = f.objects.MakeObject(f.game.GetPlayer(0));
    const auto attach = [&](const char* id, const char* type, const char* yield) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = id;
        def->type = MakeHash(type);
        def->arguments = {{"Amount", "2"}, {"YieldType", yield}};
        system.AddModifierDefinition(def);
        auto result = system.AttachModifier(player, id, true);
        check(!result.code && result.modifier && result.modifier->GetSubjects() == Objects{player}, id);
        return result.modifier;
    };
    auto gold_bonus = attach("CARAVANSARIES_TRADEROUTEGOLD", "MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_YIELD", "YIELD_GOLD");
    auto origin = attach("WISSELBANKEN_TRADEROUTEFOODFROMALLY",
                         "MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_ORIGIN_YIELD_FOR_ALLY_ROUTE", "YIELD_FOOD");
    auto destination = attach("WISSELBANKEN_TRADEROUTEFOODTOALLY",
                              "MODIFIER_PLAYER_ADJUST_TRADE_ROUTE_DESTINATION_YIELD_FOR_ALLY_ROUTE", "YIELD_FOOD");
    check(game.CalculateOriginYieldFromModifiers(home, foreign, gold, -1, false) == 512 &&
          game.CalculateOriginYieldFromModifiers(home, foreign, 0, -1, false) == 512 &&
          game.CalculateDestinationYieldFromModifiers(home, foreign, 0, -1, false) == 512,
          "Caravansaries and Wisselbanken change live routes despite false effect returns");
    origin->Deactivate();
    check(!p.GetOriginYieldForAllyRoute(0) && p.GetDestinationYieldForAllyRoute(0) == 512,
          "independent endpoint removal");
    origin->Activate();
    for (auto* modifier : {&gold_bonus, &origin, &destination}) {
        system.ClearModifier(*modifier);
        modifier->reset();
    }
    check(!p.GetFlatYieldBonus(gold) && !p.GetOriginYieldForAllyRoute(0) &&
          !p.GetDestinationYieldForAllyRoute(0) && player->GetOwnedModifiers().empty(),
          "final release reverses false-returning effects");
}

void live_yields() {
    using namespace GameEffects::Effects;
    Simulation::Test::PlayerAmountFixture f;
    Simulation::Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    GameCore::Trade::Manager g{f.map};
    g.Bind(f.cities);
    auto player_object = f.objects.MakeObject(f.game.GetPlayer(0));
    auto city_object = f.objects.MakeObject(&f.city);
    const auto origin = f.city.key;
    f.game.player_to_id[1] = f.game.player_to_index[1] = f.game.players[1].id = 1;
    f.processor.players[1].valid = true;
    auto& b = f.cities.players[0].cities.try_emplace(local.id, local, f.grants.State(0).religion).first->second;
    auto& c = f.cities.players[1].cities.try_emplace(foreign.id, foreign, f.grants.State(1).religion).first->second;
    auto domestic = f.objects.MakeObject(&b);
    auto international = f.objects.MakeObject(&c);
    f.city.EditTrade().plot = 0;
    b.EditTrade().plot = 2;
    c.EditTrade().plot = 4;
    f.city.EditTrade().bonus = 3;
    c.EditTrade().luxury = 2;
    f.upkeep.trade.emplace(g, 0);
    g.players[0].major = true;
    g.players[1].major = true;
    GameCore::Trade::Route route;
    route.Initialize(1, 0, {0, 10}, origin, foreign, 6);
    g.graph.AddPath(origin, foreign, {0, 1, 2, 3, 4});
    g.graph.AddRoute(origin, foreign, route);
    auto link = std::make_shared<GameEffects::Objects::TradeRoute>(f.objects, g, origin, foreign);

    GameEffects::Effects::AdjustTradeRouteYield flat;
    const auto rate = [&]<class Product>(const char* amount) {
        return RegisteredEffect<Product>(f, player_object, {{"YieldType", "YIELD_GOLD"}, {"Amount", amount}});
    };
    auto bonus = rate.operator()<AdjustCityTradeRouteYieldPerLocalBonusResourceForInternational>("0.13671875");
    auto luxury = rate.operator()<AdjustCityTradeRouteYieldPerDestinationLuxuryResourceForInternational>("0.07421875");
    auto gift = rate.operator()<AdjustTradeRouteYieldToOthers>("0.02734375");
    auto receive = rate.operator()<AdjustTradeRouteYieldFromOthers>("0.19921875");
    auto followers = rate.operator()<AdjustPlayerTradeRouteYieldPerFollower>("0.5");
    auto path = rate.operator()<AdjustPlayerTradeRouteYieldPerPathTile>("0.25");
    auto& player = g.players[0];
    check(followers.apply(player_object, 0) && path.apply(player_object, 0) &&
          player.GetYieldPerFollower(gold) == 128 && player.GetYieldPerPathTile(gold) == 64 &&
          followers.remove(player_object, 0) && path.remove(player_object, 0) &&
          !player.GetYieldPerFollower(gold) && !player.GetYieldPerPathTile(gold), "registered player rates");
    f.definition->arguments = {{"Amount", "1.99609375"}, {"YieldType", "YIELD_GOLD"}};
    f.definition->arguments.emplace_back("AffectDestination", "1");
    auto ends = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteYieldChange>().Create(f.params);
    check(flat.Initialize(f.params) && !flat.Apply(player_object, 0) &&
          bonus.apply(city_object, 0) && luxury.apply(city_object, 0) &&
          !gift.apply(international, 0) && !receive.apply(international, 0) &&
          ends && ends->Apply(link, 1),
          "attach foreign effects to live cities, player and edge");
    check(g.CalculateYieldFromOutgoingRoutes(origin, gold) == 256 + 3 * 35 + 2 * 19 + 7 &&
          g.CalculateYieldFromIncomingRoutes(foreign, gold) == 51,
          "destination-only edge bonus is stored but neither route calculation reads it");
    f.definition->arguments = {{"Amount", "1.00390625"}, {"YieldType", "YIELD_GOLD"}, {"AffectOrigin", "1"}};
    check(ends->Remove(link, 1) && ends->Initialize(f.params) && ends->Apply(link, 1) && g.CalculateYieldFromIncomingRoutes(foreign, gold) == 307 &&
          g.CalculateYieldFromOutgoingRoutes(origin, gold) == 662, "both calculations read live origin bonus");
    auto local_gift = RegisteredEffect<AdjustTradeRouteYieldToOthers>(f, player_object,
        {{"YieldType", "YIELD_GOLD"}, {"Amount", "0.22265625"}, {"Domestic", "1"}});
    check(!gift.remove(international, 0) && !receive.remove(international, 0) &&
          !local_gift.apply(domestic, 0) && bonus.remove(city_object, 0) && luxury.remove(city_object, 0) &&
          ends->Remove(link, 1) &&
          g.CalculateYieldFromOutgoingRoutes(origin, gold) == 256 &&
          g.CalculateOriginYieldFromModifiers(origin, local, gold, -1, false) == 313,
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
        player_yield_products();
        registered_yields();
        route_endpoints();
        plot_bonuses();
        percentages();
        live_yields();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
