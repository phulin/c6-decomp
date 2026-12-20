#include "GameCore/Player/Religion.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/City/Culture.hpp"
#include "ConstructionFixture.hpp"

#include <memory>
#include <stdexcept>

namespace {
namespace Cache = GameCore::Cache::City;
using GameCore::PlayerTypes;
using GameCore::ReligionTypes;
using GameCore::YieldTypes;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

struct Workers : Cache::Citizens {
    using Citizens::Citizens;
    using Citizens::Fill;
    using Citizens::GetPlotIndexWorkers;
};

void live_fills() {
    auto fixture = std::make_unique<Simulation::Test::ConstructionFixture>();
    auto& f = *fixture;
    auto& r = f.city;
    const auto calls = f.gameplay.GetCallCount();
    Cache::Instance cached;
    Cache::EventStream::Entry event;
    event.m_kCommon.m_kValues.m_kVariants.m_eOwner = PlayerTypes{0};
    cached.Update(event, false);
    Cache::Gold gold(&cached);
    gold.Initialize(&r.gold, true);
    gold.Update(&r.gold, true, true);
    gold.Fill(nullptr, event.m_kGold.m_kValues);
    gold.Check(nullptr, event.m_kGold.m_kValues);
    check(gold.GetCity() == &cached, "gold no-ops preserve the parent");

    r.citizens.plots = {{1, 0}, {2, 3}};
    r.citizens.focus = {{0, true, false}, {1, false, true}};
    Workers workers(&cached);
    workers.Initialize(&r.citizens, true);
    check(workers.GetPlotIndexWorkers(1) == 5 && !workers.GetPlotIndexWorkers(-1)
          && !workers.GetPlotIndexWorkers(2) && workers.IsFavoredYield(YieldTypes{0})
          && workers.IsDisfavoredYield(YieldTypes{1}) && !workers.IsFavoredYield(YieldTypes{2}),
          "worker counts, bounds and yield focus");
    GameCore::Cache::CityCitizens::EventStream::Entry workerEvent;
    Workers::Fill(&r.citizens, workerEvent.m_kValues);
    r.citizens.plots.clear();
    r.citizens.focus.clear();
    workers.Update(&r.citizens, false, true);
    check(!workers.GetPlotIndexWorkers(0) && !workers.IsFavoredYield(YieldTypes{0}), "shrink workers");
    workers.Update(workerEvent, true);
    Workers::Fill(&r.citizens, workerEvent.m_kValues);
    check(workers.GetPlotIndexWorkers(1) == 5 && workers.IsDisfavoredYield(YieldTypes{1}),
          "citizen event owns independent arrays");

    r.city.population = 3;
    r.city.growth.food_q8 = 257;
    r.growth.housing.civics = 7;
    r.growth.amenities.entertainment_adjustment = 4;
    r.growth.amenities.bankruptcy = 1;
    r.identity.loyalty_q8 = 55 * 256;
    f.defs.yields.resize(6);
    r.yields.emplace(Simulation::CityYields{r.city, r.citizens, r.queue, f.yields, r.plot_state});
    r.yields->effects[0].change = 10;
    r.yields->effects[4].change = 4;
    const Simulation::Economic economy{100};
    Cache::Growth growth(&cached);
    growth.Initialize(&r.city.growth, true, economy);
    check(growth.GetHousingFromCivics() == 7 && growth.GetAmenitiesFromEntertainment() == 4
          && growth.GetAmenitiesLostFromBankruptcy() == 1 && growth.GetFood().raw == 257
          && growth.GetLoyaltyGrowthModifier().raw == 192 && growth.GetFoodSurplus().raw == 4 * 256,
          "live growth sources and Q8 surplus");
    const auto happiness = static_cast<Simulation::Happiness>(growth.GetHappiness());
    r.yields->happiness_modifiers = {{happiness, 4, -11}, {happiness, 5, 7}};
    growth.Update(&r.city.growth, false, true, economy);
    check(growth.GetHappinessNonFoodYieldModifier().raw == r.yields->GetHappinessNonFoodYieldModifier(happiness, 5)
          && growth.GetGrowthThreshold() == economy.GetGrowthThreshold(3)
          && growth.GetTurnsUntilStarvation() == -1 && growth.GetTurnsUntilGrowth() > 0
          && growth.GetHousingGrowthModifier().raw == 256 && growth.GetOverallGrowthModifier().raw > 0
          && growth.GetHappinessGrowthModifier().raw == economy.GetHappinessGrowthModifier(happiness)
          && !growth.GetOtherGrowthModifier().raw && !growth.GetOccupationGrowthModifier().raw,
          "non-food modifiers use the last eligible definition");
    auto& g = event.m_kGrowth.m_kValues;
    g.m_kVariants.m_xHappinessNonFoodYieldModifier.raw = 123;
    f.defs.yields.resize(1);
    growth.Fill(&r.city.growth, g, economy);
    check(g.m_kVariants.m_xHappinessNonFoodYieldModifier.raw == 123, "food-only retains previous slot");
    f.defs.yields.resize(6);

    Simulation::BorderExpansion border{f.map, f.gameplay};
    border.first_cost = 15;
    border.later_exponent = 1;
    auto& culture = r.turn.culture;
    culture.stored_q8 = 259;
    culture.next_plot = 17;
    Simulation::Tourism::Rules tourismRules{f.cities};
    Simulation::Tourism::City tourism{r, tourismRules};
    r.yields->great_work_source = &tourism;
    Cache::Culture expansion(&cached);
    expansion.Initialize(&culture, false, border, economy);
    check(expansion.GetNextPlot() == 17 && expansion.GetNextPlotCultureCost() == 15
          && expansion.GetCurrentCulture().raw == 259 && expansion.GetCultureYield().raw == culture.GetCultureYield()
          && expansion.GetTurnsUntilExpansion() == culture.GetTurnsLeft(border, economy)
          && expansion.GetTourism() == tourism.GetTourism(), "culture and tourism views");
    culture.next_plot = -1;
    expansion.Update(&culture, true, true, border, economy);
    check(expansion.GetNextPlot() == -1, "culture updates clear previous plot");

    GameCore::Player::Religion other{1};
    GameCore::City::Instance source{{1, 0x10007}, other};
    source.city.population = 4;
    source.identity.location = source.view.location = {7, 6};
    r.view.location = r.identity.location;
    GameCore::Player::CulturalIdentity players[2]{{0}, {1}};
    players[0].met = {1};
    players[1].met = {0};
    players[0].governors.push_back({&r.identity, false, 2});
    players[1].governors.push_back({&source.identity, false, 0, -3});
    players[1].ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(-33));
    source.identity.great_works = 2;
    const GameCore::City::CulturalIdentity* locals[]{&r.identity, &source.identity};
    const Simulation::Identity::Context context{&f.map, players, locals};
    auto& id = r.identity;
    id.accumulated = {{GameCore::PlayerTypes(1), GameCore::FixedPoint::FromRaw(257), false}};
    id.trend = Simulation::Identity::Trend::falling;
    id.turns = 12;
    id.per_turn_q8 = -19;
    Cache::CulturalIdentity loyalty(&cached);
    loyalty.Initialize(&id, true, context);
    check(loyalty.GetLoyalty().raw == 55 * 256 && loyalty.GetMaxLoyalty().raw == 100 * 256
          && loyalty.GetLoyaltyLevel() == GameCore::LoyaltyLevels{2} && loyalty.GetTurnsToConversion() == 12
          && loyalty.GetConversionOutcome() == GameCore::IdentityConversionOutcome{1}
          && loyalty.GetPlayerIdentitiesInCity().front().xIdentityTotal.raw == 257
          && loyalty.GetIdentityPerTurnFromNearbyOwnedGovernors().raw == 512
          && loyalty.GetIdentityPerTurnFromNearbyForeignGovernors().raw == -768
          && loyalty.GetIdentityPerTurnFromNearbyForeignGreatWorks().raw == -66
          && !loyalty.GetIdentityPerTurnFromNearbyOwnedGreatWorks().raw
          && !loyalty.GetIdentityPerTurnFromNearbyOwnedCities().raw
          && !loyalty.GetIdentityPerTurnFromNearbyForeignCities().raw
          && loyalty.GetGreatWorkIdentityPressures().front().kCityID.GetID() == 0x10007
          && !loyalty.GetCityIdentityPressures().empty(), "identity pressure order and ownership");
    const Simulation::Identity::PressureQuery query{context, 0, id.location};
    check(loyalty.GetLoyaltyPerTurnFromIdentityPressureRatio().raw == query.GetLoyaltyPerTurnFromIdentityPressureRatio()
          && loyalty.GetLoyaltyPerTurn().raw == id.CalculateLoyaltyPerTurn(context)
          && loyalty.GetIdentityPerTurnFromOwnership().raw == id.GetIdentityPerTurnFromOwnership(context)
          && loyalty.GetIdentityPerTurnFromMartialLaw().raw == id.GetIdentityPerTurnFromMartialLaw(context)
          && loyalty.GetIdentityPerTurnFromOccupation().raw == id.GetIdentityPerTurnFromOccupation(context)
          && loyalty.GetIdentityPerTurnFromStarvation().raw == id.GetIdentityPerTurnFromStarvation(context)
          && loyalty.GetIdentityPerTurnFromTradeRoutes().raw == id.GetIdentityPerTurnFromTradeRoutes(context)
          && loyalty.GetIdentityPerTurnFromGovernor().raw == id.GetIdentityPerTurnFromGovernor()
          && loyalty.GetIdentityPerTurnFromHappiness().raw == id.GetIdentityPerTurnFromHappiness(context)
          && loyalty.GetIdentityPerTurnFromReligion().raw == id.GetIdentityPerTurnFromReligion(context)
          && loyalty.GetIdentityPerTurnFromInfluenceTokens().raw == id.GetIdentityPerTurnFromInfluenceTokens(context)
          && loyalty.GetIdentityPerTurnFromModifiers().raw == id.GetIdentityPerTurnFromModifiers()
          && loyalty.GetIdentityPerTurnFromOriginalOwnership().raw == id.GetIdentityPerTurnFromOriginalOwnership(context)
          && loyalty.GetIdentityPerTurnFromOwnershipBeforeOccupation().raw == id.GetIdentityPerTurnFromOwnershipBeforeOccupation(context)
          && loyalty.GetIdentityPerTurnFromFreeCities().raw == id.GetIdentityPerTurnFromFreeCities(context)
          && loyalty.GetIdentityPerTurnFromCityStates().raw == id.GetIdentityPerTurnFromCityStates(context),
          "identity breakdown");
    id.always_loyal = 1;
    id.accumulated.clear();
    loyalty.Update(&id, false, true, context);
    check(!loyalty.GetLoyaltyPerTurn().raw && loyalty.GetPlayerIdentitiesInCity().empty(),
          "fully loyal branch and clear");

    f.faith.players[0].pantheon = 9;
    r.faith.entries = {{GameCore::ReligionTypes(2), 2, GameCore::FixedPoint::FromRaw(257), false}, {GameCore::ReligionTypes(1), 1, GameCore::FixedPoint::FromRaw(21), false}};
    r.faith.majority = 2;
    r.faith.next = 1;
    r.faith.turns = 5;
    source.faith.majority = 1;
    f.religions.religions.Edit() = {{1, 1, source.view.location}, {2, 0, {1, 2}}};
    GameCore::City::Religion* all[]{&r.faith, &source.faith};
    f.religions.ever_alive_cities = all;
    Cache::Religion religion(&cached);
    religion.Initialize(&r.faith, true, f.faith, f.religions);
    const GameCore::Player::CityID sourceID(PlayerTypes{1}, 0x10007);
    check(religion.GetMajorityReligion() == ReligionTypes{2} && religion.GetActivePantheon() == GameCore::BeliefTypes{9}
          && religion.GetPressureFromCity().raw == 256 && religion.GetNextReligion() == ReligionTypes{1}
          && religion.GetTurnsToNextReligion() == 5 && religion.GetReligiousPressureSources().size() == 1
          && religion.GetTotalPressureOnCity(ReligionTypes{1}).raw == 1024
          && religion.GetAdjacentCityReligiousPressure(ReligionTypes{1}, sourceID).raw == 1024
          && !religion.GetAdjacentCityReligiousPressure(ReligionTypes{2}, sourceID).raw
          && !religion.GetAdjacentCityReligiousPressure(ReligionTypes{1}, r.GetComponentID()).raw,
          "religion source IDs, forecast and summed pressure");
    Cache::Religion::ReligionInCityVector rows;
    religion.GetReligionsInCity(rows);
    check(rows.size() == 2 && rows[0].m_xPressure.raw == 257 && rows[1].m_iFollowers == 1,
          "religion list preserves order and fractions");
    GameCore::City::CityReligiousPressure row;
    row.eReligionType = ReligionTypes{1};
    row.kCityID = sourceID;
    row.xReligiousPressureFromCity.raw = 257;
    row.xReligiousPressureFromTrade.raw = 19;
    auto copy = row;
    auto moved = std::move(copy);
    copy = moved;
    row = std::move(copy);
    check(row.GetReligiousPressureTotal().raw == 276 && row.kCityID == sourceID, "pressure row transfers");
    source.faith.majority = -1;
    r.faith.entries.clear();
    religion.Update(&r.faith, false, true, f.faith, f.religions);
    religion.GetReligionsInCity(rows);
    check(rows.empty() && religion.GetReligiousPressureSources().empty(), "empty repeated religion fill");
    check(f.gameplay.GetCallCount() == calls, "read-only snapshots consume no gameplay RNG");
}
} // namespace

int main() { live_fills(); }
