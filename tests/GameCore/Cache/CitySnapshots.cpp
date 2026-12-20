#include "GameCore/City/Instance.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Cache/Player/Cities.hpp"

#include "ConstructionFixture.hpp"
#include "GameCore/City/Transfer.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace {
using namespace GameCore::Cache;
using GameCore::PlayerTypes;
using City::EventStream::Command;
using Q8 = FixedPointT<8>;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Cities : Player::Cities {
    using Player::Cities::Cities;
    using Player::Cities::m_kCities;
};

template<class T>
void exercise_moves(T& row) {
    auto copy = row;
    T moved(std::move(copy));
    copy = moved;
    row = std::move(copy);
}

void live_buildings() {
    struct Buildings : City::Buildings {
        using City::Buildings::Buildings;
        using City::Buildings::Check;
        using City::Buildings::Fill;
    };
    Buildings cached(nullptr);
    GameCore::City::Buildings source = GameCore::City::Buildings::Construct();
    source.entries = {{-1}, {32767, 2, true}, {-2, 1, true}, {32767}};
    Buildings::Values values;
    Buildings::Fill(&source, values);
    cached.Initialize(&source, true);
    source.entries.clear();
    Buildings::Check(&source, values);
    check(values.m_aiBuildingLoc.size() == 4 && values.m_abPillaged.size() == 4
          && values.m_aiBuildingLoc[2] == -2 && values.m_abPillaged[1] && values.m_abPillaged[2]
          && !values.m_abPillaged[3], "owned locations and flags, including negative locations");
    Buildings::BuildingTypeArray types;
    types.push_back(GameCore::BuildingTypes{7});
    cached.GetBuildingsAtLocation(32767, types);
    check(types.size() == 3 && types[0] == GameCore::BuildingTypes{7}
          && types[1] == GameCore::BuildingTypes{1} && types[2] == GameCore::BuildingTypes{3}
          && cached.GetNumBuildingsAtLocation(-1) == 1 && cached.GetNumBuildingsAtLocation(65535) == 0,
          "append in definition order and compare signed locations at full width");
    cached.Update(&source, true, true);
    Buildings::Fill(&source, values);
    check(values.m_aiBuildingLoc.size() == 0 && values.m_abPillaged.size() == 0
          && cached.GetNumBuildingsAtLocation(32767) == 0, "empty building refresh");
}

void live_districts(Simulation::Test::ConstructionFixture& f) {
    auto& city = f.city;
    std::array<Simulation::ZoningDefinition, 3> zones{};
    zones[0].internal = zones[0].requires_population = zones[1].requires_population = true;
    GameCore::Player::Districts owner{zones, {0, 0, 0}};
    GameCore::City::Districts roster{owner, f.yields, {}};
    Simulation::PlotYield::DistrictState center{0}, campus{1}, free{2};
    Simulation::DistrictWork first{center, 12}, second{campus, 32}, third{free, 42};
    roster.districts = {&first, &second, &third};
    roster.extra_districts = 2;
    city.queue.effects.districts = &roster;
    city.city.population = 7;
    city.districts.ids = {0x10002, 5, 13};
    City::Districts cached(nullptr);
    cached.Initialize(&city, false, 3);
    city.districts.ids = {13};
    roster.districts = {&third};
    check(cached.GetList().size() == 3 && cached.GetList()[0] == 0x10002
          && cached.GetNumZonedDistrictsRequiringPopulation() == 1
          && cached.GetNumAllowedDistrictsRequiringPopulation() == 5, "population filter and ordered district IDs");
    City::Districts::Values values;
    City::Districts::Fill(&city, values, 0);
    City::Districts::Check(&city, values, 3);
    cached.Update(&city, true, true, 3);
    check(cached.GetList().size() == 1 && cached.GetList()[0] == 13
          && cached.GetNumZonedDistrictsRequiringPopulation() == 0
          && values.m_kVariants.m_iNumAllowedDistrictsRequiringPopulation == 1, "district refill and scratch check");
    cached.Uninitialize();
    check(!cached.GetList().size() && cached.GetNumAllowedDistrictsRequiringPopulation() == 5, "clear IDs only");
    city.queue.effects.districts = nullptr;
    city.districts.ids.clear();
}

void live_instance(Simulation::Test::ConstructionFixture& f) {
    auto& city = f.city;
    Simulation::CityTransfer::World transfers{f.cities};
    city.name = std::string(100, 'Q');
    city.identity.original_owner = 3;
    city.identity.owner_before_occupation = 4;
    city.identity.capital = city.identity.occupied = city.original_capital = true;
    city.queue.effects.delayed_death = true;
    city.city.population = 5;
    city.yields.emplace(Simulation::CityYields{city.city, city.citizens, city.queue, f.yields, city.plot_state});
    auto& rates = *city.yields;
    city.buildings.entries = {{12}, {-1}};
    rates.buildings.resize(2);
    rates.buildings[1].powered = {{1, 2}};
    rates.effects[2].change = -3;
    city.SetYieldModifier(2, -125);
    City::Instance::Values values;
    City::Instance::Fill(&city, values, transfers);
    const auto& constants = values.m_kConstants;
    auto& variants = values.m_kVariants;
    check(constants.m_id == 42 && constants.m_kLocation == Simulation::PlotCoord{5, 6}
          && constants.m_eOriginalOwner == PlayerTypes{3} && constants.m_bOriginalCapital
          && variants.m_eOwner == PlayerTypes{0} && variants.m_eOwnerBeforeOccupation == PlayerTypes{4}
          && variants.m_bCapital && variants.m_bDelayedDeath && !variants.m_bTransferring
          && variants.m_iPopulation == 5 && variants.m_bOccupied && transfers.states[0].empty(), "live identity and flags");
    check(values.m_axCityYields.size() == 6 && values.m_axCityYields[2].Base().IncludeSteps()
          && values.m_axCityYields[2].Base().Value().raw == -768
          && values.m_axCityYields[2].Modifier().Value().raw == -25600
          && values.m_aCityBuildingYields.size() == 1 && values.m_aCityBuildingYields[0].building == 0
          && values.m_aCityBuildingPotentialYieldsWithCityPower.at(1).amounts_q8.at(1) == 512
          && values.m_aCityBuildingPotentialYieldsWithoutCityPower.at(1).amounts_q8.at(1) == 0,
          "signed base, clamped modifier and distinct owned and potential yields");
    city.name.clear();
    transfers.state(city).transferring = true;
    transfers.diplomacy[0].no_penalties = true;
    City::Instance::Check(&city, values, transfers);
    check(variants.m_szName.size() == 100 && variants.m_bOccupied, "scratch check keeps owned name and flags");
    City::Instance::Fill(&city, &variants, true, transfers);
    check(variants.m_szName.empty() && variants.m_bTransferring && !variants.m_bOccupied,
          "only-changed refresh still applies occupation penalty exemption");
}

void live_trade(Simulation::Test::ConstructionFixture& f) {
    GameCore::Trade::Manager trade{f.map};
    auto& source = f.city.EditTrade();
    const auto home = f.city.key;
    const Simulation::WorkerCityID away{1, 7};
    trade.Bind(f.cities);
    auto& roster = f.cities.players[1].cities;
    auto& target = roster.try_emplace(away.id, away, f.grants.State(1).religion).first->second;
    source.plot = 0;
    target.EditTrade().plot = 4;
    for (int id : {0, 1}) trade.players[id].Initialize(id, true, {trade.yield_count, 10, 9});
    trade.players[0].rates.flat[1].raw = 40;
    source.ChangeFlatYieldBonusFromOthers(GameCore::YieldTypes{1}, GameCore::FixedPoint::FromRaw(20));
    auto add = [&](auto from, auto to, int id) {
        GameCore::Trade::Route route;
        route.Initialize(id, 1, {from.owner, 262147}, from, to, trade.yield_count);
        route.AdjustOriginYieldAmount(1, id);
        trade.graph.AddPath(from, to, {1, 3});
        trade.graph.AddRoute(from, to, route);
    };
    add(home, away, 31);
    add(away, home, 11);
    f.game.lists.ever_alive = {0, 1};
    source.m_vbConstructedTradingPosts[0] = source.m_vbConstructedTradingPosts[1] = true;
    trade.players[0].war.insert(1);
    City::Trade cached(nullptr);
    cached.Initialize(&source, false, trade, f.game);
    check(cached.HasActiveTradingPost(PlayerTypes{0}) && cached.HasInactiveTradingPost(PlayerTypes{1}),
          "war changes trading post status");
    City::Trade::RoutesVector outgoing, incoming;
    cached.GetOutgoingRoutes(outgoing);
    cached.GetIncomingRoutes(incoming);
    check(outgoing.size() == 1 && incoming.size() == 1
          && outgoing[0].m_kOriginCity.GetID() == 42 && outgoing[0].m_kDestinationCity.GetOwner() == GameCore::PlayerTypes(1)
          && incoming[0].m_kTraderUnit.GetID() == 262147 && incoming[0].m_kTraderUnit.GetOwner() == GameCore::PlayerTypes(1)
          && outgoing[0].m_axOriginYields.size() == 6 && outgoing[0].m_axOriginYields[1].raw == 71
          && incoming[0].m_axDestinationYields[1].raw == 31, "both route directions with live endpoint yields");
    f.game.lists.ever_alive.clear();
    cached.Initialize(&source, true, trade, f.game);
    check(!cached.HasActiveTradingPost(PlayerTypes{0}) && cached.HasInactiveTradingPost(PlayerTypes{1}),
          "initialize clears active only and preserves unvisited inactive posts");
    f.game.lists.ever_alive = {1};
    trade.players[0].war.clear();
    cached.Update(&source, true, true, trade, f.game);
    check(cached.HasActiveTradingPost(PlayerTypes{1}) && !cached.HasInactiveTradingPost(PlayerTypes{1}),
          "synchronized trade refill");
    trade.yield_count = 0;
    City::Trade::Fill(&trade.graph.EditEdge(0)->route, outgoing[0], trade);
    roster.erase(away.id);
    check(outgoing[0].m_axOriginYields.empty() && outgoing[0].m_axDestinationYields.empty(), "truncate both yield vectors");
}

void snapshots() {
    Cities cities(nullptr);
    const PlayerTypes owner{4};
    const unsigned id = 0x10009;
    auto* city = cities.m_kCities.AddAt(id);
    auto* other = cities.m_kCities.AddAt(3);
    check(city->GetBuildings().GetCity() == city && city->GetBuildQueue().GetCity() == city
          && city->GetGrowth().GetCity() == city && city->GetCulture().GetCity() == city
          && city->GetGold().GetCity() == city && city->GetReligion().GetCity() == city
          && city->EditTrade().GetCity() == city && city->EditCulturalIdentity().GetCity() == city
          && city->GetPower().GetCity() == city && city->GetDistricts().GetList().size() == 0,
          "child ownership");
    check(&city->GetCitizens() == &city->EditCitizens() && cities.Find(id) == city
          && cities.GetList().Size() == 2 && *cities.begin() == city, "allocated city slots");
    City::Buildings::Values buildings;
    City::Citizens::Values citizens;
    buildings.m_aiBuildingLoc.push_back(9);
    buildings.m_abPillaged.push_back(true);
    citizens.m_aiWorkingPlot.push_back(17);
    citizens.m_aiForcedWorkingPlot.push_back(18);
    citizens.m_abFavoredYields.push_back(true);
    citizens.m_abDisfavoredYields.push_back(false);
    check(buildings.m_aiBuildingLoc[0] == 9 && buildings.m_abPillaged[0]
          && citizens.m_aiWorkingPlot[0] == 17 && !citizens.m_abDisfavoredYields[0], "child arrays");

    City::EventStream::Entry event;
    check(event.m_kCommon.m_eCommand == Command::INVALID && event.m_kTrade.m_eCommand == Command::INVALID
          && event.m_kCityAi.m_eCommand == Command::INVALID && event.m_kPower.m_eCommand == Command::INVALID
          && event.m_kCulturalIdentity.m_eCommand == Command::INVALID
          && event.m_kReligion.m_eCommand == Command::INVALID && event.m_kDistricts.m_eCommand == Command::INVALID
          && event.m_kGold.m_eCommand == Command::INVALID && event.m_kCulture.m_eCommand == Command::INVALID
          && event.m_kGrowth.m_eCommand == Command::INVALID, "default commands");
    auto& common = event.m_kCommon.m_kValues;
    check(common.m_kConstants.m_kLocation == Simulation::PlotCoord::Default() && common.m_kVariants.m_szName.empty(),
          "default city name and location");
    const std::string name(120, 'C');
    common.m_kConstants = {id, {9, -7}, owner, true};
    common.m_kVariants = {owner, PlayerTypes{3}, 17, name, true, false, false, true};
    common.m_axCityYields.emplace_back(true, Q8::FromRaw(257), Q8::FromRaw(-12));
    common.m_aCityBuildingYields.push_back({3, {257, -1}});
    common.m_aCityBuildingPotentialYieldsWithoutCityPower.push_back({7, {35}});
    common.m_aCityBuildingPotentialYieldsWithCityPower.push_back({7, {111}});
    City::Instance::Values copied;
    copied = common;
    copied = common;
    common.m_aCityBuildingYields[0].amounts_q8[0] = 0;
    check(copied.m_axCityYields[0].Base().IncludeSteps() && copied.m_aCityBuildingYields[0].amounts_q8[0] == 257
          && copied.m_aCityBuildingPotentialYieldsWithoutCityPower[0].amounts_q8[0] == 35
          && copied.m_aCityBuildingPotentialYieldsWithCityPower[0].amounts_q8[0] == 111, "owned yield arrays");
    event.m_kProperties.SetVariant(12, name.c_str());

    event.m_kCommon.m_eCommand = Command::CREATE;
    event.m_kGold.m_eCommand = event.m_kGrowth.m_eCommand = event.m_kCulture.m_eCommand = Command::UPDATE;
    event.m_kDistricts.m_eCommand = event.m_kPower.m_eCommand = event.m_kTrade.m_eCommand = Command::UPDATE;
    event.m_kReligion.m_eCommand = event.m_kCulturalIdentity.m_eCommand = Command::UPDATE;
    event.m_kDistricts.m_kValues.m_kVariants = {2, 5};
    auto& culture = event.m_kCulture.m_kValues.m_kVariants;
    culture.m_iTurnsUntilExpansion = culture.m_iNextPlotToAcquire = culture.m_iNextPlotCultureCost = 0;
    culture.m_iTourism = 29;
    auto& growth = event.m_kGrowth.m_kValues.m_kVariants;
    // XP2 default construction leaves integer fields untouched.
    static const GameCore::CityGrowth::Reflection::Variants1 zeroGrowth;
    growth = zeroGrowth;
    growth.m_iHousing = 14;
    auto& power = event.m_kPower.m_kValues.m_kVariants;
    power.m_bFullyPowered = true;
    power.m_bFullyPoweredByActiveProject = false;
    power.m_xFreePower.raw = 777;

    auto& faith = event.m_kReligion.m_kValues;
    faith.m_kVariants = {GameCore::ReligionTypes{3}, GameCore::BeliefTypes{2},
                         Q8::FromRaw(17), GameCore::ReligionTypes{4}, 6};
    faith.m_vkReligionsInCity.push_back({GameCore::ReligionTypes{3}, 8, Q8::FromRaw(288)});
    faith.m_vkReligiousPressureSources.push_back({{owner, id}, GameCore::ReligionTypes{3},
        Q8::FromRaw(91), Q8::FromRaw(85), Q8::FromRaw(6)});
    exercise_moves(faith.m_vkReligionsInCity[0]);
    exercise_moves(faith.m_vkReligiousPressureSources[0]);
    auto& identity = event.m_kCulturalIdentity.m_kValues;
    identity = {};
    identity.m_xLoyalty.raw = 361;
    identity.m_aPlayerIdentitiesPresent.push_back({owner, Q8::FromRaw(17), Q8::FromRaw(-1)});
    identity.m_aCityIdentityPressures.push_back({{owner, id},
        Q8::FromRaw(10), Q8::FromRaw(1), Q8::FromRaw(2), Q8::FromRaw(3), Q8::FromRaw(4)});
    identity.m_aGovernorIdentityPressures.push_back({{owner, id}, owner, Q8::FromRaw(13)});
    identity.m_aGreatWorkIdentityPressures.push_back({{owner, id}, owner, Q8::FromRaw(33)});
    exercise_moves(identity.m_aPlayerIdentitiesPresent[0]);
    exercise_moves(identity.m_aCityIdentityPressures[0]);
    exercise_moves(identity.m_aGovernorIdentityPressures[0]);
    exercise_moves(identity.m_aGreatWorkIdentityPressures[0]);
    auto& trade = event.m_kTrade.m_kValues;
    for (int i = 0; i < 64; ++i)
        check(!city->EditTrade().HasActiveTradingPost(PlayerTypes{i})
              && !city->EditTrade().HasInactiveTradingPost(PlayerTypes{i}), "default trading posts");
    trade.m_kVariants.m_bActiveTradingPosts[63] = true;
    trade.m_kVariants.m_bInactiveTradingPosts[0] = true;
    GameCore::CityTrade::Reflection::CityRouteInfo1 route;
    route.m_kOriginCity = {owner, id};
    route.m_kDestinationCity = {PlayerTypes{1}, 44};
    route.m_kTraderUnit = {owner, 92};
    route.m_axOriginYields.push_back(Q8::FromRaw(345));
    route.m_axDestinationYields.push_back(Q8::FromRaw(-11));
    exercise_moves(route);
    trade.m_kOutgoingRoutes.push_back(route);
    trade.m_kIncomingRoutes.push_back(std::move(route));
    auto& ai = event.m_kCityAi.m_kValues.m_kVariants;
    ai.CityID = id;
    ai.BuildUnitHashes.push_back(101);
    ai.BuilderStartingIndices.push_back(102);
    ai.BestImprovementScores.push_back(-103);
    ai.BestImprovementHashes.push_back(104);
    ai.BestImprovementSpots.push_back(105);
    ai.BuildRecommendationScores.push_back(106);
    ai.BuildRecommendationHashes.push_back(107);
    exercise_moves(event.m_kCityAi.m_kValues);
    city->Update(event, true);
    city->Update(event, false);
    common.m_kVariants.m_szName.clear();
    event.m_kProperties.clear();
    trade.m_kIncomingRoutes.clear();
    trade.m_kOutgoingRoutes[0].m_axOriginYields.clear();
    identity.m_aCityIdentityPressures.clear();
    faith.m_vkReligionsInCity.clear();
    ai.BuildUnitHashes = {};
    check(city->GetComponentID().GetOwner() == GameCore::PlayerTypes(4) && city->GetComponentID().GetID() == id
          && city->GetX() == 9 && city->GetY() == -7 && city->GetLocation() == Simulation::PlotCoord{9, -7}
          && city->GetName() == name && city->GetPopulation() == 17 && city->IsOccupied()
          && city->GetProperties().at(12).AsString() == name, "common snapshot");
    check(city->GetCulture().GetTourism() == 29 && city->GetGrowth().GetHousing() == 14
          && city->GetDistricts().GetNumAllowedDistrictsRequiringPopulation() == 5
          && city->GetPower().GetFreePower().raw == 777, "child values despite false flag");
    auto& loyalty = city->EditCulturalIdentity();
    check(loyalty.GetLoyalty().raw == 361 && loyalty.GetCityIdentityPressures()[0].kCityID.GetID() == id
          && loyalty.GetPlayerIdentitiesInCity()[0].xIdentityPerTurn.raw == -1
          && loyalty.GetGovernorIdentityPressures()[0].xIdentityPressureFromGovernor.raw == 13
          && loyalty.GetGreatWorkIdentityPressures()[0].xIdentityPressureFromGreatWork.raw == 33, "loyalty");
    City::Religion::ReligionInCityVector religions;
    city->GetReligion().GetReligionsInCity(religions);
    check(religions[0].m_iFollowers == 8 && city->GetReligion().GetReligiousPressureSources()[0].xReligiousPressureFromTrade.raw == 6,
          "religion arrays");
    City::Trade::RoutesVector routes;
    city->EditTrade().GetOutgoingRoutes(routes);
    check(routes[0].m_kTraderUnit.GetID() == 92 && routes[0].m_kTraderUnit.GetType() == 1
          && routes[0].m_axOriginYields[0].raw == 345, "outgoing route");
    city->EditTrade().GetIncomingRoutes(routes);
    check(routes[0].m_axDestinationYields[0].raw == -11 && city->EditTrade().HasActiveTradingPost(PlayerTypes{63})
          && city->EditTrade().HasInactiveTradingPost(PlayerTypes{0}), "incoming route");
    auto& build = city->EditCityAi();
    build.Uninitialize();
    check(build.GetBuildUnits()[0] == 101 && build.GetBuilderIndices()[0] == 102
          && build.GetRecommendedImprovementScores()[0] == -103 && build.GetRecommendedImprovements()[0] == 104
          && build.GetRecommendedImprovementSpots()[0] == 105 && build.GetBuildRecommendationScores()[0] == 106
          && build.GetBuildRecommendations()[0] == 107, "unconditional AI values");

    City::EventStream::Entry replacement;
    replacement.m_kCommon.m_kValues.m_kConstants = {id, {10, 2}, owner, false};
    replacement.m_kCommon.m_kValues.m_kVariants = {owner, owner, 9, "B", false, false, false, false};
    replacement.m_kCityAi.m_kValues.m_kVariants.CityID = id;
    replacement.m_kGrowth.m_eCommand = Command::CREATE;
    replacement.m_kTrade.m_eCommand = Command::DESTROY;
    city->Update(replacement, true);
    check(city->GetProperties().empty() && city->GetPopulation() == 9 && build.GetBuildUnits().size() == 0
          && city->GetGrowth().GetHousing() == 14 && city->EditTrade().HasActiveTradingPost(PlayerTypes{63})
          && city->GetPower().GetFreePower().raw == 777 && loyalty.GetLoyalty().raw == 361,
          "replace common and AI, retain children without UPDATE");
    replacement.m_kCommon.m_kValues.m_kConstants.m_id = 3;
    other->Update(replacement, false);
    auto it = std::as_const(cities).cbegin();
    check((*it)->GetID() == id && (*++it)->GetID() == 3 && !(++it != std::as_const(cities).cend()), "city order");
    cities.m_kCities.Remove(id);
    check(!cities.Find(id) && cities.Find(3) == other, "remove populated city");
    check(!cities.m_kCities.AddAt(id)->EditTrade().HasActiveTradingPost(PlayerTypes{63}), "reused city slot");
    cities.Uninitialize();
    check(cities.GetList().Size() == 0 && !cities.Find(3), "clear cities");
}
}

int main() {
    snapshots();
    live_buildings();
    Simulation::Test::ConstructionFixture f;
    live_districts(f);
    live_instance(f);
    live_trade(f);
}
