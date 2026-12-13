#include "c6/yield_effects.hpp"
#include "c6/found_city_effects.hpp"

#include <array>
#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::yield_effects;
namespace py = c6::plot_yield;
constexpr py::YieldTypes types{0, 1, 2, 3, 4, 5};
constexpr auto food = types.food, production = types.production, gold = types.gold;
constexpr auto science = types.science, faith = types.faith;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture {
    Map map{10, 8, true, false};
    py::Definitions defs{types};
    py::Rules rules{map, defs};
    py::Player player;
    religion::PlayerReligion owner{0};
    Record city{{0, 9}, owner};

    Fixture() {
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        city.plot_state.center = 22;
        city.city.population = 3;
        city.yields.emplace(CityYields{city.city, city.citizens, city.queue, rules, city.plot_state});
        city.per_terrain_class.resize(6);
        city.buildings.entries.resize(4);
        city.yields->buildings.resize(4);
    }
};

void changes() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    std::vector<Id> events, values;
    c.yield_report = [&](auto event, auto target, Id type) {
        check(event == 0xef1e2348 && target == c.GetComponentID(), "yield event target");
        events.push_back(type);
        values.push_back(type == -1 ? c.fallback.change : y.effects.at(type).change);
    };
    AdjustCityYieldChange selected;
    check(selected.Initialize(std::array{food, food, -1, gold}, std::array{767, -1, 256})
          && selected.amounts == std::vector<Id>{2, -1, 1}, "city amounts floor independently");
    check(selected.Apply(c) && y.GetYield(food) == 256 && y.GetYield(gold) == 0
          && events == std::vector<Id>{food, food, -1} && values == std::vector<Id>{2, 1, 1},
          "ordered writes, fallback and unmatched yield");
    check(selected.Remove(c) && values == std::vector<Id>{2, 1, 1, -1, 0, 0},
          "removal follows forward order");
    check(selected.Initialize(std::array{gold}, std::array{0, 256}) && selected.Apply(c)
          && selected.Remove(c) && events.size() == 8 && events.back() == gold,
          "zero reports and excess amounts are ignored");
    check(selected.Initialize({}, {}) && selected.yields.empty() && selected.amounts.empty()
          && selected.Apply(c) && selected.Remove(c) && events.size() == 8,
          "reinitialization clears both ranges and accepts empty arguments");

    AdjustCityAllYieldsChange all;
    events.clear();
    check(all.Initialize({.amount_q8 = -257}) && all.amount == -2 && all.Apply(c)
          && events == std::vector<Id>{0, 1, 2, 3, 4, 5} && y.GetYield(food) == -512,
          "all yield definitions in order");
    events.clear();
    check(all.Remove(c) && events == std::vector<Id>{0, 1, 2, 3, 4, 5}
          && y.GetYield(food) == 0 && y.effects[faith].change == 0, "all yields removed");
    events.clear();
    const std::array indices{gold, -1, production, gold};
    check(all.Apply(c, indices) && y.GetYield(gold) == -1024 && all.Remove(c, indices)
          && events == std::vector<Id>{gold, production, gold, gold, production, gold},
          "skip invalid indices and retain repeated collection entries");
    f.defs.yields.clear();
    events.clear();
    check(all.Apply(c) && all.Remove(c) && events.empty(), "empty definition collection");

    using found_city::AdjustPlotYield;
    check(AdjustPlotYield::WholeAmount(-257) == -2 && AdjustPlotYield::WholeAmount(511) == 1
          && AdjustPlotYield::YieldIndex(0xffffffffu) == -1 && AdjustPlotYield::YieldIndex(4) == 4,
          "plot transforms preserve the yield bits and floor signed amounts");
}

void city_bonuses() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    AdjustCityYieldPerDistrict districts;
    y.district_count = 3;
    check(districts.Initialize({production, 767}) && districts.Apply(c)
          && y.GetYield(production) == 6 * 256, "whole amount per district");
    check(districts.Remove(c) && !y.GetYield(production) && districts.Initialize({-1, 256})
          && districts.Apply(c) && c.fallback.per_district == 1 && districts.Remove(c)
          && !c.fallback.per_district, "district yield and fallback reversed");

    AdjustCityYieldPerPopulation population;
    check(population.Initialize({production, -65}) && population.Apply(c)
          && y.GetYield(production) == -195 && population.Remove(c)
          && !c.GetExtraYieldPerPopulation(production), "fractional population bonus");
    check(population.Initialize({food, 0x1000001}) && population.Apply(c)
          && c.GetExtraYieldPerPopulation(food) == 0x1000000 && population.Remove(c)
          && !c.GetExtraYieldPerPopulation(food), "population amount passes through single precision");
    check(population.Initialize({food, std::numeric_limits<Id>::max()}) && population.Apply(c)
          && c.GetExtraYieldPerPopulation(food) == std::numeric_limits<Id>::min()
          && population.Remove(c) && !c.GetExtraYieldPerPopulation(food), "signed Q8 wraps");

    AdjustCityYieldModifierFromFaith offset;
    c.ChangeYieldModifierFromFaithCity(-1, -7);
    check(c.GetYieldModifierFromFaithCity(9) == -7, "faith percentage fallback");
    y.effects[faith].change = 4;
    check(offset.Initialize({food, 25 * 256 + 1}) && offset.Apply(c) && y.GetYield(food) == 256
          && offset.Remove(c) && !y.GetYield(food), "city income from final faith");

    AdjustFollowerYieldModifier followers;
    c.faith.majority = 1;
    c.faith.entries = {{1, 2}, {2, 1}};
    y.religion = &c.faith;
    std::vector<Id> reports;
    c.yield_report = [&](auto, auto, Id type) { reports.push_back(y.effects.at(type).follower_percent); };
    check(followers.Initialize({gold, 511}) && followers.Apply(c)
          && y.CalculateYield(gold).modifier.Value() == 512 && followers.Remove(c)
          && !y.CalculateYield(gold).modifier.Value() && reports == std::vector<Id>{1, 0},
          "majority followers and reports after each mutation");
}

void terrain_bonuses() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    c.plot_state.plots = {22, 23};
    y.working_cities = {{22, 9}, {23, 9}};
    f.rules.plots[22].terrain = f.rules.plots[23].terrain = 5;
    AdjustCityYieldPerTerrainType bonus;
    check(bonus.Initialize({.yield = food, .amount_q8 = 128, .terrain = 5})
          && bonus.Apply(c) && bonus.Apply(c) && y.CalculateYieldPerTerrainType(food) == 2,
          "fractional terrain rows stack");
    y.AddYieldPerTerrainType(5, food, 129);
    y.AddYieldPerTerrainType(5, gold, 128);
    y.AddYieldPerTerrainType(4, food, 128);
    const auto first = y.terrain_yields[0];
    check(first.Matches(y.terrain_yields[1]) && !first.Matches(y.terrain_yields[2])
          && !first.Matches(y.terrain_yields[3]) && !first.Matches(y.terrain_yields[4]),
          "terrain predicate includes raw Q8 amount");
    check(bonus.Remove(c) && y.terrain_yields.size() == 3 && y.terrain_yields[0].amount_q8 == 129
          && y.CalculateYieldPerTerrainType(food) == 1, "remove every exact match in stable order");
    y.RemoveYieldPerTerrainType(5, gold, 128);
    check(y.terrain_yields.size() == 2 && y.terrain_yields[1].terrain == 4, "direct terrain removal");

    AdjustCityYieldPerTerrainClassCities classes;
    c.ChangeYieldPerTerrainClassCities(6, 7);
    check(classes.Initialize({food, -1}) && classes.Apply(c) && c.per_terrain_class[food] == -1
          && c.per_terrain_class_fallback == 7 && classes.Remove(c) && !c.per_terrain_class[food],
          "terrain class counter independent of improvement rows");
}

void resources() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    y.resources = &c.resources;
    y.local_resources = {2, 0, 1};
    c.resources.by_count.values.resize(6);
    c.resources.by_type.values.resize(6);
    c.resources.ChangeResourceYieldByCount(-1, 3);
    c.resources.ChangeYieldByNumberOfResources(8, 5);
    check(c.resources.GetResourceYieldByCount(7) == 3 && c.resources.GetYieldByNumberOfResources(-1) == 5,
          "resource lists have separate fallback slots");
    AdjustResourceYieldByCount count;
    AdjustYieldByNumberOfResources kinds;
    check(count.Initialize({gold, 511}) && count.Apply(c) && y.GetYield(gold) == 5 * 256,
          "count bonus weights repeated resources");
    check(kinds.Initialize({gold, 512}) && kinds.Apply(c) && y.GetYield(gold) == 9 * 256,
          "number bonus counts distinct resources");
    check(count.Remove(c) && y.GetYield(gold) == 4 * 256 && kinds.Remove(c) && !y.GetYield(gold),
          "independent resource removals");
}

void buildings() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    std::array<BuildingDefinition, 4> definitions{};
    definitions[0].rules.prerequisite_district = 3;
    definitions[1].rules.prerequisite_district = 4;
    definitions[2].rules.prerequisite_district = 3;
    PlayerBuildingProduction owner{{1, 1, -1, 3}};
    BuildingProduction production_rules{definitions};
    production_rules.player = &owner;
    c.queue.effects.buildings = &production_rules;
    c.buildings.entries[1] = {22, 0, false};
    y.buildings[1].changes = {{production, 2}};
    y.buildings[1].replaces = {0};

    AdjustBuildingYieldModifier percent;
    check(!percent.Initialize({.building = 1}) && !percent.Initialize({.yield = production})
          && percent.Initialize({production, 50 * 256 + 12, 0}) && percent.Apply(c)
          && y.GetYield(production) == 3 * 256, "require both indices and use generic building");
    AdjustBuildingYieldChange flat;
    check(flat.Initialize({production, 767, 0}) && flat.Apply(c) && flat.building == 1
          && y.GetYield(production) == 6 * 256, "owner replacement before local adjustment");
    AdjustBuildingYieldChange envoy;
    check(envoy.Initialize({.yield = production, .amount_q8 = 2 * 256, .building = 0,
                            .city_states_only = true}) && envoy.Apply(c) && envoy.building == 1
          && y.GetYield(production) == 8 * 256, "city-state component after percentage");
    check(envoy.Remove(c) && y.city_states.empty() && flat.Remove(c) && y.adjustments.empty()
          && percent.Remove(c) && y.modifiers.empty() && y.GetYield(production) == 2 * 256,
          "separate components reversed");
    check(flat.Initialize({production, 256, 2}) && flat.Apply(c) && flat.building == -1
          && flat.Remove(c) && y.adjustments.empty(), "unavailable replacement is a successful no-op");
    check(flat.Initialize({production, 256, 0}) && flat.Apply(c), "resolve once on apply");
    owner.build_buildings[1] = 3;
    check(flat.Remove(c) && flat.building == 3 && y.GetYieldChange(1, production) == 1
          && y.GetYieldChange(3, production) == -1, "remove resolves the retained type again");

    AdjustBuildingYieldModifiersForDistrict group;
    check(!group.Initialize({.district = 3}) && !group.Initialize({.yield = food})
          && group.Initialize({.yield = food, .amount_q8 = -257, .district = 3}) && group.Apply(c)
          && y.modifiers.size() == 2 && y.modifiers[0].building == 0 && y.modifiers[1].building == 2
          && y.modifiers[1].amount == -2, "visit matching prerequisites including unowned definitions");
    check(group.Remove(c) && y.modifiers.empty(), "group removal rechecks definition prerequisites");
    const std::array indices{-1, 0, 3, 2};
    check(group.Apply(c, indices) && y.modifiers.size() == 1 && y.modifiers.front().building == 3
          && group.Remove(c, indices) && y.modifiers.empty(), "skip unresolved building indices");
}

void building_bonuses() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    c.buildings.entries[0] = {22, 0, false};
    y.buildings[0].wonder = true;
    y.buildings[0].powered = {{gold, 1}, {gold, 2}};
    AdjustWonderYieldChange wonder;
    check(wonder.Initialize({gold, 511}) && wonder.Apply(c) && y.GetYield(gold) == 256
          && wonder.Remove(c) && !y.GetYield(gold) && y.wonder_changes.size() == 1,
          "wonder amount returns to zero and keeps its row");

    AdjustCityYieldFromPoweredBuilding powered;
    check(powered.Initialize({gold, 512}) && powered.Apply(c) && !y.GetYield(gold),
          "unpowered rows contribute nothing");
    y.fully_powered = true;
    check(y.GetYield(gold) == 7 * 256 && powered.Remove(c) && y.GetYield(gold) == 3 * 256,
          "powered bonus paid for each row");

    CityAdjustBuildingFeatureYieldChange feature;
    f.rules.plots[22].feature = 1;
    y.ChangeYieldChangeFromFeature(-1, food, 4);
    y.ChangeYieldChangeFromFeature(1, -1, 4);
    y.ChangeYieldChangeFromFeature(1, food, 0);
    check(y.features.size() == 1 && !y.features[0].amount, "feature append requires both references");
    check(feature.Initialize({.yield = food, .amount_q8 = 513, .feature = 1})
          && feature.Apply(c) && y.GetYield(food) == 512 && feature.Remove(c)
          && y.GetYield(food) == 512 && y.features.size() == 2,
          "negative feature delta discards the temporary copy");
    check(feature.Initialize({.yield = food, .amount_q8 = -1, .feature = 1})
          && feature.Apply(c) && y.features.size() == 2 && feature.Remove(c)
          && y.GetYield(food) == 768, "removing a negative modifier appends a positive row");
}

void districts() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    py::DistrictState state{0, true};
    DistrictYields rates{f.rules, state, *f.map.GetPlot(22)};
    DistrictWork work{state, 22};
    state.instance = &work;
    work.yields = &rates;
    c.plot_state.districts.push_back(&state);
    AdjustDistrictBaseYieldChange base;
    AdjustDistrictYieldChange flat;
    AdjustDistrictYieldModifier percent;
    AdjustDistrictYieldBasedOnAdjacencyBonus mirror;
    check(base.Initialize({production, 4 * 256 + 1}) && base.Apply(rates)
          && flat.Initialize({production, -1}) && flat.Apply(rates)
          && percent.Initialize({production, 50 * 256}) && percent.Apply(rates)
          && y.GetYield(production) == 5 * 256, "percentage excludes ordinary district changes");
    check(mirror.Initialize({.yield_to_mirror = production, .yield_to_grant = gold})
          && mirror.Apply(rates) && mirror.Apply(rates) && rates.mirrors[0].count == 2
          && y.GetYield(gold) == 6 * 256, "mirror grants only the modified adjacency once");
    state.pillaged = true;
    check(!y.GetYield(production) && !y.GetYield(gold), "pillage suppresses both district paths");
    state.pillaged = false;
    check(mirror.Remove(rates) && y.GetYield(gold) == 6 * 256 && mirror.Remove(rates)
          && !y.GetYield(gold) && percent.Remove(rates) && y.GetYield(production) == 3 * 256
          && base.Remove(rates) && y.GetYield(production) == -256
          && flat.Remove(rates) && !y.GetYield(production), "independent reversals");
    check(base.Initialize({-1, 256}) && base.Apply(rates) && rates.GetBaseYieldChange(7) == 1
          && base.Remove(rates) && !rates.GetBaseYieldChange(-1), "missing district yield uses fallback");
}

void regional() {
    Fixture f;
    auto& c = f.city;
    auto& y = *c.yields;
    c.buildings.entries[0] = {22, 0, false};
    y.buildings[0].regional_range = 2;
    y.buildings[0].changes = {{production, 2}};
    CityBuildings other{{{23, 0, false}}};
    f.rules.cities = {{{0, 10}, 23, &other}};
    y.other_power[10] = false;
    py::DistrictState state{0, true};
    DistrictWork source{state, 23};
    source.regional_yields.resize(6);
    state.instance = &source;
    f.rules.plots[23].district = &state;
    AdjustDistrictExtraRegionalYield extra;
    AdjustCityAllowedIncomingRegionalStacking stack;
    check(extra.Initialize({production, 511}) && extra.Apply(source)
          && y.GetYield(production) == 3 * 256, "incoming regional bonus uses source district");
    check(stack.Initialize({production, 0}) && stack.Apply(c) && stack.Apply(c)
          && y.GetYield(production) == 5 * 256 && stack.Remove(c) && y.IsAllowIncomingRegionalStacking(production)
          && stack.Remove(c) && y.GetYield(production) == 3 * 256, "counted stacking on receiving city");
    check(extra.Remove(source) && y.GetYield(production) == 2 * 256
          && extra.Initialize({-1, 512}) && extra.Apply(source) && extra.Remove(source)
          && !source.GetExtraRegionalYield(-1), "regional removal and ignored invalid yield");
}

void appeal_bonus() {
    Fixture f;
    auto& r = f.rules;
    f.defs.districts.resize(1);
    r.players.slots[0] = {0, &f.player};
    r.cities.push_back(f.city.plot_state);
    auto& city = r.cities.front();
    auto& plot = r.plots[22];
    plot.owner = 0;
    plot.city_id = city.key.id;
    plot.SetAppeal(3);
    AdjustDistrictYieldBasedOnAppeal bonus;
    check(bonus.Initialize({.yield = science, .district = 0, .required_appeal_q8 = 3 * 256 + 1,
                            .tiles_required_q8 = 513, .yield_change_q8 = 5 * 256})
          && bonus.Apply(city) && r.GetDistrictYieldFrom(0, science, f.map.GetPlot(22)) == 2,
          "appeal threshold inclusive and divisor applied");
    plot.SetAppeal(2);
    check(!r.GetDistrictYieldFrom(0, science, f.map.GetPlot(22)), "low appeal skips the grant");
    city.AddDynamicAdjacencyBonus(0, -1, -1, false, 3, false, science, 1, 10);
    check(bonus.Remove(city) && city.dynamic_adjacency.empty(), "removal ignores divisor and amount");
    check(bonus.Initialize({.district = 0, .required_appeal_q8 = -1}) && bonus.Apply(city)
          && bonus.Remove(city) && bonus.Initialize({}) && bonus.tiles == 1 && bonus.Apply(city)
          && bonus.Remove(city) && city.dynamic_adjacency.empty(), "negative threshold or missing district");
}
} // namespace

int main() {
    try {
        changes();
        city_bonuses();
        terrain_bonuses();
        resources();
        buildings();
        building_bonuses();
        districts();
        regional();
        appeal_bonus();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldChange
// XP2 test 0x2435930
void test_0x2435930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435930";
}
// XP2 test 0x2575c70
void test_0x2575c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2575c70";
}
// XP2 test 0x23a2010
void test_0x23a2010() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2010";
}
// XP2 test 0x23a2020
void test_0x23a2020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifier
// XP2 test 0x24310e0
void test_0x24310e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24310e0";
}
// XP2 test 0x246f6e0
void test_0x246f6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x246f6e0";
}
// XP2 test 0x2345690
void test_0x2345690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2345690";
}
// XP2 test 0x23456a0
void test_0x23456a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23456a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingYieldModifiersForDistrict
// XP2 test 0x2435950
void test_0x2435950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435950";
}
// XP2 test 0x25761d0
void test_0x25761d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25761d0";
}
// XP2 test 0x23a2230
void test_0x23a2230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2230";
}
// XP2 test 0x23a2240
void test_0x23a2240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2240";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllYieldsChange
// XP2 test 0x2435990
void test_0x2435990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435990";
}
// XP2 test 0x2576c90
void test_0x2576c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2576c90";
}
// XP2 test 0x23a25a0
void test_0x23a25a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a25a0";
}
// XP2 test 0x23a25b0
void test_0x23a25b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a25b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllowedIncomingRegionalStacking
// XP2 test 0x24359d0
void test_0x24359d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24359d0";
}
// XP2 test 0x2577750
void test_0x2577750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2577750";
}
// XP2 test 0x23a2810
void test_0x23a2810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2810";
}
// XP2 test 0x23a2820
void test_0x23a2820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldChange
// XP2 test 0x2431640
void test_0x2431640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431640";
}
// XP2 test 0x2431670
void test_0x2431670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431670";
}
// XP2 test 0x247d130
void test_0x247d130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x247d130";
}
// XP2 test 0x2348db0
void test_0x2348db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2348db0";
}
// XP2 test 0x2348dc0
void test_0x2348dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2348dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldFromPoweredBuilding
// XP2 test 0x2437790
void test_0x2437790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437790";
}
// XP2 test 0x25ee520
void test_0x25ee520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ee520";
}
// XP2 test 0x23cf5d0
void test_0x23cf5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf5d0";
}
// XP2 test 0x23cf5e0
void test_0x23cf5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf5e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldModifierFromFaith
// XP2 test 0x2431700
void test_0x2431700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431700";
}
// XP2 test 0x247e230
void test_0x247e230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x247e230";
}
// XP2 test 0x2349470
void test_0x2349470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2349470";
}
// XP2 test 0x2349480
void test_0x2349480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2349480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerDistrict
// XP2 test 0x2431720
void test_0x2431720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431720";
}
// XP2 test 0x247e790
void test_0x247e790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x247e790";
}
// XP2 test 0x2349590
void test_0x2349590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2349590";
}
// XP2 test 0x23495a0
void test_0x23495a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23495a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerPopulation
// XP2 test 0x2435cd0
void test_0x2435cd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435cd0";
}
// XP2 test 0x257f8d0
void test_0x257f8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x257f8d0";
}
// XP2 test 0x23a4030
void test_0x23a4030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4030";
}
// XP2 test 0x23a4040
void test_0x23a4040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4040";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainClassCities
// XP2 test 0x24377d0
void test_0x24377d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24377d0";
}
// XP2 test 0x25eefe0
void test_0x25eefe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25eefe0";
}
// XP2 test 0x23cf810
void test_0x23cf810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf810";
}
// XP2 test 0x23cf820
void test_0x23cf820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainType
// XP2 test 0x2431760
void test_0x2431760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431760";
}
// XP2 test 0x247f2d0
void test_0x247f2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x247f2d0";
}
// XP2 test 0x2349840
void test_0x2349840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2349840";
}
// XP2 test 0x2349850
void test_0x2349850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2349850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictBaseYieldChange
// XP2 test 0x24318a0
void test_0x24318a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24318a0";
}
// XP2 test 0x2481910
void test_0x2481910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2481910";
}
// XP2 test 0x234a2a0
void test_0x234a2a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a2a0";
}
// XP2 test 0x234a2b0
void test_0x234a2b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a2b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictExtraRegionalYield
// XP2 test 0x2431920
void test_0x2431920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431920";
}
// XP2 test 0x2482e90
void test_0x2482e90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2482e90";
}
// XP2 test 0x234a660
void test_0x234a660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a660";
}
// XP2 test 0x234a670
void test_0x234a670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234a670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAdjacencyBonus
// XP2 test 0x2431a00
void test_0x2431a00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431a00";
}
// XP2 test 0x2485430
void test_0x2485430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2485430";
}
// XP2 test 0x234aeb0
void test_0x234aeb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234aeb0";
}
// XP2 test 0x234aec0
void test_0x234aec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234aec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldBasedOnAppeal
// XP2 test 0x2435e00
void test_0x2435e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435e00";
}
// XP2 test 0x2435e30
void test_0x2435e30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435e30";
}
// XP2 test 0x2582490
void test_0x2582490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2582490";
}
// XP2 test 0x23a4c20
void test_0x23a4c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4c20";
}
// XP2 test 0x23a4c30
void test_0x23a4c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a4c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldChange
// XP2 test 0x2431a20
void test_0x2431a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431a20";
}
// XP2 test 0x2485990
void test_0x2485990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2485990";
}
// XP2 test 0x234afc0
void test_0x234afc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234afc0";
}
// XP2 test 0x234afd0
void test_0x234afd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234afd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictYieldModifier
// XP2 test 0x2431a40
void test_0x2431a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431a40";
}
// XP2 test 0x2485ef0
void test_0x2485ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2485ef0";
}
// XP2 test 0x234b0e0
void test_0x234b0e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b0e0";
}
// XP2 test 0x234b0f0
void test_0x234b0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234b0f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFollowerYieldModifier
// XP2 test 0x2431c80
void test_0x2431c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431c80";
}
// XP2 test 0x248a500
void test_0x248a500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x248a500";
}
// XP2 test 0x234c3e0
void test_0x234c3e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234c3e0";
}
// XP2 test 0x234c3f0
void test_0x234c3f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234c3f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChange
// XP2 test 0x24326c0
void test_0x24326c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24326c0";
}
// XP2 test 0x24a4b50
void test_0x24a4b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a4b50";
}
// XP2 test 0x2352520
void test_0x2352520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352520";
}
// XP2 test 0x2352530
void test_0x2352530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustResourceYieldByCount
// XP2 test 0x2432940
void test_0x2432940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432940";
}
// XP2 test 0x24aa9c0
void test_0x24aa9c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24aa9c0";
}
// XP2 test 0x2353da0
void test_0x2353da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353da0";
}
// XP2 test 0x2353db0
void test_0x2353db0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2353db0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustWonderYieldChange
// XP2 test 0x2433900
void test_0x2433900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433900";
}
// XP2 test 0x24ce120
void test_0x24ce120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24ce120";
}
// XP2 test 0x235cc90
void test_0x235cc90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235cc90";
}
// XP2 test 0x235cca0
void test_0x235cca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235cca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustYieldByNumberOfResources
// XP2 test 0x2433920
void test_0x2433920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433920";
}
// XP2 test 0x24ce680
void test_0x24ce680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24ce680";
}
// XP2 test 0x235cdb0
void test_0x235cdb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235cdb0";
}
// XP2 test 0x235cdc0
void test_0x235cdc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235cdc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityAdjustBuildingFeatureYieldChange
// XP2 test 0x2433b70
void test_0x2433b70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2433b70";
}
// XP2 test 0x24d1a50
void test_0x24d1a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24d1a50";
}
// XP2 test 0x235e940
void test_0x235e940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235e940";
}
// XP2 test 0x235e950
void test_0x235e950() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235e950";
}
#endif // XP2 scaffold
