#include "c6/purchase_effects.hpp"
#include "c6/found_city.hpp"

#include <array>
#include <iostream>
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
