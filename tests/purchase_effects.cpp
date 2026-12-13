#include "c6/purchase_effects.hpp"
#include "c6/found_city.hpp"
#include "construction_fixture.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::purchase_effects;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture {
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    initialization::GrantPlayer owner{Treasury{1}, religion::PlayerReligion{1}, research::PlayerTechs{techs},
        civics::PlayerCulture{culture}, policies::PlayerPolicies{policies}};
    found_city::Record city{{1, 17}, owner.religion};
    CityGold& gold = city.gold;
    TrainingDefinition units[4]{};
    BuildingDefinition buildings[3]{};
    TagRepository tags{{"A", "B", "C"}, {"T"}, {{11, 1}, {12, 0}, {13, 2}}, {{1, 0}, {2, 0}}};

    Fixture() {
        gold.Initialize(city, {4, 3, 2, 5});
        units[0].hash = 11;
        units[1].hash = 12;
        units[2].hash = 13;
        units[2].hero_class = 4;
        units[0].domain_name = units[2].domain_name = "LAND";
        units[1].domain_name = "SEA";
        units[2].formation_class = 2;
        buildings[0].rules.prerequisite_district = buildings[2].rules.prerequisite_district = 1;
    }
};

bool detached(const CityGold& g) {
    return !g.record && g.unit_discount.empty() && g.building_discount.empty() &&
           g.unit_faith.empty() && g.building_faith.empty() && g.district_discount.empty() &&
           g.terrain_modifiers.empty();
}

void gold_lifetime() {
    test::ConstructionFixture f;
    f.gameplay.Initialize(341);
    auto g = CityGold::Construct();
    check(detached(g), "construction supplies a null parent and six empty vectors");
    bool rejected = false;
    try { (void)g.GetCity(); }
    catch (const std::logic_error&) { rejected = true; }
    check(rejected && detached(g), "uninitialized parent access rejected");
    auto& live = f.city.EditGold();
    live.ChangeGoldFromCitizens(7);
    g.Initialize(f.city, {4, 3, 2, 1});
    g.ChangeGoldFromCitizens(-3);
    std::destroy_at(&g);
    std::construct_at(&g);
    check(detached(g) && &live == &f.city.GetGold() && &live.GetCity() == &f.city &&
          live.gold_per_citizen == 7 && f.gameplay.seed == 341 && !f.gameplay.calls,
          "destroying populated vectors leaves the borrowed city and its own gold intact");
}

void gold_assignment() {
    test::ConstructionFixture f;
    f.gameplay.Initialize(762);
    auto& source = f.city.EditGold();
    source.Initialize(f.city, {2, 1, 2, 3});
    source.unit_discount = {-9, 6};
    source.building_discount = {12};
    source.unit_faith = {2, -1};
    source.building_faith = {1};
    source.district_discount = {4, 14};
    source.terrain_modifiers = {2, 1, -3};
    source.plot_cost_modifier = -10;
    source.siphoned_gold = 26;
    source.purchase_districts = true;
    source.gold_per_citizen = 3;

    found_city::Record other{{1, 23}, f.grants.State(1).religion,
                             found_city::CityConstruction{&f.cities, &f.yields, {2, 1, 0, 0, 0}}};
    auto& target = other.EditGold();
    const Int costs[]{12, 7};
    target.building_costs = costs;
    target.yield_q8 = 471;
    target.park_tourism = 4;
    check(target.rates == &*other.yields && other.yields->gold == &target &&
          &(target = source) == &target && &target.GetCity() == &f.city,
          "assignment returns the receiver and copies the borrowed parent");
    check(target.unit_discount == source.unit_discount && target.building_discount == source.building_discount &&
          target.unit_faith == source.unit_faith && target.building_faith == source.building_faith &&
          target.district_discount == source.district_discount && target.terrain_modifiers == source.terrain_modifiers &&
          target.plot_cost_modifier == -10 && target.siphoned_gold == 26 && target.purchase_districts &&
          target.gold_per_citizen == 3, "all six signed vectors and four scalar values copied");
    source.ChangeUnitCostModifier(0, 12);
    source.SetBuildingFaithPurchaseEnabled(0, false);
    const auto& alias = target;
    check(&(target = alias) == &target && target.unit_discount[0] == -9 && target.building_faith[0] == 1 &&
          target.rates == &*other.yields && target.building_costs.data() == costs &&
          target.yield_q8 == 471 && target.park_tourism == 4, "independent storage and receiver-local inputs");

    target.Reset({-5, 99, true, -8});
    check(detached(target) && target.plot_cost_modifier == -5 && target.siphoned_gold == 99 &&
          target.purchase_districts && target.gold_per_citizen == -8,
          "assignment copies all supplied scalar values from the temporary");
    target = source;
    auto& field = other.archive.variables.at(48);
    field.dirty = false;
    check(!other.ResetArchiveVariable("m_kGrowth") && !other.ResetArchiveVariable("missing") &&
          !detached(target) && other.ResetArchiveVariable("m_kGold") && !field.dirty &&
          !target.plot_cost_modifier && !target.siphoned_gold && !target.purchase_districts &&
          !target.gold_per_citizen, "reset dispatch uses the registered field without an edit or an RNG draw");
    check(detached(target) && target.rates == &*other.yields && other.yields->gold == &target &&
          target.building_costs.data() == costs && target.yield_q8 == 471 && target.park_tourism == 4,
          "archive reset discards the parent and vectors without replacing the receiver's views");
    target.Initialize(other, {1, 2, 0, 2});
    check(&target.GetCity() == &other && !target.plot_cost_modifier && !target.siphoned_gold &&
          !target.purchase_districts && !target.gold_per_citizen && target.building_discount.size() == 2 &&
          target.district_discount.empty() && f.gameplay.seed == 762 && !f.gameplay.calls,
          "initialization supplies scalar state and new definition counts after reset");
}

void gold_founding() {
    test::ConstructionFixture f;
    f.gameplay.Initialize(81);
    auto& g = f.city.EditGold();
    g.Initialize(f.city, {1, 1, 1, 1});
    g.ChangeUnitCostModifier(0, -8);
    g.ChangeBuildingCostModifier(0, 3);
    g.SetUnitFaithPurchaseEnabled(0, true);
    g.SetBuildingFaithPurchaseEnabled(0, true);
    g.ChangeDistrictCostModifier(0, 5);
    g.terrain_modifiers[0] = -17;
    g.plot_cost_modifier = 4;
    g.ChangeSiphonedGold(7);
    g.purchase_districts = true;
    g.ChangeGoldFromCitizens(2);
    g.DoFoundCity();
    check(&g.GetCity() == &f.city && g.unit_discount[0] == -8 && g.building_discount[0] == 3 &&
          g.unit_faith[0] == 1 && g.building_faith[0] == 1 && g.district_discount[0] == 5 &&
          g.terrain_modifiers[0] == -17 && g.plot_cost_modifier == 4 && g.siphoned_gold == 7 &&
          g.purchase_districts && g.gold_per_citizen == 2 && f.gameplay.seed == 81 && !f.gameplay.calls,
          "the standalone founding hook returns without touching gold or RNG");
}

void gold_state() {
    Fixture f;
    auto& g = f.gold;
    g.ChangeUnitCostModifier(2, INT32_MAX);
    g.ChangeUnitCostModifier(2, 1);
    g.ChangeDistrictCostModifier(1, 12);
    g.ChangeBuildingCostModifier(0, -1);
    g.ChangeGoldFromCitizens(-2);
    check(g.unit_discount[2] == INT32_MIN && g.district_discount[1] == 12 &&
          g.building_discount[0] == -1 && g.gold_per_citizen == -2, "signed cost and citizen changes");
    g.purchase_districts = true;
    g.plot_cost_modifier = 10;
    g.terrain_modifiers[0] = 5;
    g.siphoned_gold = 7;
    g.unit_faith[0] = 2;
    g.building_faith[1] = -1;
    found_city::Record other{{1, 18}, f.owner.religion};
    g.Initialize(other, {3, 4, 2, 1});
    check(&g.GetCity() == &other && !g.gold_per_citizen && !g.siphoned_gold &&
          !g.purchase_districts && !g.plot_cost_modifier, "rebound and reset gold scalars");
    check(g.unit_discount == std::vector<Int>(3) && g.unit_faith == g.unit_discount &&
          g.building_discount == std::vector<Int>(4) && g.building_faith == g.building_discount &&
          g.district_discount == std::vector<Int>(2) && g.terrain_modifiers == std::vector<Int>(1),
          "resize and clear all six definition lists");
}

void faith() {
    Fixture f;
    auto& g = f.gold;
    g.SetUnitFaithPurchaseByTag("T", true, f.units, f.tags, true);
    check(g.unit_faith == std::vector<Int>{1, 0, 0, 0} && g.IsUnitFaithPurchaseEnabled(0) &&
          !g.IsUnitFaithPurchaseEnabled(2) && !g.IsUnitFaithPurchaseEnabled(-1), "active hero skipped");
    EnableUnitFaithPurchase tag;
    check(tag.Initialize("T") && tag.Apply(g, f.units, f.tags, false) &&
          g.unit_faith == std::vector<Int>{2, 0, 1, 0}, "stacked tag with heroes disabled");
    check(tag.Remove(g, f.units, f.tags, false) && tag.Remove(g, f.units, f.tags, false) &&
          g.unit_faith == std::vector<Int>{0, 0, -1, 0} && !g.IsUnitFaithPurchaseEnabled(2),
          "removing twice retains negative grants");
    check(tag.Initialize() && tag.tag.empty() && tag.Apply(g, f.units, f.tags, false) &&
          g.unit_faith[2] == -1, "unresolved tag");

    g.SetBuildingFaithPurchaseByDistrict(-1, true, f.buildings);
    g.SetBuildingFaithPurchaseByDistrict(1, true, f.buildings);
    g.SetBuildingFaithPurchaseEnabled(-1, true);
    g.SetBuildingFaithPurchaseEnabled(2, false);
    check(g.building_faith == std::vector<Int>{1, 0, 0} && !g.IsBuildingFaithPurchaseEnabled(-1) &&
          g.IsBuildingFaithPurchaseEnabled(0) && !g.IsBuildingFaithPurchaseEnabled(1),
          "skip null district and missing building");
    EnableBuildingFaithPurchase district;
    EnableSpecificBuildingFaithPurchase single;
    check(district.Initialize(1) && district.Apply(g, f.buildings) && single.Initialize(2) &&
          single.Apply(g) && g.building_faith == std::vector<Int>{2, 0, 2}, "multiple building sources");
    check(district.Remove(g, f.buildings) && g.IsBuildingFaithPurchaseEnabled(2) &&
          single.Remove(g) && !g.IsBuildingFaithPurchaseEnabled(2), "independent removal");
    check(district.Initialize() && district.district == -1 && single.Initialize() && single.building == -1,
          "missing definition defaults");
}

void units() {
    Fixture f;
    auto& g = f.gold;
    AdjustUnitPurchaseCost effect;
    f.owner.build_units = {1, -1, 3, 1};
    const Int types[]{0, 1, 2, 3}, amounts[]{513, 7 * 256, -1};
    check(effect.Initialize(types, {}) && !effect.Apply(g, f.owner) && !effect.Remove(g, f.owner),
          "empty amount list fails before lookup");
    check(effect.Initialize(types, amounts) && effect.Apply(g, f.owner) &&
          g.unit_discount == std::vector<Int>{0, 4, 0, -1}, "duplicate replacement and amount zero fallback");
    check(effect.Remove(g, f.owner) && g.unit_discount == std::vector<Int>(4), "reverse unit list");
    std::array<Int, 35> many{};
    check(effect.Initialize(many, many) && effect.units.size() == 32 && effect.amounts.size() == 32,
          "two bounded argument arrays");
    check(effect.Initialize({}, amounts) && effect.Apply(g, f.owner) && effect.Remove(g, f.owner),
          "empty unit list succeeds with amounts");

    AdjustAllUnitsPurchaseCost all;
    check(all.Initialize(-257, "LAND") && all.Apply(g, f.units) &&
          g.unit_discount == std::vector<Int>{-2, 0, 0, 0} && all.Remove(g, f.units), "land non-civilians");
    check(all.Initialize(256, "DOMAIN_ALL", true) && all.Apply(g, f.units) &&
          g.unit_discount == std::vector<Int>{1, 1, 1, 0} && all.Remove(g, f.units), "null domain skipped");
    check(all.Initialize(256) && all.Apply(g, f.units) &&
          g.unit_discount == std::vector<Int>{1, 1, 0, 0}, "empty domain wildcard");
}

void buildings() {
    Fixture f;
    auto& g = f.gold;
    PlayerBuildingProduction player;
    player.build_buildings = {1, 1, -1};
    AdjustBuildingPurchaseCost one;
    AdjustAllBuildingsPurchaseCost all;
    AdjustAllDistrictsPurchaseCost districts;
    check(one.Initialize(0, -257) && one.Apply(g, player) && g.building_discount[1] == -2,
          "specific building uses owner replacement");
    check(all.Initialize(3 * 256) && all.Apply(g) && g.building_discount == std::vector<Int>{3, 1, 3} &&
          all.Remove(g) && one.Remove(g, player) && g.building_discount == std::vector<Int>(3),
          "global effect targets every definition once");
    check(one.Initialize(2, 256) && one.Apply(g, player) && one.Remove(g, player), "missing replacement");
    f.city.key.owner = -1;
    check(one.Initialize(1, 256) && one.Apply(g, player) && !g.building_discount[1] &&
          one.Remove(g, player) && !g.building_discount[1], "unowned city ignored");
    check(districts.Initialize(257) && districts.Apply(g) && g.district_discount == std::vector<Int>{1, 1}
          && districts.Remove(g) && g.district_discount == std::vector<Int>(2), "district adjustments");
}

void citizen_yield() {
    Fixture f;
    Map map{44, 26, true, false};
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules plots{map, defs};
    f.city.city.population = 3;
    CityYields rates{f.city.city, f.city.citizens, f.city.queue, plots, f.city.plot_state};
    rates.gold = &f.gold;
    AdjustCityGoldFromCitizens effect;
    check(effect.Initialize(700) && effect.Apply(f.gold) && rates.GetGoldFromCitizens() == 6 * 256 &&
          effect.Remove(f.gold) && !rates.GetGoldFromCitizens(), "live gold grant and reversal");
    check(effect.Initialize(-1) && effect.Apply(f.gold) && f.gold.gold_per_citizen == -1 &&
          !rates.GetGoldFromCitizens(), "negative stored rate yields zero");
}
} // namespace

int main() {
    try {
        gold_lifetime();
        gold_assignment();
        gold_founding();
        gold_state();
        faith();
        units();
        buildings();
        citizen_yield();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllBuildingsPurchaseCost
// XP2 test 0x2435830
void test_0x2435830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435830";
}
// XP2 test 0x2574170
void test_0x2574170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2574170";
}
// XP2 test 0x23a17c0
void test_0x23a17c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a17c0";
}
// XP2 test 0x23a17d0
void test_0x23a17d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a17d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictsPurchaseCost
// XP2 test 0x2437380
void test_0x2437380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437380";
}
// XP2 test 0x25e3e80
void test_0x25e3e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e3e80";
}
// XP2 test 0x23cd130
void test_0x23cd130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd130";
}
// XP2 test 0x23cd140
void test_0x23cd140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllUnitsPurchaseCost
// XP2 test 0x24373e0
void test_0x24373e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24373e0";
}
// XP2 test 0x2437410
void test_0x2437410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2437410";
}
// XP2 test 0x25e4ec0
void test_0x25e4ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x25e4ec0";
}
// XP2 test 0x23cd490
void test_0x23cd490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd490";
}
// XP2 test 0x23cd4a0
void test_0x23cd4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23cd4a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingPurchaseCost
// XP2 test 0x24310a0
void test_0x24310a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24310a0";
}
// XP2 test 0x246ec20
void test_0x246ec20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x246ec20";
}
// XP2 test 0x2345400
void test_0x2345400() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2345400";
}
// XP2 test 0x2345410
void test_0x2345410() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2345410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGoldFromCitizens
// XP2 test 0x2435a90
void test_0x2435a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2435a90";
}
// XP2 test 0x2579790
void test_0x2579790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2579790";
}
// XP2 test 0x23a2d50
void test_0x23a2d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2d50";
}
// XP2 test 0x23a2d60
void test_0x23a2d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23a2d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCost
// XP2 test 0x2432780
void test_0x2432780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432780";
}
// XP2 test 0x24a6b90
void test_0x24a6b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24a6b90";
}
// XP2 test 0x2352df0
void test_0x2352df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352df0";
}
// XP2 test 0x2352e00
void test_0x2352e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2352e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCostTerrain
// XP2 test 0x24381a0
void test_0x24381a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24381a0";
}
// XP2 test 0x2608ca0
void test_0x2608ca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2608ca0";
}
// XP2 test 0x23d5fd0
void test_0x23d5fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d5fd0";
}
// XP2 test 0x23d5fe0
void test_0x23d5fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23d5fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPurchaseCost
// XP2 test 0x24335b0
void test_0x24335b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24335b0";
}
// XP2 test 0x24335e0
void test_0x24335e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24335e0";
}
// XP2 test 0x24c6a70
void test_0x24c6a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24c6a70";
}
// XP2 test 0x235aae0
void test_0x235aae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235aae0";
}
// XP2 test 0x235aaf0
void test_0x235aaf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x235aaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableBuildingFaithPurchase
// XP2 test 0x2434270
void test_0x2434270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434270";
}
// XP2 test 0x24e0430
void test_0x24e0430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e0430";
}
// XP2 test 0x23694f0
void test_0x23694f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23694f0";
}
// XP2 test 0x2369500
void test_0x2369500() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2369500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableSpecificBuildingFaithPurchase
// XP2 test 0x2434290
void test_0x2434290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2434290";
}
// XP2 test 0x24e0990
void test_0x24e0990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e0990";
}
// XP2 test 0x23695d0
void test_0x23695d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23695d0";
}
// XP2 test 0x23695e0
void test_0x23695e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23695e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableUnitFaithPurchase
// XP2 test 0x24342b0
void test_0x24342b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24342b0";
}
// XP2 test 0x24342e0
void test_0x24342e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24342e0";
}
// XP2 test 0x24e0ef0
void test_0x24e0ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24e0ef0";
}
// XP2 test 0x23696b0
void test_0x23696b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23696b0";
}
// XP2 test 0x23696c0
void test_0x23696c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23696c0";
}
#endif // XP2 scaffold
