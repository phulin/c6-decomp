#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/CInstance.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include <memory>
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

#include <iostream>
#include <type_traits>
#include <stdexcept>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {

using namespace Simulation;
using namespace Simulation::FoundCity;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture {
    Simulation::Map::LiveCityMap map{10, 8, true, false};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields rules{map, defs};
    GameCore::Player::Religion owner{3};
    GameCore::City::Instance city{{3, 0x12340005}, owner};
    std::array<ZoningDefinition, 2> zones{};
    GameCore::Player::Districts player{zones, {0, 0}};
    GameCore::City::Districts roster{player, rules, {}};
    PlotYield::DistrictState center{0}, other{1};
    DistrictWork first{center, 12}, second{other, 32};

    Fixture() {
        city.yields.emplace(CityYields{city.city, city.citizens, city.queue, rules, city.plot_state});
        city.per_unit.resize(6);
        city.per_building.resize(6);
        roster.districts = {&second, &first};
    }
};

void ownership() {
    static_assert(std::is_abstract_v<GameCore::City::IInstance>);
    static_assert(std::is_abstract_v<GameCore::City::CInstance>);
    struct Concrete final : GameCore::City::CInstance {
        bool& released;
        explicit Concrete(bool& flag) : released(flag) {}
        ~Concrete() override { released = true; }
        bool IsKindOf(unsigned) const override { return true; }
        bool IsFinalKindOf(unsigned) const override { return true; }
    };
    bool released = false;
    std::unique_ptr<GameCore::City::IInstance> base = std::make_unique<Concrete>(released);
    base.reset();
    check(released, "derived teardown through the native city interface");

    Fixture from, to;
    auto& source = from.city;
    auto& target = to.city;
    auto dirty = [](const auto& city) {
        std::vector<std::string_view> changed;
        for (const auto& entry : city.archive.variables)
            if (entry.dirty) changed.push_back(entry.name);
        return changed;
    };
    for (auto& entry : target.archive.variables) entry.dirty = false;
    source.queue.effects.districts = &from.roster;
    target.queue.effects.districts = &to.roster;
    source.districts.ids = {42, 21};
    target.districts.ids = {3};
    from.roster.extra_districts = -2;
    const auto* ids = source.districts.ids.data();
    auto& districts = target.EditDistricts();
    check(&(districts = std::move(source.districts)) == &districts &&
          districts.parent == &source && source.districts.parent == &source &&
          districts.ids.data() == ids && districts.ids.back() == 21 && source.districts.ids.empty() &&
          districts.production == &to.roster && to.roster.extra_districts == -2 &&
          from.roster.extra_districts == -2, "move city IDs, retain borrowed roster bindings");
    districts = std::move(districts);
    check(districts.ids.data() == ids, "district self-move retains the allocation");

    GameCore::City::Instance detached({3, 10}, from.owner);
    detached.EditDistricts() = std::move(districts);
    check(!detached.districts.production && detached.districts.GetExtraDistricts() == -2 &&
          detached.districts.ids.data() == ids, "district bonus survives a detached destination");
    districts = std::move(detached.districts);
    check(districts.ids.data() == ids && to.roster.extra_districts == -2,
          "reattach moved district payload to the destination roster");

    detached.districts.ids = {0x20003, UINT32_MAX};
    detached.districts.parent = nullptr;
    detached.districts.DestroyAll();
    check(detached.districts.ids.size() == 2, "no district removal without a parent");
    detached.districts.parent = &detached;
    detached.districts.DestroyAll();
    check(detached.districts.ids.empty(), "unresolved district IDs drop without a placement binding");

    auto& r = source.resources;
    r.harvest_bonus = 14;
    r.extra = -3;
    r.diversity_bonus = 6;
    r.ChangeExtraAmenityModifier(4);
    r.terrain_modifiers = {7, -5};
    r.specific_modifiers = {22};
    r.by_count = {{1, 4}, 13};
    r.by_type = {{2, 9}, -8};
    r.area.emplace(GrowthPlots{source, from.rules, {}});
    auto& copy = target.EditResources();
    check(&(copy = r) == &copy && copy.parent == &source && &copy.city == &target.key &&
          &copy.rates == &target.yields && &copy.area->city == &source &&
          copy.harvest_bonus == 14 && copy.extra == -3 && copy.diversity_bonus == 6 &&
          copy.terrain_modifiers[1] == -5 && copy.specific_modifiers[0] == 22 &&
          copy.by_count.values[1] == 4 && copy.by_type.values[1] == 9 &&
          copy.by_count.fallback == 13 && copy.by_type.fallback == -8, "copy resource payload");
    copy = copy;
    copy.ChangeExtraAmenityModifier(2);
    r.by_count.values.clear();
    r.terrain_modifiers.clear();
    check(target.growth.amenities.extra_per_local_luxury == 6 && r.extra_amenity == 4 &&
          copy.by_count.values.size() == 2 && copy.terrain_modifiers.size() == 2 && copy.area,
          "independent resource storage after assignment");

    BuildingProduction a{}, b{};
    Relics::Buildings works{source.identity, source.buildings}, dest{target.identity, target.buildings};
    a.great_works = &works;
    b.great_works = &dest;
    source.queue.effects.buildings = &a;
    target.queue.effects.buildings = &b;
    source.buildings.entries = {{3, 9, true, 4}, {-1, -1, false, -2}};
    source.buildings.names = {{0, {"tower", {}}}};
    works.works = {{0, {{1, 33}}}};
    works.extra = {{0, 2, 1}};
    target.yields->modifiers.resize(1);
    auto& buildings = target.EditBuildings();
    check(&(buildings = source.buildings) == &buildings && buildings.parent == &source &&
          buildings.entries.size() == 2 && buildings.entries[0].location == 3 &&
          buildings.entries[0].era_created == 9 && buildings.entries[0].pillaged &&
          buildings.entries[1].units_supported == -2 && target.yields->modifiers.empty(),
          "reset destination yields and copy per-building fields");
    works.works.clear();
    works.extra.clear();
    source.buildings.names.clear();
    check(dest.works[0].slots[0].work == 33 && dest.extra[0].slot == 2 &&
          buildings.names[0].text.key == "tower", "copy works, extra slots and name overrides");
    check(dirty(target) == std::vector<std::string_view>{"m_kDistricts", "m_kBuildings", "m_kResources"},
          "only edited components enter the city delta");

    GameCore::City::Buildings snapshot = buildings;
    dest.works.clear();
    target.yields->features.resize(1);
    buildings = snapshot;
    check(dest.works[0].slots[0].work == 33 && target.yields->features.empty() &&
          snapshot.archive_owner == nullptr && buildings.archive_owner == &target,
          "detached building snapshot restores the original archive without a production lookup");
    std::array<UnitBuildingPrerequisite, 1> prerequisites{{{0, 65539}}};
    buildings.Initialize(target, 1, prerequisites);
    buildings.entries[0] = {1, 7, true, 11};
    dest.works = {{0, {{7, 2}}}};
    dest.extra = {{0, 5, 2}};
    buildings.names = {{0, {"Tower", {}}}};
    buildings = buildings;
    check(!buildings.HasBuilding(0) && buildings.GetNumUnitsSupported(0) == 3 &&
          dest.works.empty() && dest.extra[0].count == 2 && buildings.names.empty(),
          "self-assignment resets before copying and keeps extra grants");
    auto empty = GameCore::City::Buildings::Construct();
    buildings = empty;
    check(!buildings.parent && buildings.entries.empty() && dest.extra.empty(),
          "zero definitions still replace extra grants and clear the parent");

    int disconnected = 0;
    auto city = std::make_unique<GameCore::City::Instance>(WorkerCityID{3, 8}, from.owner);
    for (auto& callback : city->subscriptions) callback = [&] { ++disconnected; };
    city.reset();
    check(disconnected == 3, "deleting a city disconnects each subscription once");
}

void test_components() {
    Fixture f;
    auto& city = f.city;
    const auto& queue = city.GetBuildQueue();
    const auto& districts = city.GetDistricts();
    const auto& growth = city.GetGrowth();
    const auto& resources = city.GetResources();
    check(&queue == &city.turn.queue && &city.GetBuildings() == city.plot_state.buildings &&
          &growth == &city.turn.city.growth && &city.GetCitizens() == &city.turn.citizens &&
          &city.GetPower() == &city.turn.power && &city.GetCulture() == &city.turn.culture &&
          &city.GetCombat() == &city.turn.combat, "turn, placement and production share component storage");
    check(&city.GetCulturalIdentity() == &city.identity && &city.GetReligion() == &city.faith &&
          city.GetReligion().parent == &city.view && !city.IsCapital(), "identity and religion parents");
    check(&city.GetGold() == &city.gold && city.GetGold().record == &city &&
          &city.GetTrade().GetCity() == &city && city.GetTrade().key == city.key, "local gold and trade");
    check(&districts == &city.districts && !districts.production && !city.GetDistrict() &&
          &resources == &city.resources && &resources.city == &city.key,
          "unbound district roster and parent resource key");
    city.queue.effects.districts = &f.roster;
    city.identity.location = f.map.GetPlotXY(12);
    city.plot_state.districts.push_back(&f.center);
    city.city.growth.food_q8 = 257;
    city.queue.overflow_q8 = 41;
    city.identity.capital = true;
    city.yields->local_resources = {2, 1};
    check(city.IsCapital() && growth.food_q8 == 257 && queue.overflow_q8 == 41 &&
          resources.rates->local_resources[0] == 2 && city.plot_state.districts.front() == &f.center &&
          districts.production == &f.roster && city.GetDistrict() == &f.first,
          "references follow the live record after rebinding");
    f.roster.districts.pop_back();
    check(!city.GetDistrict(), "other district does not serve as city center");
}

void startup() {
    Fixture f;
    auto& city = f.city;
    auto& growth = city.EditGrowth();
    auto& turn = city.EditTurnManager();
    auto& power = city.turn.power;
    check(&growth == &city.GetGrowth() && &growth.GetCity() == &city &&
          turn.m_pCity == &city && &power.GetCity() == &city, "new city component parents");
    growth.food_q8 = -31;
    growth.last_starving = 22;
    city.turn.SetProjectProduction(true);
    growth.DoFoundCity();
    turn.DoFoundCity();
    check(growth.GetFood() == -31 && growth.last_starving == 22 && turn.m_pCity == &city &&
          turn.m_pCity->turn.GetProjectProduction(), "founding hooks leave existing state alone");

    GameCore::City::Instance next{{3, 0x20004}, f.owner};
    growth.Initialize(next);
    turn.Initialize(&next);
    check(&growth.GetCity() == &next && growth.GetFood() == -31 && growth.last_starving == 22 &&
          turn.m_pCity == &next && &turn.m_pCity->turn.queue == &next.queue, "rebind growth and turn");
    power.m_xFreePower.raw = 19;
    power.m_xRequiredPowerTotal.raw = 76;
    power.ever_powered = true;
    power.free_sources.emplace_back(19, 2, 1, PlotCoord{2, 4});
    power.generated_sources.emplace_back(1, 2, 3, city.key, PlotCoord{1, 1});
    power.temporary_sources.emplace_back(1, 2, city.key);
    power.sources.emplace_back(76, 0, -1);
    GameCore::City::Power snapshot;
    check(&(snapshot = power) == &snapshot && &snapshot.GetCity() == &city &&
          snapshot.GetRequiredPower() == 76 && snapshot.ever_powered &&
          snapshot.free_sources == power.free_sources && snapshot.generated_sources == power.generated_sources &&
          snapshot.temporary_sources == power.temporary_sources && snapshot.sources == power.sources,
          "copy assigns balances, parent and all four lists");
    power.Initialize(&next);
    check(&snapshot.GetCity() == &city && snapshot.free_sources.front().amount_q8 == 19 &&
          snapshot.generated_sources.front().fuel_q8 == 3 && snapshot.temporary_sources.front().amount_q8 == 1 &&
          snapshot.sources.front().amount_q8 == 76, "reinitializing the original preserves the owned copy");
    check(&power.GetCity() == &next && power.free_sources.empty() && power.generated_sources.empty() &&
          power.temporary_sources.empty() && power.sources.empty() && power.free_sources.capacity() >= 5 &&
          power.m_xFreePower.raw == 19 && power.m_xRequiredPowerTotal.raw == 76 && power.ever_powered,
          "power reinitialization clears lists but preserves scalar balances");
    const BuildingPower buildings[] = {{0, 2}};
    const ProjectPower projects[] = {{1, 3, true}};
    PowerRules rules{.buildings = buildings, .projects = projects};
    PowerContext context{city.buildings, city.queue, rules};
    next.buildings.entries = {{1}};
    next.queue.entries.push_back({{ProductionKind::project, 1}});
    power.RecalculatePower(context);
    check(power.GetRequiredPower() == 5 * 256 && power.IsFullyPoweredByActiveProject(context),
          "power reads the current parent's queue and buildings");
    next.buildings.entries.front().pillaged = true;
    next.queue.entries.clear();
    power.RecalculatePower(context);
    check(power.GetRequiredPower() == 0 && !power.IsFullyPoweredByActiveProject(context),
          "power sees the next change without rebinding");
}

void identifiers() {
    Fixture f;
    auto& city = f.city;
    const auto& location = city.GetLocation();
    check(!city.IsDelayedDeath(), "new city is live");
    city.queue.effects.delayed_death = true;
    check(city.IsDelayedDeath(), "queue and city observe one death flag");
    check(GameCore::City::Placement::GetLocation(nullptr) == PlotCoord::Default() &&
          GameCore::City::Placement::GetComponentID(nullptr) == ComponentID{PlayerTypes(-1), UINT32_MAX, ComponentID::CITY} &&
          GameCore::City::Placement::GetName(nullptr) == "Unknown City", "absent city sentinels");
    city.name = "River";
    city.identity.location = {3, 1};
    const auto copy = GameCore::City::Placement::GetLocation(&city);
    city.identity.location = PlotCoord::Default();
    check(copy == PlotCoord{3, 1} && GameCore::City::Placement::GetComponentID(&city) == city.GetComponentID() &&
          GameCore::City::Placement::GetName(&city) == "River", "manager copies city location and reads live identity");
    f.rules.plots[f.first.plot].owner = 7;
    f.first.id = 0x30004;
    check(GameCore::City::Placement::GetLocation(nullptr, f.map) == PlotCoord::Default() &&
          GameCore::City::Placement::GetComponentID(nullptr, f.rules) == ComponentID{PlayerTypes(-1), UINT32_MAX, ComponentID::DISTRICT} &&
          GameCore::City::Placement::GetLocation(&f.first, f.map) == f.map.GetPlotXY(12) &&
          GameCore::City::Placement::GetComponentID(&f.first, f.rules) == ComponentID{PlayerTypes(7), 0x30004, ComponentID::DISTRICT},
          "district sentinels and plot-derived owner");
    check(city.GetOwner() == 3 && city.GetID() == 0x12340005 &&
          city.GetComponentID() == ComponentID{PlayerTypes(3), 0x12340005, ComponentID::CITY} &&
          !city.GetPlot(f.map), "unplaced identity");
    city.SetComponentID(3, 0xfabcdef0);
    check(city.archive_id == 0xfabcdef000020003ULL && city.GetID() == 0xfabcdef0 &&
          city.plot_state.key == city.key && city.GetTrade().key == city.key,
          "full serial, city tag and owner enter archive bits");
    city.identity.location = city.view.location = {-1, 3};
    check(location == PlotCoord{-1, 3} && city.GetX() == -1 && city.GetY() == 3 &&
          city.GetPlot(f.map) == f.map.GetPlot(9, 3), "current coordinates passed to wrapping map");
    city.SetAiController(0xff00ff00u);
    check(city.controller_id == 0xff00ff00u && city.city_build_ai_id == Initialization::none,
          "controller ID is independent from city build component");
    const auto& props = city.GetDynamicProperties();
    city.EditDynamicProperties()[16].Set(-100);
    city.attributes[16].Set(88);
    city.attribute_arrays[16].Set(89);
    check(props.at(16).AsInt() == -100 && city.attributes.at(16).AsInt() == 88,
          "typed properties and attributes have separate storage");
    city.city.population = 9;
    city.Initialize({.original_owner = 4});
    check(!location.IsValid() && !city.view.location.IsValid() && city.attributes.empty() &&
          city.attribute_arrays.empty() && props.empty() && city.GetOwner() == 3 && city.city.population == 9,
          "base initialization clears both maps and invalidates location only");
}

void bindings() {
    Fixture f;
    const auto& city = f.city;
    check(!city.GetModifierObject(), "initially no modifier");
    auto object = std::make_shared<GameEffects::Objects::ModifierObject>(41);
    std::weak_ptr weak = object;
    city.SetModifierObject(std::move(object));
    auto retained = city.GetModifierObject();
    check(!object && retained->GetInstanceId() == 41 && weak.use_count() == 2, "shared getter");
    city.SetModifierObject(nullptr);
    check(!city.GetModifierObject() && weak.use_count() == 1, "retained after replacement");
    retained.reset();
    check(weak.expired(), "final release");
    std::string order;
    f.city.subscriptions = {[&] { order += '1'; }, [&] { order += '2'; }, [&] { order += '3'; }};
    f.city.UnsubscribeFromSignals(false);
    check(order.empty(), "without game keep handles");
    f.city.UnsubscribeFromSignals(true);
    f.city.UnsubscribeFromSignals(true);
    check(order == "123", "each live handle disconnected once in order");
}

void counters() {
    Fixture f;
    auto& city = f.city;
    city.growth.housing.housing_per_district = -3;
    check(city.GetHousingPerDistrict() == -3, "signed housing");
    city.ChangeEspionageDefenseBonus(INT32_MAX);
    city.ChangeEspionageDefenseBonus(1);
    check(city.GetEspionageDefenseBonus() == INT32_MIN, "espionage wraps at signed word");
    check(city.GetSettlerConsumePop(), "initial settler flag");
    city.SetSettlerConsumePop(false);
    check(!city.GetSettlerConsumePop(), "disable settler cost");
    city.population_unit_created = {1, 2, 3};
    PlayerUnitProduction player;
    UnitTraining units{{}, player, &city.city};
    units.population_unit_created = city.population_unit_created;
    city.ChangePopulationUnitCreated(-5, 1);
    check(units.GetPopulationUnitCreated(1) == -3 && city.population_unit_created[0] == 1,
          "delta before unit index and live training span");
    city.SetPreventBypassOuterDefenses();
    city.SetPreventBypassOuterDefenses();
    city.RemovePreventBypassOuterDefenses();
    city.RemovePreventMeleeAttackOuterDefenses();
    check(city.prevent_bypass == 1 && city.prevent_melee == -1, "independent counters without clamping");
    city.SetPreventMeleeAttackOuterDefenses();
    check(!city.prevent_melee && city.prevent_bypass == 1, "melee count restored");
}

void bonuses() {
    Fixture f;
    auto& city = f.city;
    auto& rates = *city.yields;
    city.ChangeBuildingProductionBonus(5);
    city.ChangeDistrictProductionBonus(7);
    city.ChangeUnitProductionBonus(4);
    city.ChangeUnitProductionBonus(-5);
    check(city.GetBuildingProductionBonus() == 5 && city.GetDistrictProductionBonus() == 7 &&
          city.GetUnitProductionBonus() == -1 &&
          rates.CalculateProductionSpecificYield(1, 0xd8a30267u).Value() == 5 * 256 &&
          rates.CalculateProductionSpecificYield(1, 0x080d3734u).Value() == 7 * 256 &&
          rates.CalculateProductionSpecificYield(1, 0x15d11e18u).Value() == -256,
          "whole bonuses feed the three production kinds");
    city.ChangeYieldPerBuildingComplete(GameCore::YieldTypes(4), 18);
    city.ChangeYieldPerBuildingComplete(GameCore::YieldTypes(7), 9);
    check(city.GetYieldPerBuildingComplete(GameCore::YieldTypes(4)) == 18 &&
          city.GetYieldPerBuildingComplete(GameCore::YieldTypes(-1)) == 9,
          "building completion percentage and index fallback");
    city.per_unit[1] = -13;
    city.per_unit_fallback = 2;
    check(city.GetYieldPerUnitComplete(GameCore::YieldTypes(1)) == -13 && city.GetYieldPerUnitComplete(GameCore::YieldTypes(-1)) == 2,
          "unit completion list independent from buildings");
    rates.district_count = 3;
    city.ChangeYieldPerDistrict(GameCore::YieldTypes(4), 2);
    check(rates.CalculateYieldFromDistricts(4).Value() == 6 * 256, "per-district whole yield");
    city.city.population = 4;
    city.ChangeExtraYieldPerPopulation(0, 129);
    city.ChangeExtraYieldPerPopulation(0, -1);
    city.ChangeExtraYieldPerPopulation(-1, 47);
    check(city.GetExtraYieldPerPopulation(0) == 128 && rates.GetYieldFromPopulation(0) == 512 &&
          city.GetExtraYieldPerPopulation(99) == 47, "Q8 population contribution and fallback");
    city.ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes(3), 2);
    city.ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes(-1), -8);
    check(city.GetYieldChangesBonusWithPowerModifier(3) == 2 &&
          city.GetYieldChangesBonusWithPowerModifier(6) == -8, "powered row bonus and distinct fallback");
    rates.effects[2].from_faith_percent = -50;
    check(city.GetYieldModifierFromFaithCity(2) == -50 && !city.GetYieldModifierFromFaithCity(-1),
          "faith modifier retains negative values");
    city.ChangeAllowIncomingRegionalStackingCount(1, 2);
    city.ChangeAllowIncomingRegionalStackingCount(1, -1);
    city.ChangeAllowIncomingRegionalStackingCount(-1, 9);
    city.ChangeAllowIncomingRegionalStackingCount(6, 7);
    city.ChangeAllowIncomingRegionalStackingCount(-2, 3);
    check(rates.IsAllowIncomingRegionalStacking(1) && rates.effects[1].regional_stacking == 1 &&
          city.fallback.regional_stacking == 3, "stacking rejects sentinel and upper bound only");
}

void city_yields() {
    Fixture f;
    auto& city = f.city;
    auto& rates = *city.yields;
    std::vector<Id> reported;
    city.yield_report = [&](Hash event, GameCore::Player::ComponentID id, Id yield) {
        check(event == 0xef1e2348 && id == city.GetComponentID(), "yield report target");
        reported.push_back(yield);
        check(rates.effects[2].follower_percent == 4 && (yield == 2 || rates.effects[0].change == 6),
              "report follows mutation");
    };
    city.ChangeFollowerYieldModifier(GameCore::YieldTypes(2), 4);
    city.ChangeYieldChange(GameCore::YieldTypes(0), 6);
    city.ChangeYieldChange(GameCore::YieldTypes(0), 0);
    check(reported == std::vector<Id>{2, 0, 0}, "zero delta still reports");
    rates.locked = true;
    rates.cache[0] = 15;
    reported.clear();
    city.yield_report = [&](Hash event, GameCore::Player::ComponentID id, Id yield) {
        check(event == 0xef1e2348 && id == city.GetComponentID(), "setter report target");
        reported.push_back(yield);
        if (yield == 0) check(city.GetYieldModifier(0) == 25, "modifier visible at report");
        if (yield == 1) check(rates.effects[1].change == -3, "signed replacement at report");
        if (yield == 2) check(rates.effects[2].follower_percent == -2, "follower replacement");
        if (yield == 3) check(rates.effects[3].per_title_percent_q8 == 321, "fractional title modifier");
    };
    city.SetYieldModifier(0, 25);
    city.SetFollowerYieldModifier(2, -2);
    city.SetYieldModifierPerGovernorTitle(3, 321);
    city.SetYieldChange(1, -3);
    city.SetYieldChange(1, -3);
    city.SetYieldModifier(-1, -8);
    check(city.GetYieldModifier(6) == -8 && city.GetYieldModifier(0) == 25 &&
          reported == std::vector<Id>{0, 2, 3, 1, 1, -1}, "fallback and repeated assignment both report");
    rates.established_governor_titles = 2;
    std::vector<Simulation::GameAttribute> result(9);
    city.GetCityYields(result);
    check(result.size() == 6 && result[0].base.Value() == 1536 && result[0].modifier.Value() == 6400 &&
          result[0].Value() == 1920 && result[5].Value() == 0 && rates.cache[0] == 15,
          "aggregate retains tracked components and bypasses cached yield");
    check(result[1].base.Value() == -768 && result[3].modifier.Value() == 642,
          "live yield calculation uses signed change and Q8 per title");
    rates.effects.clear();
    city.GetCityYields(result);
    check(result.empty(), "empty collection removes previous results");
}

void building_yields() {
    Fixture f;
    auto& city = f.city;
    auto& rates = *city.yields;
    city.queue.effects.districts = &f.roster;
    city.buildings.entries = {{12, 1}, {-1}, {32, 1, true}, {-1}};
    rates.buildings.resize(4);
    rates.game_era = 3;
    rates.buildings[0].changes = {{0, 2}};
    rates.buildings[0].per_era = {{0, 1}};
    rates.buildings[1].changes = {{1, 4}};
    rates.buildings[1].powered = {{1, 2}};
    rates.buildings[1].regional_range = 4;
    rates.buildings[1].prerequisite = &f.other;
    rates.regional_districts[32].extra = {{1, 3}};
    rates.modifiers = {{1, 1, 50}};
    city.ChangeYieldChangesBonusWithPowerModifier(GameCore::YieldTypes(1), 2);
    rates.buildings[2].changes = {{3, 5}};
    rates.buildings[3].valid = false;
    rates.buildings[3].changes = {{2, 55}};
    std::vector<BuildingYieldRow> rows{{77, {5}}};
    city.GetCityBuildingYields(rows);
    check(rows.size() == 2 && rows[0].building == 0 && rows[0].amounts_q8[0] == 4 * 256 &&
          rows[1].building == 2 && rows[1].amounts_q8 == std::vector<Id>(6),
          "owned list includes zeroed pillaged building and era changes");
    city.GetCityBuildingPotentialYields(rows, false);
    check(rows.size() == 4 && rows[0].amounts_q8[0] == 2 * 256 && rows[1].building == 1 &&
          rows[1].amounts_q8[1] == 9 * 256 && rows[2].amounts_q8[3] == 5 * 256 &&
          rows[3].building == 3 && rows[3].amounts_q8 == std::vector<Id>(6),
          "potential includes absent and pillaged, skips era and preserves invalid row");
    city.GetCityBuildingPotentialYields(rows, true);
    check(rows[1].amounts_q8[1] == 15 * 256 && !rates.fully_powered,
          "explicit power and bonus before modifiers, then regional extra");
    f.roster.districts.clear();
    city.GetCityBuildingPotentialYields(rows, true);
    check(rows[1].amounts_q8[1] == 12 * 256, "no extra without the prerequisite district");
    rates.buildings.clear();
    city.GetCityBuildingYields(rows);
    check(rows.empty(), "empty catalog");
}

} // namespace

int main() {
    try {
        ownership();
        test_components();
        startup();
        identifiers();
        bindings();
        counters();
        bonuses();
        city_yields();
        building_yields();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
