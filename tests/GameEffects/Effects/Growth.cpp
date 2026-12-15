#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "DistrictAmountEffectFixture.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/Effects/CulturalIdentity.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameEffects/Effects/GoodyHut.hpp"
#include "PlayerAmountEffectFixture.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameCore/City/Gold.hpp"
#include "AmountEffectFixture.hpp"

#include <array>
#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::GrowthEffects;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

template<class Effect>
void counter(Test::CityProductionFixture& f, Id& field, const char* reason) {
    auto effect = Test::CreateAmount<Effect>(f, "-1.00390625");
    field = 7;
    auto& dirty = Test::ComponentDirty(f, "m_kGrowth");
    dirty = false;
    constexpr bool edits_growth = !std::is_same_v<Effect, GameEffects::Effects::AdjustCityHousingPerDistrict>;
    check(effect->Apply(f.subject, 0) && field == 5 && dirty == edits_growth, reason);
    check(effect->Apply(f.subject, 0) && field == 3 && effect->Remove(f.subject, 0) && field == 5, reason);
    dirty = false;
    check(effect->Remove(f.subject, 0) && field == 7 && dirty == edits_growth, reason);
    f.definition->arguments.clear();
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && field == 7, reason);
    field = 0;
}

void housing() {
    Test::CityProductionFixture f;
    auto& city = f.city;
    auto& h = city.growth.housing;
    counter<GameEffects::Effects::AdjustBuildingHousing>(f, h.building_adjustment, "building housing");
    counter<GameEffects::Effects::AdjustImprovementHousing>(f, h.improvement_adjustment, "improvement housing");
    counter<GameEffects::Effects::AdjustCityHousingFromGreatPeople>(f, h.great_people, "Great Person housing");
    counter<GameEffects::Effects::AdjustCityHousingFromGreatWorks>(f, h.great_works, "Great Work housing");
    counter<GameEffects::Effects::AdjustPolicyHousing>(f, h.civics, "policy housing");
    counter<GameEffects::Effects::AdjustWaterHousing>(f, h.water_adjustment, "water housing");
    counter<GameEffects::Effects::AdjustCityHousingPerDistrict>(f, h.housing_per_district, "housing per district");
    city.ChangeHousingPerDistrict(INT32_MAX);
    city.ChangeHousingPerDistrict(1);
    check(city.GetHousingPerDistrict() == INT32_MIN, "per district wraps");
    city.ChangeHousingPerDistrict(INT32_MIN);
    h.district_count = 3;
    auto districts = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityHousingPerDistrict>(f, "1.99609375");
    auto grant = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityHousingFromGreatPeople>(f, "2");
    check(districts->Apply(f.subject, 0) && grant->Apply(f.subject, 0) &&
          GameCore::City::Growth::GetHousing(city.growth) == 7, "dry city with three districts and a Great Person");
    check(districts->Remove(f.subject, 0) && grant->Remove(f.subject, 0) && GameCore::City::Growth::GetHousing(city.growth) == 2,
          "remove contributions");
}

void amenities() {
    Test::CityProductionFixture f;
    auto& city = f.city;
    auto& a = city.growth.amenities;
    counter<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>(f, a.city_states, "city-state amenities");
    counter<GameEffects::Effects::AdjustCityAmenitiesFromGreatPeople>(f, a.great_people, "Great Person amenities");
    counter<GameEffects::Effects::AdjustCityAmenitiesFromReligion>(f, a.religion, "religious amenities");
    counter<GameEffects::Effects::AdjustPolicyAmenity>(f, a.civics, "policy amenity");
    counter<GameEffects::Effects::AdjustImprovementAmenity>(f, a.improvements, "improvement amenity");
    counter<GameEffects::Effects::AdjustTraitAmenity>(f, a.traits, "trait amenity");
    counter<GameEffects::Effects::AdjustNaturalWonderAmenity>(f, a.natural_wonders, "natural wonder amenity");
    check(GameEffects::Effects::AdjustNaturalWonderAmenity{}.SupportsRemove(), "natural wonder removal");
    GameEffects::Effects::AdjustReligionAmenitiesForMinimumFollowers religion;
    const std::array followers{3, 2, 8};
    a.followers = followers;
    check(religion.Initialize(513, 800) && religion.Apply(city) && a.per_qualifying_religion == 2 &&
          a.minimum_followers == 3 && GameCore::City::Growth::GetAmenitiesFromReligion(a) == 4,
          "two qualifying religions, including exact minimum");
    auto show = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityEntertainment>(f, "1.99609375");
    check(!show->SupportsRemove() && !show->Apply(f.subject, 0) &&
          GameCore::City::Growth::GetAmenities(city.growth, Economic{100}) == 5, "false result after entertainment change");
    check(!show->Remove(f.subject, 0) && !a.entertainment_adjustment && religion.Remove(city) &&
          !a.minimum_followers && !a.per_qualifying_religion, "both removal mutations");
}

void flags() {
    Test::PlayerAmountFixture f;
    auto& city = f.city;
    auto& player = f.cities.players.at(0);
    auto& h = city.growth.housing;
    auto& a = city.growth.amenities;
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustCitiesFreshWaterBonus>(
        f, f.recipient, "HasBonus", false, [&] { return player.HasCitiesFreshWaterHousingBonus(); });
    using namespace GameEffects::Effects;
    auto dry = Test::CreateAmount<AdjustNoFreshWaterHousing>(f, "true", "NoHousing");
    auto wet = Test::CreateAmount<AdjustNoFreshWaterHousing>(f, nullptr);
    h.fresh_water = true;
    check(GameCore::City::Growth::GetHousingFromWater(h) == 5 && ApplyAmount(f, dry, "m_kGrowth") &&
          GameCore::City::Growth::GetHousingFromWater(h) == 2 && ApplyAmount(f, wet, "m_kGrowth") &&
          h.no_fresh_water_housing == 2 && RemoveAmount(f, wet, "m_kGrowth") &&
          RemoveAmount(f, dry, "m_kGrowth") && h.no_fresh_water_housing == 4,
          "fresh water suppression increments even on removal and false arguments");
    auto luxury = Test::CreateAmount<AdjustAddAmenityPerAdjacentLuxury>(f, "true", "AddAmenity");
    auto subtract = Test::CreateAmount<AdjustAddAmenityPerAdjacentLuxury>(f, nullptr);
    a.adjacent_luxury_plots = 3;
    check(ApplyAmount(f, subtract, "m_kGrowth") && a.add_per_adjacent_luxury == -1 &&
          ApplyAmount(f, luxury, "m_kGrowth") && !GameCore::City::Growth::GetAmenitiesFromLuxuries(a) &&
          ApplyAmount(f, luxury, "m_kGrowth") && GameCore::City::Growth::GetAmenitiesFromLuxuries(a) == 3 &&
          RemoveAmount(f, luxury, "m_kGrowth") && !GameCore::City::Growth::GetAmenitiesFromLuxuries(a) &&
          RemoveAmount(f, luxury, "m_kGrowth") && RemoveAmount(f, subtract, "m_kGrowth") &&
          !a.add_per_adjacent_luxury, "luxury amenities activate only above zero");
}

void districts() {
    Test::CityProductionFixture f;
    Test::DistrictAmountFixture live(f);
    auto& work = live.site.work;
    auto amenity = Test::CreateAmount<GameEffects::Effects::AdjustDistrictAmenity>(live, "1.99609375");
    auto housing = Test::CreateAmount<GameEffects::Effects::AdjustDistrictHousing>(live, "-0.00390625");
    auto& dirty = Test::ComponentDirty(f, "m_kGrowth");
    dirty = false;
    check(amenity->Apply(live.subject, 1) && dirty && f.city.growth.amenities.districts == 1,
          "district resolves current owning city");
    dirty = false;
    check(housing->Apply(live.subject, 2) && dirty && f.city.growth.housing.district_adjustment == -1,
          "negative district housing floors");
    dirty = false;
    check(amenity->Remove(live.subject, 1) && dirty && !f.city.growth.amenities.districts, "district amenity removal");
    dirty = false;
    check(housing->Remove(live.subject, 2) && dirty && !f.city.growth.housing.district_adjustment, "district housing removal");

    f.plot.owner = 1;
    check(!amenity->Apply(live.subject, 1) && !housing->Remove(live.subject, 2),
          "stale district subject rejected after an ownership change");
    f.plot.owner = 0;

    const std::array copies{RegionalBuilding{.distance = 5, .instance = &work}};
    const std::array buildings{GameCore::Definition::Building_XP2{.entertainment = 1, .regional_range = 3, .regional_copies = copies}};
    const std::array districts{DistrictEntertainment{0, 0, true, false, &work}};
    auto& sources = f.city.growth;
    sources.amenities.district_entertainment = districts;
    sources.buildings = buildings;
    auto local = Test::CreateAmount<GameEffects::Effects::AdjustDistrictExtraEntertainment>(live, "1.00390625");
    auto extra = Test::CreateAmount<GameEffects::Effects::AdjustDistrictExtraRegionalEntertainment>(live, "3");
    auto range = Test::CreateAmount<GameEffects::Effects::AdjustDistrictExtraRegionalRange>(live, "2.03125");
    check(local->Apply(live.subject, 1) && work.native->GetExtraEntertainment() == 1 &&
          extra->Apply(live.subject, 2) && work.native->GetExtraRegionalEntertainment() == 3 &&
          GameCore::City::Growth::GetAmenitiesFromEntertainment(sources) == 1, "only local bonus before extending range");
    check(range->Apply(live.subject, 3) && work.native->GetExtraRegionalRange() == 2 &&
          GameCore::City::Growth::GetAmenitiesFromEntertainment(sources) == 5, "regional boost reaches bound city");
    check(extra->Remove(live.subject, 2) && GameCore::City::Growth::GetAmenitiesFromEntertainment(sources) == 2 &&
          range->Remove(live.subject, 3) && local->Remove(live.subject, 1) &&
          GameCore::City::Growth::GetAmenitiesFromEntertainment(sources) == 0,
          "range and both entertainment counters revert");
}

void lake() {
    Test::ConstructionFixture f;
    GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake effect;
    check(!effect.Initialize() && effect.Initialize(0) && !effect.Apply(f.city, f.world), "no building site");
    f.city.buildings.SetBuildingLocation(0, f.p->index, nullptr);
    f.cities.landmass_sizes = {{7, 9}, {8, 10}};
    auto water = [&](const GameCore::Map::IInstance::Plot* plot, int mass) {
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
    Test::CityProductionFixture f;
    auto& city = f.city;
    city.city.population = 1;
    auto bonus = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustCityGrowth>(f, "10.99609375");
    const GrowthInputs inputs{3 * 256, 5, 1};
    check(bonus->Apply(f.subject, 0) &&
          city.GetGrowth().other_growth_q8 == 25 &&
          GameCore::City::Growth::GetOverallGrowthModifier(city.city, inputs, Economic{100}) == 281,
          "percent converted through float after arithmetic shift");
    check(bonus->Remove(f.subject, 0) && city.GetGrowth().other_growth_q8 == -1, "negative percent rounds down");
    f.definition->arguments = {{"Amount", "-0.00390625"}};
    check(bonus->Initialize(f.params) && bonus->Apply(f.subject, 0) && city.GetGrowth().other_growth_q8 == -4 &&
          bonus->Remove(f.subject, 0) && city.GetGrowth().other_growth_q8 == -2, "fractional negative Amount");
}

void happiness() {
    Test::ConstructionFixture f;
    f.cities.BindPlotYields(f.yields);
    f.cities.Initialize(f.city, {});
    auto& rates = f.city.yields.value();
    GameEffects::Effects::AdjustCityHappinessYield effect;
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
    Test::PlayerAmountFixture f;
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
    auto bind = [&](GameCore::City::Instance& record) {
        check(&record == &city, "callback resolved owning city");
        return &effects;
    };
    PlayerUnitProduction costs;
    UnitTraining units{{}, costs, &city.city};
    units.population_effects = &effects;
    city.queue.effects.units = &units;
    auto direct = Test::CreateAmount<GameEffects::Effects::AdjustCityPopulation>(f, "1.99609375");
    check(direct->Apply(f.subject, 0) && city.city.population == 4 &&
          direct->Remove(f.subject, 0) && city.city.population == 3 && deltas == std::vector{1, -1},
          "existing village action and its inverse");
    check(EditCity(f.builder, 0, 0x9002a) == &city && !EditCity(f.builder, 1, 42) &&
          !EditCity(f.builder, 0, 43) && !EditCity(f.builder, 0, UINT32_MAX),
          "player validity and occupied city slot independent of serial");
    check(EditCity(f.builder, city.GetComponentID()) == &city && !EditCity(f.builder, {}) &&
          !EditCity(f.builder, {GameCore::PlayerTypes(0), UINT32_MAX, GameCore::Player::ComponentID::CITY}), "component validity");
    GameEffects::Effects::AdjustPopulationFromPlot plot;
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(7);
    const std::weak_ptr<GameEffects::Objects::ModifierObject> retained = owner;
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
    auto start = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustExtraStartingPopulationOffHomeContinent>(f, "3.00390625");
    check(start->Apply(f.recipient, 0) && player.GetExtraStartingPopulationOffHomeContinent() == 3 &&
          start->Remove(f.recipient, 0) && !player.GetExtraStartingPopulationOffHomeContinent(), "new city adjustment");
    CityTransfer::CityRules rules;
    GameEffects::Effects::AdjustPopulationAfterConquest capture;
    check(capture.Initialize(60 * 256 + 1) && capture.Apply(rules) &&
          rules.CityPopulationAfterConquest(8, {}) == 4 && capture.Remove(rules) &&
          rules.population_after_conquest == 60, "conquest removal calls setter with ignored zero");
}

void training() {
    Test::ConstructionFixture f;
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
    GameEffects::Effects::AdjustCitySettlerConsumePop settler;
    GameEffects::Effects::AdjustCityPopulationCreateUnit grant;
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

    GameCore::Player::Treasury treasury{0};
    treasury.SetGoldBalance(500 * 256);
    Simulation::Religion::FaithInputs faith{f.faith};
    CityPurchase purchase{queue, record.GetID(), treasury, f.grants.State(0).religion, faith, f};
    player.entries[1].cost = 41;
    units.create_unit = [](Id, Id) { return 12u; };
    const PurchaseRequest request{GameCore::City::BuildQueueNode{{ProductionKind::unit, 1}}, PurchaseYield::gold};
    check(grant.Apply(record) && purchase.Start(request) && record.city.population == 6,
          "purchase sees the live per-unit change and waived settler cost");
    check(grant.Remove(record) && settler.Apply(record) && purchase.Start(request) &&
          record.city.population == 5 && !f.gameplay.calls, "purchase after changing both effects");
}

struct CityWithoutPlot : GameEffects::Objects::ModifierObject, GameEffects::ICityInterface {
    GameCore::City::Instance* city = nullptr;
    GameEffects::IModifierObjectInterface* QueryInterface(const GameEffects::ModifierObjectInterfaceTypeId& type, bool) override {
        return type == ICityInterface::GetInterfaceTypeId() ? this : nullptr;
    }
    const GameCore::City::Instance* GetCity() const override { return city; }
    GameCore::City::Instance* EditCity() override { return city; }
    GameCore::Player::ComponentID GetCityComponentId() const override { return city->GetComponentID(); }
};

void power() {
    using GameCore::Definition::Utility;
    using GameCore::FreePowerSourceTypes;
    using Supply = GameEffects::Effects::AdjustCityFreePower;
    using Demand = GameEffects::Effects::AdjustCityRequiredPower;
    Test::CityProductionFixture f;
    auto& city = f.city;
    auto& state = city.turn.power;
    const std::array names{"GEOTHERMAL", "SOLAR", "WATER", "WIND", "MISC"};
    for (Id i = 0; i < 5; ++i) {
        const auto name = std::string("FREE_POWER_SOURCE_") + names[i];
        check(Utility::NameToFreePowerSourceType(GameCore::Utilities::MakeHash(name.c_str())) == FreePowerSourceTypes(i), "source hash");
    }
    check(Utility::NameToFreePowerSourceType(0) == FreePowerSourceTypes(-1), "unknown source");
    std::vector<bool> signals;
    auto& rules = city.turn.power_rules;
    rules.signal = [&](bool first) { signals.push_back(first); };
    auto zero = Test::CreateAmount<Supply>(f, nullptr);
    auto noPlot = std::make_shared<CityWithoutPlot>();
    f.definition->arguments = {{"Amount", "2.00390625"}, {"SourceType", "FREE_POWER_SOURCE_WIND"}};
    auto supply = GameEffects::Factories::EffectFactory<Supply>{}.Create(f.params);
    check(supply && !supply->Apply(f.owner, 1) && !supply->Remove(f.owner, 1) &&
          !supply->Apply(noPlot, 1) && !supply->Remove(noPlot, 1) &&
          Test::ApplyAmount(f, zero, "m_kPower") && Test::RemoveAmount(f, zero, "m_kPower") &&
          state.free_sources.empty() && signals.empty(), "missing interface, missing city and zero amount");
    check(Test::ApplyAmount(f, supply, "m_kPower") && state.GetFreePower() == 512 &&
          state.free_sources == std::vector{GameCore::City::FreePowerSource{512, 3, 1, city.identity.location}},
          "free power source carries target plot");
    auto demand = Test::CreateAmount<Demand>(f, "3.00390625");
    check(Test::ApplyAmount(f, demand, "m_kPower") &&
          state.GetRequiredPower() == 768 && state.GetMissingPower() == 256, "whole demand becomes Q8");
    auto multiplier = Test::CreateAmount<GameEffects::Effects::AdjustModifiedFreePowerInCity>(f, "50.99609375");
    check(multiplier->SupportsRemove() && Test::ApplyAmount(f, multiplier, "m_kPower") && state.GetModifiedFreePower() == 50 &&
          state.IsFullyPowered({city.buildings, city.queue, rules}), "percentage closes shortage");
    check(Test::RemoveAmount(f, multiplier, "m_kPower") && state.GetMissingPower() == 256 &&
          Test::RemoveAmount(f, demand, "m_kPower") && !state.GetRequiredPower() && Test::RemoveAmount(f, supply, "m_kPower") &&
          !state.GetFreePower() && !state.free_sources.front().count, "demand and supply removal");
    check(signals == std::vector{true, false, false, false, false, false}, "each edit recalculates live power");
    noPlot->city = &city;
    Test::DistrictAmountFixture district(f);
    check(supply->Apply(district.subject, 2) &&
          state.free_sources.back() == GameCore::City::FreePowerSource{512, 3, 1, f.p->location} &&
          supply->Remove(district.subject, 2) && !state.GetFreePower(), "district subject credits its own plot");
    auto unknown = Test::CreateAmount<Supply>(f, "1");
    check(unknown->Apply(noPlot, 1) &&
          state.free_sources.back() == GameCore::City::FreePowerSource{256, -1, 1, PlotCoord::Default()} &&
          unknown->Remove(noPlot, 1) && !state.GetFreePower(), "missing plot uses invalid coordinate");
}
// Stock collection/effect pairs and arguments with already qualified subjects.
void registeredCityEffects() {
    namespace rosters = Simulation::Modifiers::Collections;
    using GameCore::Utilities::MakeHash;
    using namespace GameEffects::Effects;
    Test::ConstructionFixture f;
    rosters::Roster roster;
    Test::DistrictAmountFixture live(f);
    auto city = live.objects.MakeObject(&f.city);
    auto player = live.objects.MakeObject(&f.game.players[0]);
    rosters::District site{live.subject, f.city.key};
    rosters::City settlement{city, f.city.key};
    settlement.districts.push_back(&site);
    rosters::Player civilization{player, 0};
    civilization.cities.push_back(&settlement);
    roster.city = [&](WorkerCityID key) { return key == f.city.key ? &settlement : nullptr; };
    roster.player = [&](int id) { return id == 0 ? &civilization : nullptr; };
    Modifiers::ModifierRegistry registry;
    for (auto name : {"COLLECTION_PLAYER_CITIES", "COLLECTION_CITY_DISTRICTS"}) {
        auto factory = roster.Factory(MakeHash(name), name);
        check(factory.has_value(), "stock roster collection");
        registry.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(*factory));
    }
    auto row = [&](const char* name, const char* collection, const char* effect) {
        registry.rows.push_back({MakeHash(collection), MakeHash(effect), MakeHash(name)});
        return MakeHash(name);
    };
    const auto monument = row("MODIFIER_SINGLE_CITY_ADJUST_IDENTITY_PER_TURN", "COLLECTION_OWNER",
                              AdjustCityIdentityPerTurn::GetTypeName());
    const auto age = row("MODIFIER_PLAYER_CITIES_ADJUST_IDENTITY_PER_CITIZEN", "COLLECTION_PLAYER_CITIES",
                         AdjustCityIdentityPerCitizen::GetTypeName());
    const auto aqueduct = row("MODIFIER_PLAYER_DISTRICT_ADJUST_DISTRICT_AMENITY", "COLLECTION_OWNER",
                              AdjustDistrictAmenity::GetTypeName());
    const auto amenity = row("MODIFIER_CITY_DISTRICTS_ADJUST_DISTRICT_AMENITY", "COLLECTION_CITY_DISTRICTS",
                             AdjustDistrictAmenity::GetTypeName());
    const auto housing = row("MODIFIER_CITY_DISTRICTS_ADJUST_DISTRICT_HOUSING", "COLLECTION_CITY_DISTRICTS",
                             AdjustDistrictHousing::GetTypeName());
    const auto freePower = row("MODIFIER_SINGLE_CITY_ADJUST_FREE_POWER", "COLLECTION_OWNER",
                               AdjustCityFreePower::GetTypeName());
    const auto requiredPower = row("MODIFIER_SINGLE_CITY_ADJUST_REQUIRED_POWER", "COLLECTION_OWNER",
                                   AdjustCityRequiredPower::GetTypeName());
    Modifiers::RegisterEffects(registry, live.effects);
    Modifiers::RegisterEffects(registry, live.effects);
    check(registry.effects.size() == 6, "one registered factory per product");
    auto& system = live.effects.GetModifierSystem();
    system.Initialize(registry);
    auto attach = [&](const Modifiers::Object& owner, const char* name, std::uint32_t type, Modifiers::ModifierArguments args) {
        auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
        definition->id = name;
        definition->type = type;
        definition->arguments = std::move(args);
        auto result = system.AttachModifier(owner, definition, true);
        check(!result.code && result.modifier, name);
        return result.modifier;
    };
    auto loyalty = attach(city, "MONUMENT_LOYALTY", monument, {{"Amount", "1"}});
    auto golden = attach(player, "GOLDEN_AGE_CITY_IDENTITY", age, {{"Amount", "0.5"}});
    const auto& identity = f.city.GetCulturalIdentity();
    check(identity.GetIdentityPerTurnFromModifiers() == 256 && identity.GetExtraIdentityPerTurnPerCitizen() == 128,
          "monument and golden age use independent counters");
    golden->Deactivate();
    auto dark = attach(player, "DARK_AGE_CITY_IDENTITY", age, {{"Amount", "-0.5"}});
    check(identity.GetExtraIdentityPerTurnPerCitizen() == -128, "dark age retains fractional penalty");
    auto water = attach(live.subject, "AQUEDUCT_ADDAMENITIES", aqueduct, {{"Amount", "1"}});
    auto holy = attach(city, "RIVER_GODDESS_HOLY_SITE_AMENITIES_MODIFIER", amenity, {{"Amount", "2"}});
    auto homes = attach(city, "RIVER_GODDESS_HOLY_SITE_HOUSING_MODIFIER", housing, {{"Amount", "2"}});
    auto& growth = f.city.growth;
    check(growth.amenities.districts == 3 && growth.housing.district_adjustment == 2,
          "district owner and city district collection both edit growth");
    roster.district_destroyed.Emit(site);
    check(growth.amenities.districts == 1 && !growth.housing.district_adjustment, "collection removal preserves owner effect");
    auto wind = attach(city, "WIND_FARM_GENERATE_POWER", freePower,
                       {{"Amount", "2"}, {"SourceType", "FREE_POWER_SOURCE_WIND"}});
    auto laser = attach(city, "PROJECT_COMPLETION_TERRESTRIAL_LASER_REQUIRED_POWER", requiredPower, {{"Amount", "5"}});
    const auto& power = f.city.GetPower();
    check(power.GetMissingPower() == 3 * 256, "registered power supply and demand");
    system.ClearModifier(loyalty);
    check(identity.GetIdentityPerTurnFromModifiers() == 256, "retained product remains active");
    loyalty.reset();
    dark->Deactivate();
    water->Deactivate();
    holy->Deactivate();
    homes->Deactivate();
    wind->Deactivate();
    laser->Deactivate();
    check(!identity.GetIdentityPerTurnFromModifiers() && !identity.GetExtraIdentityPerTurnPerCitizen() &&
          !growth.amenities.districts && !growth.housing.district_adjustment &&
          !power.GetRequiredPower() && !power.GetFreePower() && !f.gameplay.calls && !f.map_rng.calls,
          "registered products reverse all changes without RNG");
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
        registeredCityEffects();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2472790 AdjustCityEntertainmentFromWonderAdjacentNextToLake::AdjustCityEntertainmentFromWonderAdjacentNextToLake

// XP2 test 0x24742a0 AdjustCityHappinessYield::AdjustCityHappinessYield

// XP2 test 0x25ec520 AdjustCityPopulationCreateUnit::AdjustCityPopulationCreateUnit

// XP2 test 0x257e310 AdjustCitySettlerConsumePop::AdjustCitySettlerConsumePop

// XP2 test 0x2609200 AdjustPopulationAfterConquest::AdjustPopulationAfterConquest

// XP2 test 0x24a8420 AdjustPopulationFromPlot::AdjustPopulationFromPlot

// XP2 test 0x260a780 AdjustReligionAmenitiesForMinimumFollowers::AdjustReligionAmenitiesForMinimumFollowers
