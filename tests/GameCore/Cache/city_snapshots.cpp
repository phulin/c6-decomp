#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/Player/Cities.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace {
using namespace GameCore::Cache;
using GameCore::PlayerTypes;
using City::EventStream::Command;
using Q8 = c6::FixedPointT<8>;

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
    check(common.m_kConstants.m_kLocation == c6::PlotCoord::Default() && common.m_kVariants.m_szName.empty(),
          "default city name and location");
    const std::string name(120, 'C');
    common.m_kConstants = {id, {9, -7}, owner, true};
    common.m_kVariants = {owner, PlayerTypes{3}, 17, name, true, false, false, true};
    common.m_axCityYields.emplace_back(true, Q8{257}, Q8{-12});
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
    faith.m_kVariants = {GameCore::ReligionTypes{3}, GameCore::BeliefTypes{2}, {17}, GameCore::ReligionTypes{4}, 6};
    faith.m_vkReligionsInCity.push_back({GameCore::ReligionTypes{3}, 8, {288}});
    faith.m_vkReligiousPressureSources.push_back({{owner, id}, GameCore::ReligionTypes{3}, {91}, {85}, {6}});
    exercise_moves(faith.m_vkReligionsInCity[0]);
    exercise_moves(faith.m_vkReligiousPressureSources[0]);
    auto& identity = event.m_kCulturalIdentity.m_kValues;
    identity = {};
    identity.m_xLoyalty.raw = 361;
    identity.m_aPlayerIdentitiesPresent.push_back({owner, {17}, {-1}});
    identity.m_aCityIdentityPressures.push_back({{owner, id}, {10}, {1}, {2}, {3}, {4}});
    identity.m_aGovernorIdentityPressures.push_back({{owner, id}, owner, {13}});
    identity.m_aGreatWorkIdentityPressures.push_back({{owner, id}, owner, {33}});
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
    route.m_axOriginYields.push_back({345});
    route.m_axDestinationYields.push_back({-11});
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
    check(city->GetComponentID().GetOwner() == 4 && city->GetComponentID().GetID() == id
          && city->GetX() == 9 && city->GetY() == -7 && city->GetLocation() == c6::PlotCoord{9, -7}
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
    check(routes[0].m_kTraderUnit.GetID() == 92 && routes[0].m_kTraderUnit.type == 1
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
}
