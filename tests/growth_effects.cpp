#include "c6/growth_effects.hpp"

#include "c6/city_transfer.hpp"
#include "c6/district_placement.hpp"
#include "c6/modifiers.hpp"
#include "c6/purchase.hpp"
#include "construction_fixture.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::growth_effects;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

template<class Effect>
void counter(Record& city, Id& field, const char* reason) {
    Effect effect;
    field = 7;
    check(effect.Initialize(-257) && effect.amount == -2 && effect.Apply(city) && field == 5, reason);
    check(effect.Apply(city) && field == 3 && effect.Remove(city) && field == 5, reason);
    check(effect.Remove(city) && field == 7 && effect.Initialize() && !effect.amount, reason);
    field = 0;
}

void housing() {
    test::ConstructionFixture f;
    auto& city = f.city;
    auto& h = city.growth.housing;
    counter<AdjustBuildingHousing>(city, h.building_adjustment, "building housing");
    counter<AdjustImprovementHousing>(city, h.improvement_adjustment, "improvement housing");
    counter<AdjustCityHousingFromGreatPeople>(city, h.great_people, "Great Person housing");
    counter<AdjustCityHousingFromGreatWorks>(city, h.great_works, "Great Work housing");
    counter<AdjustPolicyHousing>(city, h.civics, "policy housing");
    counter<AdjustWaterHousing>(city, h.water_adjustment, "water housing");
    counter<AdjustCityHousingPerDistrict>(city, h.housing_per_district, "housing per district");
    city.ChangeHousingPerDistrict(INT32_MAX);
    city.ChangeHousingPerDistrict(1);
    check(city.GetHousingPerDistrict() == INT32_MIN, "per district wraps");
    city.ChangeHousingPerDistrict(INT32_MIN);
    h.district_count = 3;
    AdjustCityHousingPerDistrict districts;
    AdjustCityHousingFromGreatPeople grant;
    check(districts.Initialize(511) && districts.Apply(city) && grant.Initialize(512) && grant.Apply(city) &&
          CityGrowth::GetHousing(city.growth) == 7, "dry city with three districts and a Great Person");
    check(districts.Remove(city) && grant.Remove(city) && CityGrowth::GetHousing(city.growth) == 2,
          "remove contributions");
}

void amenities() {
    test::ConstructionFixture f;
    auto& city = f.city;
    auto& a = city.growth.amenities;
    counter<AdjustCityAmenitiesFromCityStates>(city, a.city_states, "city-state amenities");
    counter<AdjustCityAmenitiesFromGreatPeople>(city, a.great_people, "Great Person amenities");
    counter<AdjustCityAmenitiesFromReligion>(city, a.religion, "religious amenities");
    counter<AdjustPolicyAmenity>(city, a.civics, "policy amenity");
    counter<AdjustImprovementAmenity>(city, a.improvements, "improvement amenity");
    counter<AdjustTraitAmenity>(city, a.traits, "trait amenity");
    counter<AdjustNaturalWonderAmenity>(city, a.natural_wonders, "natural wonder amenity");
    check(AdjustNaturalWonderAmenity{}.SupportsRemove(), "natural wonder removal");
    AdjustReligionAmenitiesForMinimumFollowers religion;
    const std::array followers{3, 2, 8};
    a.followers = followers;
    check(religion.Initialize(513, 800) && religion.Apply(city) && a.per_qualifying_religion == 2 &&
          a.minimum_followers == 3 && CityGrowth::GetAmenitiesFromReligion(a) == 4,
          "two qualifying religions, including exact minimum");
    AdjustCityEntertainment show;
    check(show.Initialize(511) && !show.SupportsRemove() && !show.Apply(city) &&
          CityGrowth::GetAmenities(city.growth, Economic{100}) == 5, "false result after entertainment change");
    check(!show.Remove(city) && !a.entertainment_adjustment && religion.Remove(city) &&
          !a.minimum_followers && !a.per_qualifying_religion, "both removal mutations");
}

void flags() {
    test::ConstructionFixture f;
    auto& city = f.city;
    auto& player = f.cities.players.at(0);
    auto& h = city.growth.housing;
    auto& a = city.growth.amenities;
    AdjustCitiesFreshWaterBonus water;
    check(water.Initialize() && water.Apply(player) && !player.HasCitiesFreshWaterHousingBonus() &&
          water.Remove(player) && player.HasCitiesFreshWaterHousingBonus(), "inverse of default false");
    check(water.Initialize(true) && water.Apply(player) && player.HasCitiesFreshWaterHousingBonus() &&
          water.Remove(player) && !player.HasCitiesFreshWaterHousingBonus(), "setter ignores previous value");
    AdjustNoFreshWaterHousing dry;
    h.fresh_water = true;
    check(CityGrowth::GetHousingFromWater(h) == 5 && dry.Initialize(true) && dry.Apply(city) &&
          CityGrowth::GetHousingFromWater(h) == 2 && dry.Remove(city) && h.no_fresh_water_housing == 2,
          "fresh water suppression increments even on removal");
    check(dry.Initialize() && dry.Apply(city) && dry.Remove(city) && h.no_fresh_water_housing == 4,
          "underlying no-housing change ignores sign");
    AdjustAddAmenityPerAdjacentLuxury luxury;
    a.adjacent_luxury_plots = 3;
    check(luxury.Initialize() && luxury.Apply(city) && a.add_per_adjacent_luxury == -1 &&
          luxury.Remove(city) && !a.add_per_adjacent_luxury, "false subtracts one stack");
    check(luxury.Initialize(true) && luxury.Apply(city) && CityGrowth::GetAmenitiesFromLuxuries(a) == 3 &&
          luxury.Remove(city) && !CityGrowth::GetAmenitiesFromLuxuries(a), "adjacent luxury activation");
}

void districts() {
    test::ConstructionFixture f;
    district_placement::World world{f.world, {}};
    plot_yield::DistrictState state{};
    DistrictWork work{state, f.p->index};
    work.SetCity(f.city);
    AdjustDistrictAmenity amenity;
    AdjustDistrictHousing housing;
    check(amenity.Initialize(511) && amenity.Apply(work, world) && f.city.growth.amenities.districts == 1 &&
          housing.Initialize(-1) && housing.Apply(work, world) && f.city.growth.housing.district_adjustment == -1,
          "district resolves current owning city");
    check(amenity.Remove(work, world) && !f.city.growth.amenities.districts &&
          housing.Remove(work, world) && !f.city.growth.housing.district_adjustment, "district removal");

    const std::array copies{RegionalBuilding{.distance = 5, .instance = &work}};
    const std::array buildings{GrowthBuilding{.entertainment = 1, .regional_range = 3, .regional_copies = copies}};
    const std::array districts{DistrictEntertainment{0, 0, true, false, &work}};
    auto& sources = f.city.growth;
    sources.amenities.district_entertainment = districts;
    sources.buildings = buildings;
    AdjustDistrictExtraEntertainment local;
    AdjustDistrictExtraRegionalEntertainment extra;
    AdjustDistrictExtraRegionalRange range;
    check(local.Initialize(257) && local.Apply(work) && work.GetExtraEntertainment() == 1 &&
          extra.Initialize(768) && extra.Apply(work) && work.GetExtraRegionalEntertainment() == 3 &&
          CityGrowth::GetAmenitiesFromEntertainment(sources) == 1, "only local bonus before extending range");
    check(range.Initialize(520) && range.Apply(work) && work.GetExtraRegionalRange() == 2 &&
          CityGrowth::GetAmenitiesFromEntertainment(sources) == 5, "regional boost reaches bound city");
    check(extra.Remove(work) && CityGrowth::GetAmenitiesFromEntertainment(sources) == 2 &&
          range.Remove(work) && local.Remove(work) && CityGrowth::GetAmenitiesFromEntertainment(sources) == 0,
          "range and both entertainment counters revert");
}

void lake() {
    test::ConstructionFixture f;
    AdjustCityEntertainmentFromWonderAdjacentNextToLake effect;
    check(!effect.Initialize() && effect.Initialize(0) && !effect.Apply(f.city, f.world), "no building site");
    f.city.buildings.SetBuildingLocation(0, f.p->index, nullptr);
    f.cities.landmass_sizes = {{7, 9}, {8, 10}};
    auto water = [&](const Map::Plot* plot, int mass) {
        f.cities.plots[plot->index].landmass = mass;
        f.yields.plots[plot->index].terrain = 1;
    };
    water(f.p, 7);
    water(f.neighbor(0), 7);
    water(f.neighbor(5), 7);
    water(f.neighbor(4), 8);
    check(effect.Apply(f.city, f.world) && f.city.growth.amenities.entertainment_adjustment == 3,
          "counts lake site and two adjacent lake tiles, skips sea");
    check(!effect.SupportsRemove() && !effect.Remove(f.city) &&
          f.city.growth.amenities.entertainment_adjustment == 3, "lake bonus persists");
    f.city.buildings.SetBuildingLocation(0, 0, nullptr);
    check(effect.Apply(f.city, f.world) && f.city.growth.amenities.entertainment_adjustment == 3,
          "polar map edge with no lakes still succeeds");
}

void growth() {
    test::ConstructionFixture f;
    auto& city = f.city;
    city.city.population = 1;
    AdjustCityGrowth bonus;
    const GrowthInputs inputs{3 * 256, 5, 1};
    check(bonus.Initialize(10 * 256 + 255) && bonus.amount == 10 && bonus.Apply(city) &&
          city.GetGrowth().other_growth_q8 == 25 &&
          CityGrowth::GetOverallGrowthModifier(city.city, inputs, Economic{100}) == 281,
          "percent converted through float after arithmetic shift");
    check(bonus.Remove(city) && city.GetGrowth().other_growth_q8 == -1, "negative percent rounds down");
    check(bonus.Initialize(-1) && bonus.Apply(city) && city.GetGrowth().other_growth_q8 == -4 &&
          bonus.Remove(city) && city.GetGrowth().other_growth_q8 == -2, "fractional negative Amount");
}

void happiness() {
    test::ConstructionFixture f;
    f.cities.BindPlotYields(f.yields);
    f.cities.Initialize(f.city, {});
    auto& rates = f.city.yields.value();
    AdjustCityHappinessYield effect;
    check(effect.Initialize() && effect.happiness == Happiness::None && effect.yield == -1 &&
          !effect.amount, "missing definition defaults");
    check(effect.Initialize(Happiness::Happy, 2, 513) && effect.Apply(f.city) &&
          rates.GetHappinessNonFoodYieldModifier(Happiness::Happy, 2) == 12 * 256 &&
          rates.GetCityHappinessYieldModifier(Happiness::Happy, 3) == 0 &&
          rates.happiness_modifiers.front().person_class == -1, "filtered yield and happiness row");
    check(effect.Remove(f.city) && rates.happiness_modifiers.size() == 1,
          "positive Remove passes unchanged amount to the negative-only helper");
    check(effect.Initialize(Happiness::Happy, 2, -1) && effect.Apply(f.city) &&
          rates.happiness_modifiers.size() == 1 && effect.Remove(f.city) && rates.happiness_modifiers.empty(),
          "negative removal reaches the shared city helper");
}

void population() {
    test::ConstructionFixture f;
    auto& city = f.city;
    city.city.population = city.citizens.unassigned = 3;
    PopulationEffects effects{city.citizens};
    effects.workers.food_surplus_q8 = [] { return 0; };
    std::vector<Id> deltas;
    effects.signal = [&](const auto& current, Id delta) {
        check(&current == &city.city && city.citizens.unassigned == current.GetPopulation(),
              "citizen update before signal");
        deltas.push_back(delta);
    };
    auto bind = [&](Record& record) {
        check(&record == &city, "callback resolved owning city");
        return &effects;
    };
    AdjustCityPopulation direct;
    direct.effects = bind;
    check(direct.Initialize(511) && direct(city) && city.city.population == 4 &&
          direct.Remove(city) && city.city.population == 3 && deltas == std::vector{1, -1},
          "existing village action and its inverse");
    check(EditCity(f.builder, 0, 0x9002a) == &city && !EditCity(f.builder, 1, 42) &&
          !EditCity(f.builder, 0, 43) && !EditCity(f.builder, 0, UINT32_MAX),
          "player validity and occupied city slot independent of serial");
    check(EditCity(f.builder, city.GetComponentID()) == &city && !EditCity(f.builder, {}) &&
          !EditCity(f.builder, {0, 2, UINT32_MAX}), "component validity");
    AdjustPopulationFromPlot plot;
    auto owner = std::make_shared<modifiers::ModifierObject>(7);
    const std::weak_ptr<modifiers::ModifierObject> retained = owner;
    check(plot.Initialize(-257, owner) && plot.amount == -2, "resolved plot delta");
    owner.reset();
    check(!retained.expired() && !plot.Apply(f.builder, std::nullopt, bind) &&
          plot.Apply(f.builder, PlotCoord::Default(), bind) && plot.Apply(f.builder, PlotCoord{3, -2}, bind) &&
          plot.Apply(f.builder, f.neighbor(0)->location, bind) && deltas.size() == 2,
          "only missing interface fails, missing location and owner are no-ops");
    check(plot.Apply(f.builder, f.p->location, bind) && city.city.population == 1 &&
          plot.Apply(f.builder, f.p->location, bind) && city.city.population == 1 &&
          deltas == std::vector{1, -1, -2}, "population cannot fall through zero");
    check(!plot.Remove() && !plot.SupportsRemove() && plot.Initialize() && retained.expired(),
          "no undo and replacement drops retained modifier reference");

    auto& player = f.cities.players.at(0);
    AdjustExtraStartingPopulationOffHomeContinent start;
    check(start.Initialize(769) && start.Apply(player) && player.GetExtraStartingPopulationOffHomeContinent() == 3 &&
          start.Remove(player) && !player.GetExtraStartingPopulationOffHomeContinent(), "new city adjustment");
    city_transfer::CityRules rules;
    AdjustPopulationAfterConquest capture;
    check(capture.Initialize(60 * 256 + 1) && capture.Apply(rules) &&
          rules.CityPopulationAfterConquest(8, {}) == 4 && capture.Remove(rules) &&
          rules.population_after_conquest == 60, "conquest removal calls setter with ignored zero");
}

void training() {
    test::ConstructionFixture f;
    auto& record = f.city;
    auto& queue = record.queue;
    record.city.population = 3;
    record.population_unit_created.resize(2);
    std::array<TrainingDefinition, 2> definitions{};
    definitions[1].population_cost = 1;
    PlayerUnitProduction player;
    player.entries.resize(2);
    UnitTraining units{definitions, player, &record.city};
    units.population_source = &record;
    queue.effects.units = &units;
    queue.unit_modifiers.resize(2);
    auto finish = [&] {
        queue.units_q8 = {0, 256};
        queue.entries = {{{ProductionKind::unit, 1}}};
        BuildProgressStatus status;
        check(queue.CheckIfUnitFinished({1}, status) && status.finished, "unit completion");
    };
    AdjustCitySettlerConsumePop settler;
    AdjustCityPopulationCreateUnit grant;
    check(grant.Initialize() && grant.unit == -1 && !grant.amount &&
          grant.Initialize(513, 1) && grant.Apply(record) && units.GetPopulationUnitCreated(1) == 2 &&
          units.GetPopulationUnitCreated(0) == 0, "per-unit adjustment and default definition");
    check(settler.Initialize() && settler.Apply(record) && !record.GetSettlerConsumePop() &&
          !units.SettlerConsumesPopulation(), "bound training sees disabled settler cost");
    finish();
    check(record.city.population == 5 && grant.Remove(record) && !units.GetPopulationUnitCreated(1) &&
          settler.Remove(record) && units.SettlerConsumesPopulation(), "grant without cost, then undo");
    finish();
    check(record.city.population == 4, "population cost restored on next completion");
    check(settler.Initialize(true) && settler.Apply(record) && settler.Remove(record) &&
          !record.GetSettlerConsumePop(), "removal stores inverse");

    Treasury treasury{0};
    treasury.SetGoldBalance(500 * 256);
    religion::FaithInputs faith{f.faith};
    CityPurchase purchase{queue, record.GetID(), treasury, f.grants.State(0).religion, faith, f};
    player.entries[1].cost = 41;
    units.create_unit = [](Id, Id) { return 12u; };
    const PurchaseRequest request{BuildQueueNode{{ProductionKind::unit, 1}}, PurchaseYield::gold};
    check(grant.Apply(record) && purchase.Start(request) && record.city.population == 6,
          "purchase sees the live per-unit change and waived settler cost");
    check(grant.Remove(record) && settler.Apply(record) && purchase.Start(request) &&
          record.city.population == 5 && !f.gameplay.calls, "purchase after changing both effects");
}

void power() {
    test::ConstructionFixture f;
    auto& city = f.city;
    auto& state = city.turn.power;
    const std::array names{"GEOTHERMAL", "SOLAR", "WATER", "WIND", "MISC"};
    for (Id i = 0; i < 5; ++i) {
        const auto name = std::string("FREE_POWER_SOURCE_") + names[i];
        check(NameToFreePowerSourceType(initialization::MakeHash(name.c_str())) == i, "source hash");
    }
    check(NameToFreePowerSourceType(0) == -1, "unknown source");
    std::vector<bool> signals;
    PowerRules rules;
    rules.signal = [&](bool first) { signals.push_back(first); };
    const PowerTarget wind{&city, f.p->location};
    AdjustCityFreePower supply;
    check(supply.Initialize() && supply.source == -1 && !supply.amount &&
          supply.Initialize(513, "FREE_POWER_SOURCE_WIND") && supply.amount == 2 && supply.source == 3 &&
          !supply.Apply({}, rules) && !supply.Remove({}, rules) && signals.empty(),
          "missing interface or city has no effect");
    check(supply.Apply(wind, rules) && state.GetFreePower() == 512 &&
          state.free_sources == std::vector{FreePowerSource{512, 3, 1, f.p->location}},
          "free power source carries target plot");
    AdjustCityRequiredPower demand;
    check(demand.Initialize(3 * 256 + 1) && demand.Apply(city, rules) &&
          state.GetRequiredPower() == 768 && state.GetMissingPower() == 256, "whole demand becomes Q8");
    AdjustModifiedFreePowerInCity multiplier;
    check(multiplier.Initialize(50 * 256 + 255) && multiplier.SupportsRemove() &&
          multiplier.Apply(city, rules) && state.GetModifiedFreePower() == 50 &&
          state.IsFullyPowered({city.buildings, city.queue, rules}), "percentage closes shortage");
    check(multiplier.Remove(city, rules) && state.GetMissingPower() == 256 &&
          demand.Remove(city, rules) && !state.GetRequiredPower() && supply.Remove(wind, rules) &&
          !state.GetFreePower() && !state.free_sources.front().count, "demand and supply removal");
    check(signals == std::vector{true, false, false, false, false, false}, "each edit recalculates live power");
    check(supply.Initialize(256, "unknown") && supply.Apply({&city}, rules) &&
          state.free_sources.back() == FreePowerSource{256, -1, 1, PlotCoord::Default()} &&
          supply.Remove({&city}, rules) && !state.GetFreePower(), "missing plot uses invalid coordinate");
}
} // namespace

int main() {
    try {
        housing();
        amenities();
        flags();
        districts();
        lake();
        growth();
        happiness();
        population();
        training();
        power();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAddAmenityPerAdjacentLuxury
// XP2 test 0x2430f90
void test_0x2430f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2430f90";
}
// XP2 test 0x246c5b0
void test_0x246c5b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x246c5b0";
}
// XP2 test 0x2344830
void test_0x2344830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2344830";
}
// XP2 test 0x2344840
void test_0x2344840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2344840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingHousing
// XP2 test 0x2431030
void test_0x2431030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431030";
}
// XP2 test 0x246e090
void test_0x246e090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x246e090";
}
// XP2 test 0x2344ea0
void test_0x2344ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2344ea0";
}
// XP2 test 0x2344eb0
void test_0x2344eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2344eb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitiesFreshWaterBonus
// XP2 test 0x2431100
void test_0x2431100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431100";
}
// XP2 test 0x246fc40
void test_0x246fc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x246fc40";
}
// XP2 test 0x2345810
void test_0x2345810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2345810";
}
// XP2 test 0x2345820
void test_0x2345820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2345820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromCityStates
// XP2 test 0x2431190
void test_0x2431190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431190";
}
// XP2 test 0x2470c80
void test_0x2470c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2470c80";
}
// XP2 test 0x2346020
void test_0x2346020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346020";
}
// XP2 test 0x2346030
void test_0x2346030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople
// XP2 test 0x24311b0
void test_0x24311b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24311b0";
}
// XP2 test 0x24711e0
void test_0x24711e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24711e0";
}
// XP2 test 0x2346100
void test_0x2346100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346100";
}
// XP2 test 0x2346110
void test_0x2346110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346110";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAmenitiesFromReligion
// XP2 test 0x24311d0
void test_0x24311d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24311d0";
}
// XP2 test 0x2471740
void test_0x2471740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2471740";
}
// XP2 test 0x23461e0
void test_0x23461e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23461e0";
}
// XP2 test 0x23461f0
void test_0x23461f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23461f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainment
// XP2 test 0x2437590
void test_0x2437590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437590";
}
// XP2 test 0x25e8f60
void test_0x25e8f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e8f60";
}
// XP2 test 0x23ce600
void test_0x23ce600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce600";
}
// XP2 test 0x23ce610
void test_0x23ce610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ce610";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake
// XP2 test 0x2431260
void test_0x2431260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431260";
}
// XP2 test 0x2472790
void test_0x2472790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2472790";
}
// XP2 test 0x2346700
void test_0x2346700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346700";
}
// XP2 test 0x2346710
void test_0x2346710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityFreePower
// XP2 test 0x2437630
void test_0x2437630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437630";
}
// XP2 test 0x25eaa40
void test_0x25eaa40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25eaa40";
}
// XP2 test 0x23ceab0
void test_0x23ceab0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ceab0";
}
// XP2 test 0x23ceac0
void test_0x23ceac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ceac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGrowth
// XP2 test 0x24312c0
void test_0x24312c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24312c0";
}
// XP2 test 0x24737b0
void test_0x24737b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24737b0";
}
// XP2 test 0x2346bb0
void test_0x2346bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346bb0";
}
// XP2 test 0x2346bc0
void test_0x2346bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHappinessYield
// XP2 test 0x2431300
void test_0x2431300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431300";
}
// XP2 test 0x24742a0
void test_0x24742a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24742a0";
}
// XP2 test 0x2346e40
void test_0x2346e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346e40";
}
// XP2 test 0x2346e50
void test_0x2346e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346e50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatPeople
// XP2 test 0x2431320
void test_0x2431320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431320";
}
// XP2 test 0x2474800
void test_0x2474800() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2474800";
}
// XP2 test 0x2346fb0
void test_0x2346fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346fb0";
}
// XP2 test 0x2346fc0
void test_0x2346fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2346fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingFromGreatWorks
// XP2 test 0x2431340
void test_0x2431340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431340";
}
// XP2 test 0x2474d60
void test_0x2474d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2474d60";
}
// XP2 test 0x2347090
void test_0x2347090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2347090";
}
// XP2 test 0x23470a0
void test_0x23470a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23470a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityHousingPerDistrict
// XP2 test 0x2435ad0
void test_0x2435ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435ad0";
}
// XP2 test 0x257a250
void test_0x257a250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257a250";
}
// XP2 test 0x23a2f10
void test_0x23a2f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2f10";
}
// XP2 test 0x23a2f20
void test_0x23a2f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2f20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPopulationCreateUnit
// XP2 test 0x24376d0
void test_0x24376d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24376d0";
}
// XP2 test 0x25ec520
void test_0x25ec520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ec520";
}
// XP2 test 0x23cf0e0
void test_0x23cf0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf0e0";
}
// XP2 test 0x23cf0f0
void test_0x23cf0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf0f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityRequiredPower
// XP2 test 0x2437730
void test_0x2437730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437730";
}
// XP2 test 0x25ed500
void test_0x25ed500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ed500";
}
// XP2 test 0x23cf2a0
void test_0x23cf2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf2a0";
}
// XP2 test 0x23cf2b0
void test_0x23cf2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCitySettlerConsumePop
// XP2 test 0x2435c50
void test_0x2435c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435c50";
}
// XP2 test 0x257e310
void test_0x257e310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257e310";
}
// XP2 test 0x23a3a80
void test_0x23a3a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3a80";
}
// XP2 test 0x23a3a90
void test_0x23a3a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a3a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAmenity
// XP2 test 0x2431880
void test_0x2431880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431880";
}
// XP2 test 0x24813b0
void test_0x24813b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24813b0";
}
// XP2 test 0x234a1a0
void test_0x234a1a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a1a0";
}
// XP2 test 0x234a1b0
void test_0x234a1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a1b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraEntertainment
// XP2 test 0x24318c0
void test_0x24318c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24318c0";
}
// XP2 test 0x2481e70
void test_0x2481e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2481e70";
}
// XP2 test 0x234a3c0
void test_0x234a3c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a3c0";
}
// XP2 test 0x234a3d0
void test_0x234a3d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment
// XP2 test 0x24318e0
void test_0x24318e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24318e0";
}
// XP2 test 0x24823d0
void test_0x24823d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24823d0";
}
// XP2 test 0x234a4a0
void test_0x234a4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a4a0";
}
// XP2 test 0x234a4b0
void test_0x234a4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a4b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalRange
// XP2 test 0x2431900
void test_0x2431900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431900";
}
// XP2 test 0x2482930
void test_0x2482930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2482930";
}
// XP2 test 0x234a580
void test_0x234a580() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a580";
}
// XP2 test 0x234a590
void test_0x234a590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictHousing
// XP2 test 0x2431940
void test_0x2431940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431940";
}
// XP2 test 0x24833f0
void test_0x24833f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24833f0";
}
// XP2 test 0x234a780
void test_0x234a780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a780";
}
// XP2 test 0x234a790
void test_0x234a790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent
// XP2 test 0x2435e70
void test_0x2435e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435e70";
}
// XP2 test 0x2582f70
void test_0x2582f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2582f70";
}
// XP2 test 0x23a5040
void test_0x23a5040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5040";
}
// XP2 test 0x23a5050
void test_0x23a5050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementAmenity
// XP2 test 0x2435eb0
void test_0x2435eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435eb0";
}
// XP2 test 0x2583a70
void test_0x2583a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2583a70";
}
// XP2 test 0x23a5420
void test_0x23a5420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5420";
}
// XP2 test 0x23a5430
void test_0x23a5430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a5430";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementHousing
// XP2 test 0x2431ec0
void test_0x2431ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431ec0";
}
// XP2 test 0x2490620
void test_0x2490620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2490620";
}
// XP2 test 0x234d730
void test_0x234d730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d730";
}
// XP2 test 0x234d740
void test_0x234d740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustModifiedFreePowerInCity
// XP2 test 0x2437b60
void test_0x2437b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437b60";
}
// XP2 test 0x25f83f0
void test_0x25f83f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f83f0";
}
// XP2 test 0x23d1dc0
void test_0x23d1dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1dc0";
}
// XP2 test 0x23d1dd0
void test_0x23d1dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1dd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNaturalWonderAmenity
// XP2 test 0x2437ba0
void test_0x2437ba0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437ba0";
}
// XP2 test 0x25f8eb0
void test_0x25f8eb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f8eb0";
}
// XP2 test 0x23d21a0
void test_0x23d21a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d21a0";
}
// XP2 test 0x23d21b0
void test_0x23d21b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d21b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNoFreshWaterHousing
// XP2 test 0x2431f40
void test_0x2431f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431f40";
}
// XP2 test 0x2491be0
void test_0x2491be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2491be0";
}
// XP2 test 0x234dd30
void test_0x234dd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234dd30";
}
// XP2 test 0x234dd40
void test_0x234dd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234dd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyAmenity
// XP2 test 0x24327f0
void test_0x24327f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24327f0";
}
// XP2 test 0x24a7960
void test_0x24a7960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a7960";
}
// XP2 test 0x2353320
void test_0x2353320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353320";
}
// XP2 test 0x2353330
void test_0x2353330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPolicyHousing
// XP2 test 0x2432810
void test_0x2432810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432810";
}
// XP2 test 0x24a7ec0
void test_0x24a7ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a7ec0";
}
// XP2 test 0x2353400
void test_0x2353400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353400";
}
// XP2 test 0x2353410
void test_0x2353410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationAfterConquest
// XP2 test 0x24381c0
void test_0x24381c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24381c0";
}
// XP2 test 0x2609200
void test_0x2609200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2609200";
}
// XP2 test 0x23d60f0
void test_0x23d60f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d60f0";
}
// XP2 test 0x23d6100
void test_0x23d6100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPopulationFromPlot
// XP2 test 0x2432830
void test_0x2432830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432830";
}
// XP2 test 0x2432860
void test_0x2432860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432860";
}
// XP2 test 0x24a8420
void test_0x24a8420() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a8420";
}
// XP2 test 0x23534e0
void test_0x23534e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23534e0";
}
// XP2 test 0x23534f0
void test_0x23534f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23534f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers
// XP2 test 0x2438240
void test_0x2438240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438240";
}
// XP2 test 0x260a780
void test_0x260a780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260a780";
}
// XP2 test 0x23d64f0
void test_0x23d64f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d64f0";
}
// XP2 test 0x23d6500
void test_0x23d6500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTraitAmenity
// XP2 test 0x2436490
void test_0x2436490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436490";
}
// XP2 test 0x2593840
void test_0x2593840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2593840";
}
// XP2 test 0x23a8f30
void test_0x23a8f30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a8f30";
}
// XP2 test 0x23a8f40
void test_0x23a8f40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a8f40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWaterHousing
// XP2 test 0x24338a0
void test_0x24338a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24338a0";
}
// XP2 test 0x24cd100
void test_0x24cd100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24cd100";
}
// XP2 test 0x235c620
void test_0x235c620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235c620";
}
// XP2 test 0x235c630
void test_0x235c630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235c630";
}
#endif // XP2 scaffold
