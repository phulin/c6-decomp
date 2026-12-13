#include "c6/plot_effects.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace c6::plot_yield;
using namespace c6::plot_effects;
constexpr auto high = std::numeric_limits<Index>::max();
constexpr auto low = std::numeric_limits<Index>::min();

void check(bool result, const char* label) {
    if (!result) throw std::runtime_error(label);
}

struct Fixture {
    c6::Map map{5, 5, true, false};
    Definitions defs{{0, 1, 2, 3, 4, 5}};
    Rules rules{map, defs};
    const c6::Map::Plot& center = *map.GetPlot(0, 2);
    Plot& plot = rules.plots.at(center.index);
    PlotTarget target{&rules, [&] { return center.location; }};
    Player player;

    Fixture() {
        defs.yields = {{food}, {production}, {gold}};
        defs.terrains = {{101, false, {0, 1}}};
        defs.terrain_class_count = 2;
        defs.improvements = {{201}, {202}};
        rules.players.slots[0] = {0, &player};
        rules.cities.push_back({{0, 7}, center.index});
        plot.owner = 0;
        plot.city_id = 7;
        plot.terrain = 0;
        plot.improvement = 0;
    }

    Index index(Index direction) const {
        return map.GetAdjacentPlot(center.location, direction)->index;
    }
    Index get(Index yield) const { return rules.GetYield(center, yield, -1); }
};

void properties() {
    Property value{21, 0x1234567800000001ULL, 0x20000000, std::make_shared<PropertyMap>()};
    value.Set(-3);
    check(value.type == 2 && value.bits == 0x12345678fffffffdULL && !value.flags
        && !value.entries && value.AsInt() == -3, "integer store replaces low word and flags");
    value.Clear();
    check(!value.type && !value.bits && !value.flags, "clear all variant fields");

    Fixture f;
    auto& root = f.plot.EditDynamicProperties();
    check(&root == &f.plot.EditDynamicProperties() && root.empty(), "create plot map only once");
    auto instance = f.plot.EditImprovement();
    check(instance.plot == &f.plot && instance.IsValid(), "mutable improvement view");
    auto* entries = instance.EditProperties();
    check(entries && entries->empty() && root.at(improvement_properties).type == 10
        && f.plot.EditDynamicProperties(improvement_properties) == entries, "create nested map once");
    root[improvement_properties].type = 22;
    check(instance.EditProperties() == entries, "second keyed tag accepted");
    root[improvement_properties].type = 2;
    check(!instance.EditProperties() && root[improvement_properties].type == 2,
        "existing noncontainer is left untouched");
    root.erase(improvement_properties);
    check(f.plot.EditDynamicProperties(root_properties) != &root && root.contains(root_properties),
        "mutable keyed accessor always looks up the key");

    AdjustImprovementProperty effect;
    check(effect.Initialize({.amount_q8 = -1, .key = "Directions"})
        && effect.key == directions && effect.amount == -1, "name hash and negative Q8 floor");
    check(!effect.Apply({}) && !effect.Remove({&f.rules})
        && !effect.Apply({&f.rules, [] { return c6::PlotCoord::Default(); }})
        && !root.contains(improvement_properties), "rejected targets allocate nothing");
    f.plot.improvement = -1;
    check(effect.Apply(f.target) && instance.GetDirections() == 0xffffffffu,
        "owner pointer is sufficient without an improvement type");
    check(effect.Remove(f.target) && instance.GetDirections() == 0
        && instance.GetProperties().contains(directions), "zero is written, key retained");
    check(effect.Remove(f.target) && instance.GetDirections() == 1, "subtract from current value");
    (*instance.EditProperties())[directions].Set(low);
    check(effect.Apply(f.target) && instance.GetDirections() == high, "property addition wraps");
    (*instance.EditProperties())[directions].flags = 0x20000000;
    check(effect.Apply(f.target) && instance.GetDirections() == 0xffffffffu, "array read converts to zero");
    check(effect.Initialize({}) && effect.key == 0xffffffffu && effect.amount == 0, "key defaults");
}

void adjacent_grant() {
    Fixture f;
    GrantImprovementAdjacentYields grant;
    check(grant.Initialize({}) && grant.scaling_factor == 100, "default scaling factor");
    check(!grant.Apply({}) && !grant.Remove({&f.rules})
        && !grant.Remove({&f.rules, [] { return c6::PlotCoord::Default(); }})
        && !f.plot.properties, "missing subject and invalid location");
    check(!grant.Apply({&f.rules, f.target.location, [] { return Property{}; }})
        && f.plot.properties && f.plot.GetImprovement().GetProperties().empty(),
        "map factory failure follows nested map creation");
    check(grant.Remove(f.target) && f.plot.GetImprovement().GetProperties().empty(),
        "removal skips absent value");

    f.rules.features.changes[f.index(0)] = {3, -3, high};
    f.rules.features.changes[f.index(1)] = {3, -3, high};
    f.rules.features.changes[f.index(5)] = {-1, 1, 0};
    int lookups = 0;
    f.target.location = [&] { ++lookups; return f.center.location; };
    check(grant.Initialize({.scaling_factor_q8 = 50 * 256 + 255})
        && grant.scaling_factor == 50 && grant.Apply(f.target) && lookups == 8,
        "validate, resolve and enumerate all six directions");
    check(f.get(0) == 2 && f.get(1) == -2 && f.get(2) == high - 1,
        "64-bit product and signed truncation for each neighboring yield");
    const auto instance = f.plot.GetImprovement();
    const auto& properties = instance.GetProperties();
    check(properties.at(yield_changes).AsMap()->size() == 3, "one key per yield");
    f.rules.features.changes[f.index(0)][0] = 11;
    check(f.get(0) == 2, "stored grant does not track neighbor edits");
    f.plot.pillaged = true;
    check(f.get(0) == 0, "pillage hides stored grant");
    f.plot.pillaged = false;
    // Check both direction order and that the previous grant survives until the scan finishes.
    f.defs.improvements[1].appeal_yield = food;
    f.defs.improvements[1].appeal_percent = 100;
    std::vector<Index> visited;
    for (Index dir : {0, 3, 5}) f.rules.plots.at(f.index(dir)).improvement = 1;
    f.rules.unowned_appeal = [&](const c6::Map::Plot& neighbor) {
        check(f.get(0) == 2, "old grant readable throughout scan");
        visited.push_back(neighbor.index);
        return 0;
    };
    check(grant.Initialize({}) && grant.Apply(f.target)
        && visited == std::vector<Index>{f.index(0), f.index(3), f.index(5)}
        && f.get(0) == 13 && f.get(1) == -5 && f.get(2) == -2,
        "ordered rescan replaces map and wraps accumulated values");
    check(grant.Remove(f.target) && f.get(0) == 0 && properties.at(yield_changes).type == 0
        && !properties.at(yield_changes).entries && grant.Remove(f.target),
        "removal clears the value without erasing the key");

    Fixture edge;
    edge.defs.yields = {{food}, {food}};
    edge.rules.features.fallback = {1, 2};
    const auto& location = *edge.map.GetPlot(0, 0);
    auto& plot = edge.rules.plots.at(location.index);
    plot.improvement = 0;
    check(grant.Apply({&edge.rules, [&] { return location.location; }})
        && plot.GetImprovement().GetProperties().at(yield_changes).AsMap()->at(food).AsInt() == 12,
        "edge skips two missing plots and accumulates duplicate definition hashes");
}

void city_yields() {
    Fixture f;
    auto& city = f.rules.cities.front();
    city.per_flood.resize(3);
    city.ChangeYieldPerFlood(-1, high);
    city.ChangeYieldPerFlood(3, 1);
    check(city.GetYieldPerFlood(-7) == low && city.GetYieldPerFlood(0) == 0,
        "invalid flood indices share the mutable fallback");
    River river{2, {}, {{1, 1, 0}, {4, 1, 1}}};
    f.plot.floodplain_river = &river;
    AdjustCityYieldPerFlood flood;
    check(flood.Initialize({.amount_q8 = 767, .yield = 1}) && flood.Apply(city)
        && city.GetYieldPerFlood(1) == 2 && f.get(1) == 4, "flood history uses live amount");
    auto& neighbor = f.rules.plots.at(f.index(1));
    neighbor.improvement = 1;
    neighbor.owner = 0;
    neighbor.pillaged = true;
    AdjustTerrainYieldFromAdjacentImprovements adjacent;
    check(adjacent.Initialize({.amount_q8 = 3 * 256, .yield = 1, .terrain = 0, .improvement = 1})
        && adjacent.Apply(city) && f.get(1) == 7, "terrain bonus on a pillaged neighbor");
    AdjustCityYieldPerTerrainClassCitiesImprovement classes;
    check(classes.Initialize({.amount_q8 = 4 * 256, .yield = 1, .improvement = 0})
        && classes.Apply(city) && f.get(1) == 15, "two terrain classes");
    check(adjacent.Remove(city) && f.get(1) == 12 && flood.Remove(city) && f.get(1) == 8
        && classes.Remove(city) && f.get(1) == 0, "removal changes live plot calculations");
    city.AddCityTerrainModifier(0, -1, 1, 5);
    city.AddCityTerrainModifier(0, 0, 1, 0);
    city.AddCityTerrainModifier(0, 0, 1, -1);
    city.AddCityTerrainModifier(-1, 2, 1, 4);
    city.AddCityTerrainModifier(1, 3, 2, 5);
    city.AddCityTerrainModifier(2, 4, 2, 6);
    city.RemoveCityTerrainModifier(-1, -1, 1, 4);
    city.RemoveCityTerrainModifier(-1, 2, 1, 0);
    check(city.terrain_modifiers.size() == 3, "terrain entry guards");
    city.RemoveCityTerrainModifier(9, 9, 1, 5);
    check(city.terrain_modifiers.size() == 1 && city.terrain_modifiers[0].terrain == -1,
        "yield ignored, amount match drops the suffix");
    city.RemoveCityTerrainModifier(9, 2, 7, 1);
    check(city.terrain_modifiers.empty(), "improvement alone matches");
    city.AddYieldPerTerrainClassCitiesImprovement(-1, 0, 1);
    city.AddYieldPerTerrainClassCitiesImprovement(2, -1, 1);
    city.AddYieldPerTerrainClassCitiesImprovement(2, 1, 0);
    city.AddYieldPerTerrainClassCitiesImprovement(2, 1, -4);
    city.AddYieldPerTerrainClassCitiesImprovement(1, 0, 3);
    city.RemoveYieldPerTerrainClassCitiesImprovement(-1, 1, 0);
    check(city.class_modifiers.size() == 3 && classes.Remove(city)
        && city.class_modifiers.size() == 1 && city.class_modifiers[0].change.amount == 0,
        "class effect negates its amount and truncates on a lone amount match");
    city.RemoveYieldPerTerrainClassCitiesImprovement(2, 5, 99);
    check(city.class_modifiers.empty(), "class yield alone matches");
}

void person_resource() {
    Fixture f;
    f.defs.resources = {{301, 401, "bonus"}};
    f.defs.great_person_classes = {1};
    f.plot.resource = 0;
    f.player.unlocked = {true};
    GreatPeople people{{{1, 0}, {1, 1}, {1, 0}}};
    f.rules.great_people = &people;
    auto& p = f.player;
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(-1, 1, 0, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, -1, 0, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, -1, 3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, 0);
    check(p.resource_modifiers.size() == 1, "invalid references rejected, zero is stored");
    AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource effect;
    check(effect.Initialize({.amount_q8 = 3 * 256, .yield = 2, .person_class = 1, .resource = 0})
        && effect.Apply(p) && f.get(2) == 6 && effect.Remove(p) && f.get(2) == 12,
        "resource effect removal passes the same positive amount as application");
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 1, -3);
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, -4);
    check(p.resource_modifiers.size() == 3, "all four fields required for negative branch");
    p.ChangeChangeYieldChangePerEarnedGreatPersonClassOnResource(2, 1, 0, -3);
    check(p.resource_modifiers.size() == 1 && f.get(2) == 0, "first exact match drops the suffix");
}

void district_bonuses() {
    Fixture f;
    auto& city = f.rules.cities.front();
    f.defs.districts = {{501}, {502}};
    DistrictState completed{1, true};
    f.plot.river = true;
    auto& first = f.rules.plots.at(f.index(0));
    first.owner = 0;
    first.district = &completed;
    first.terrain = 0;
    first.feature = 3;
    f.rules.plots.at(f.index(1)).terrain = 0;
    f.rules.plots.at(f.index(2)).improvement = 1;
    const auto total = [&] { return f.rules.GetDistrictYieldFrom(0, 2, &f.center); };

    Arguments args{.amount_q8 = 5 * 256 + 1, .yield = 2, .terrain = 0, .improvement = 1,
        .tiles_required_q8 = 2 * 256 + 255, .district = 0, .feature = 3};
    DistrictAdjacency district;
    check(district.Initialize(args) && district.Apply(city) && total() == 2
        && city.dynamic_adjacency.back().adjacent_district, "completed district with divisor");
    RiverAdjacency river;
    check(river.Initialize(args) && river.Apply(city) && total() == 7
        && city.dynamic_adjacency.back().tiles_required == 1, "river always uses one tile");
    TerrainAdjacency terrain;
    check(terrain.Initialize(args) && terrain.Apply(city) && total() == 12,
        "two matching terrain tiles");
    ImprovementAdjacency improvement;
    check(improvement.Initialize(args) && improvement.Apply(city) && total() == 14,
        "one matching improvement");
    FeatureAdjacency feature;
    args.amount_q8 = -257;
    check(feature.Initialize(args) && feature.Apply(city) && total() == 13
        && city.dynamic_adjacency.back().amount == -2, "negative Q8 floor precedes division");
    check(f.rules.GetDistrictYieldFrom(0, 1, &f.center) == 0
        && f.rules.GetDistrictYieldFrom(1, 2, &f.center) == 0, "district and yield selectors");
    args.amount_q8 = 7 * 256;
    args.tiles_required_q8 = 256;
    check(improvement.Initialize(args) && improvement.Apply(city) && total() == 20
        && improvement.Remove(city) && total() == 11, "remove every matching improvement bonus");
    check(river.Remove(city) && total() == 6 && district.Remove(city) && total() == 4
        && terrain.Remove(city) && total() == -1 && feature.Remove(city) && total() == 0
        && city.dynamic_adjacency.empty(), "independent dynamic bonus removals");
    check(district.Initialize({}) && district.tiles_required == 1 && district.amount == 0
        && district.yield == -1 && district.district == -1, "default adjacency arguments");
}

void permissions() {
    CityState city{{0, 7}};
    city.AddCityValidTerrainImprovement(-1, 2);
    city.AddCityValidTerrainImprovement(3, -1);
    city.AddCityValidTerrainImprovement(3, 4);
    city.RemoveCityValidTerrainImprovement(-1, 4);
    check(city.valid_terrains.size() == 1 && city.HasCityValidTerrainImprovement(3, 4)
        && !city.HasCityValidTerrainImprovement(4, 3), "valid terrain guards and key order");
    AdjustImprovementValidTerrain terrain;
    check(terrain.Initialize({.terrain = 5, .improvement = 1}) && terrain.Apply(city)
        && city.HasCityValidTerrainImprovement(1, 5), "terrain permission applied");
    city.AddCityValidTerrainImprovement(2, 6);
    check(terrain.Remove(city) && city.valid_terrains.size() == 1, "terrain permission truncates");
    city.RemoveCityValidTerrainImprovement(9, 4);
    check(city.valid_terrains.empty(), "terrain alone matches");
    AdjustCityAllowedImprovement allowed;
    city.AddCityAllowedImprovement(-1);
    city.AddCityAllowedImprovement(2);
    city.AddCityAllowedImprovement(3);
    check(allowed.Initialize({.improvement = 2}) && allowed.Apply(city)
        && allowed.Remove(city) && city.allowed_improvements == std::vector<Index>{-1, 3, 2}
        && city.GetCityAllowedImprovement(2), "only the first allowance is removed");
    city.RemoveCityAllowedImprovement(2);
    city.RemoveCityAllowedImprovement(2);
    check(!city.GetCityAllowedImprovement(2) && city.GetCityAllowedImprovement(-1)
        && city.GetCityAllowedImprovement(3), "unconditional insertion and absent removal");
}
} // namespace

int main() {
    try {
        properties();
        adjacent_grant();
        city_yields();
        person_resource();
        permissions();
        district_bonuses();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityAllowedImprovement
// XP2 test 0x24359b0
void test_0x24359b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24359b0";
}
// XP2 test 0x25771f0
void test_0x25771f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25771f0";
}
// XP2 test 0x23a2740
void test_0x23a2740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2740";
}
// XP2 test 0x23a2750
void test_0x23a2750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2750";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerFlood
// XP2 test 0x24377b0
void test_0x24377b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24377b0";
}
// XP2 test 0x25eea80
void test_0x25eea80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25eea80";
}
// XP2 test 0x23cf6f0
void test_0x23cf6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf6f0";
}
// XP2 test 0x23cf700
void test_0x23cf700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityYieldPerTerrainClassCitiesImprovement
// XP2 test 0x24377f0
void test_0x24377f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24377f0";
}
// XP2 test 0x25ef540
void test_0x25ef540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25ef540";
}
// XP2 test 0x23cf930
void test_0x23cf930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf930";
}
// XP2 test 0x23cf940
void test_0x23cf940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cf940";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementProperty
// XP2 test 0x2431ee0
void test_0x2431ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2431ee0";
}
// XP2 test 0x2490b80
void test_0x2490b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2490b80";
}
// XP2 test 0x234d810
void test_0x234d810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d810";
}
// XP2 test 0x234d820
void test_0x234d820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x234d820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementValidTerrain
// XP2 test 0x2437b20
void test_0x2437b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437b20";
}
// XP2 test 0x25f7930
void test_0x25f7930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25f7930";
}
// XP2 test 0x23d1bd0
void test_0x23d1bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1bd0";
}
// XP2 test 0x23d1be0
void test_0x23d1be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d1be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource
// XP2 test 0x24326e0
void test_0x24326e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24326e0";
}
// XP2 test 0x24a50b0
void test_0x24a50b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a50b0";
}
// XP2 test 0x2352640
void test_0x2352640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352640";
}
// XP2 test 0x2352650
void test_0x2352650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTerrainYieldFromAdjacentImprovements
// XP2 test 0x2438360
void test_0x2438360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2438360";
}
// XP2 test 0x260d7e0
void test_0x260d7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x260d7e0";
}
// XP2 test 0x23d6e10
void test_0x23d6e10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6e10";
}
// XP2 test 0x23d6e20
void test_0x23d6e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d6e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DistrictAdjacency
// XP2 test 0x2436be0
void test_0x2436be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436be0";
}
// XP2 test 0x2436c10
void test_0x2436c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436c10";
}
// XP2 test 0x259e900
void test_0x259e900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x259e900";
}
// XP2 test 0x23ad3a0
void test_0x23ad3a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ad3a0";
}
// XP2 test 0x23ad3b0
void test_0x23ad3b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ad3b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::FeatureAdjacency
// XP2 test 0x2436c30
void test_0x2436c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436c30";
}
// XP2 test 0x2436c60
void test_0x2436c60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436c60";
}
// XP2 test 0x259eed0
void test_0x259eed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x259eed0";
}
// XP2 test 0x23ad6f0
void test_0x23ad6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ad6f0";
}
// XP2 test 0x23ad700
void test_0x23ad700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ad700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantImprovementAdjacentYields
// XP2 test 0x2436d50
void test_0x2436d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436d50";
}
// XP2 test 0x25a14b0
void test_0x25a14b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a14b0";
}
// XP2 test 0x23ae1f0
void test_0x23ae1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ae1f0";
}
// XP2 test 0x23ae200
void test_0x23ae200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23ae200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ImprovementAdjacency
// XP2 test 0x2434af0
void test_0x2434af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434af0";
}
// XP2 test 0x2434b20
void test_0x2434b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434b20";
}
// XP2 test 0x24f4630
void test_0x24f4630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24f4630";
}
// XP2 test 0x236f690
void test_0x236f690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236f690";
}
// XP2 test 0x236f6a0
void test_0x236f6a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x236f6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::RiverAdjacency
// XP2 test 0x2436e50
void test_0x2436e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436e50";
}
// XP2 test 0x2436e80
void test_0x2436e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436e80";
}
// XP2 test 0x25a2fd0
void test_0x25a2fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a2fd0";
}
// XP2 test 0x23aef40
void test_0x23aef40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aef40";
}
// XP2 test 0x23aef50
void test_0x23aef50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23aef50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::TerrainAdjacency
// XP2 test 0x2436ea0
void test_0x2436ea0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436ea0";
}
// XP2 test 0x2436ed0
void test_0x2436ed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2436ed0";
}
// XP2 test 0x25a35a0
void test_0x25a35a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25a35a0";
}
// XP2 test 0x23af240
void test_0x23af240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23af240";
}
// XP2 test 0x23af250
void test_0x23af250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23af250";
}
#endif // XP2 scaffold
