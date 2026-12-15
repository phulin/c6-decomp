#include "GameCore/City/Yields.hpp"
#include "GameCore/City/Founding.hpp"

#include <algorithm>

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace py = Simulation::PlotYield;
using Index = py::Index;
constexpr py::YieldTypes types{0, 1, 2, 3, 4, 5};
constexpr Index production = types.production, gold = types.gold, science = types.science;
constexpr Index campus = 0, government = 1, industrial = 2, aqueduct = 3;
constexpr Index harbor = 4, commercial = 5, internal = 6, replacement = 7;
constexpr Index mountain = 0, jungle = 0, reef = 1, mine = 0, quarry = 1;
constexpr Index player = 2;
constexpr auto city_id = 0x12340008u;

void Check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

struct Fixture {
    GameCore::Map::IInstance map{8, 6, true, false};
    GameCore::AI::ValueManager defs{types};
    GameCore::Map::Improvement::Yields rules{map, defs};
    py::Player owner;
    const GameCore::Map::IInstance::Plot* center = map.GetPlot(0, 2);
    py::Plot& plot = rules.plots[center->index];

    Fixture() {
        defs.districts.resize(8);
        defs.districts[internal].internal_only = true;
        defs.districts[campus].replaced_by = {replacement};
        rules.players.slots[player] = {0, &owner};
        rules.cities = {{{0, city_id}}, {{player, city_id}}};
        plot.owner = player;
        plot.city_id = city_id;
    }

    const GameCore::Map::IInstance::Plot& tile(Index direction) const {
        return *map.GetAdjacentPlot(center->location, direction);
    }

    py::Plot& neighbor(Index direction) {
        return rules.plots[tile(direction).index];
    }

    py::Adjacency& row(Index district, Index yield, Index amount, Index tiles = 1) {
        defs.districts[district].adjacency.push_back(static_cast<Index>(defs.adjacency.size()));
        return defs.adjacency.emplace_back(py::Adjacency{"test", {yield, amount}, tiles});
    }
};

// Selected Campus rules on a synthetic neighborhood crossing the map seam.
void CheckCampus() {
    Fixture f;
    auto& r = f.rules;
    f.defs.districts[campus].adjacency = {-1};
    f.row(campus, science, 1).terrain = mountain;
    f.row(campus, science, 1, 2).feature = jungle;
    f.row(campus, science, 2).feature = reef;
    f.row(campus, science, 1, 2).other_district = true;
    f.row(campus, science, 1).district = government;
    py::DistrictState plaza{government, true}, hub{commercial, true};
    f.neighbor(0).terrain = mountain;
    f.neighbor(1).feature = f.neighbor(2).feature = jungle;
    f.neighbor(3).feature = reef;
    f.neighbor(4).district = &plaza;
    f.neighbor(5).district = &hub;
    f.neighbor(4).owner = f.neighbor(5).owner = player;
    Check(r.GetDistrictYieldFrom(campus, science, f.center) == 6
        && r.GetDistrictYieldFrom(campus, science, f.center->location) == 6,
        "Campus mountain, rainforest pair, reef, district pair and plaza");
    f.neighbor(2).feature = -1;
    f.neighbor(4).owner = 0;
    Check(r.GetPlayerDistrictYieldFrom(player, city_id, campus, science, f.center) == 4,
        "separate halves do not combine and specific district can be foreign");
    plaza.pillaged = true;
    Check(r.GetDistrictYieldFrom(campus, science, f.center) == 3,
        "pillaged plaza provides no static adjacency");
    Check(r.GetDistrictYieldFrom(campus, production, f.center) == 0
        && r.GetDistrictYieldFrom(campus, -1, f.center) == 0, "yield filter and normalization");
    Check(r.GetDistrictYieldFrom(campus, science, PlotCoord{0, -1}) == 0
        && r.GetDistrictYieldFrom(campus, science, nullptr) == 0
        && r.GetDistrictYieldFrom(-1, science, f.center) == 0
        && r.GetPlayerDistrictYieldFrom(player, city_id, 100, science, f.center) == 0,
        "missing plot or definition");
    r.players.slots[player].mapping = -1;
    Check(r.GetDistrictYieldFrom(campus, science, f.center) == 3,
        "static rows run before dynamic player validity");
    f.plot.owner = -1;
    Check(r.GetDistrictYieldFrom(campus, science, f.center) == 0, "unowned plot");
}

void CheckResources() {
    Fixture f;
    auto& r = f.rules;
    f.row(industrial, production, 2).district = aqueduct;
    f.row(industrial, production, 1, 2).improvement = mine;
    f.row(industrial, production, 1).improvement = quarry;
    f.row(industrial, production, 1).resource_class = "RESOURCECLASS_STRATEGIC";
    f.defs.resources = {{1, 123, "RESOURCECLASS_STRATEGIC"}, {2, py::artifact_class, "artifact"}};
    py::DistrictState water{aqueduct, true};
    f.neighbor(0).district = &water;
    f.neighbor(1).improvement = f.neighbor(2).improvement = mine;
    f.neighbor(1).resource = 0;
    f.neighbor(3).improvement = quarry;
    Check(r.GetDistrictYieldFrom(industrial, production, f.center) == 4,
        "Industrial Zone cannot count hidden strategic resource");
    auto& revealed = f.owner.revealed.emplace(f.map.GetPlotCount(), 0xffff);
    revealed[f.tile(1).index] = 0;
    Check(r.GetDistrictYieldFrom(industrial, production, f.center) == 5,
        "revealed resource stacks with mine");
    f.neighbor(1).pillaged = true;
    water.complete = false;
    Check(r.GetDistrictYieldFrom(industrial, production, f.center) == 2,
        "pillaged mine and incomplete aqueduct lose production");
    f.neighbor(5).terrain = mountain;
    r.cities.back().AddDynamicAdjacencyBonus(industrial, mountain, -1, false, -1,
        false, production, 1, 1);
    Check(r.GetDistrictYieldFrom(industrial, production, f.center) == 3,
        "Machu Picchu adds production from an adjacent mountain");
    f.row(harbor, gold, 1).sea_resource = true;
    f.neighbor(4).terrain = f.neighbor(5).terrain = 15;
    revealed[f.tile(4).index] = 0;
    revealed[f.tile(5).index] = 1;
    Check(r.GetDistrictYieldFrom(harbor, gold, f.center) == 1,
        "Harbor excludes land resources and artifacts");
    f.row(commercial, gold, 2).river = true;
    f.row(commercial, gold, 2).district = harbor;
    py::DistrictState port{harbor, true};
    f.neighbor(5).district = &port;
    f.neighbor(5).river = true;
    Check(r.GetDistrictYieldFrom(commercial, gold, f.center) == 2, "neighbor river has no effect");
    f.plot.river = true;
    Check(r.GetDistrictYieldFrom(commercial, gold, f.center) == 4, "river plus Harbor");
}

void CheckBonuses() {
    Fixture f;
    auto& r = f.rules;
    auto& city = r.cities.back();
    Check(r.FindCity(player, 8) == &city && r.FindCity(0, city_id) == &r.cities.front()
        && !r.FindCity(player, 9) && !r.FindCity(player, 0xffffffffu), "recycled city slot and owner");
    city.AddDynamicAdjacencyBonus(campus, mountain, -1, false, -1, false, science, 2, 3);
    city.AddImprovementAdjacencyBonus(campus, mine, science, 1, 5);
    city.AddDynamicAdjacencyBonus(campus, mountain, -1, false, -1, false, science, 1, 7);
    city.AddDynamicAdjacencyBonus(campus, mountain, -1, false, -1, false, gold, 1, 9);
    city.AddImprovementAdjacencyBonus(commercial, mine, science, 1, 11);
    auto rows = city.GetDynamicAdjacencyBonuses(f.defs, replacement, science);
    Check(rows.size() == 3 && rows[0].tiles_required == 2 && rows[0].amount == 3
        && rows[1].amount == 5 && rows[2].amount == 7
        && city.GetDynamicAdjacencyBonuses(f.defs, campus, -1).size() == 4,
        "replacement and all-yield selection preserve insertion order");
    Check(rows[0].MatchesDynamic(campus, mountain, -1, false, -1, false, science)
        && !rows[0].MatchesDynamic(campus, -1, mountain, false, -1, false, science)
        && rows[1].MatchesImprovement(campus, mine, science)
        && !rows[1].MatchesImprovement(campus, quarry, science), "removal keys");
    city.RemoveDynamicAdjacencyBonus(campus, mountain, -1, false, -1, false, science);
    Check(city.dynamic_adjacency.size() == 3 && city.dynamic_adjacency[0].amount == 5
        && city.dynamic_adjacency[1].amount == 9, "remove all matching amounts and divisors");
    city.AddImprovementAdjacencyBonus(campus, mine, science, 2, 30);
    city.RemoveImprovementAdjacencyBonus(campus, mine, science);
    Check(city.dynamic_adjacency.size() == 2 && city.dynamic_adjacency.back().amount == 11
        && rows[1].amount == 5, "stable removal and independent bonus snapshot");
    city.RemoveDynamicAdjacencyBonus(campus, -1, -1, false, -1, false, gold);
    Check(city.dynamic_adjacency.size() == 2, "unmatched removal");
}

void CheckCityBonuses() {
    Fixture f;
    GameCore::Player::Religion religion{player};
    GameCore::City::Instance city{{player, city_id}, religion};
    auto& rows = city.plot_state.dynamic_adjacency;
    auto field = std::ranges::find(city.archive.variables, "m_aDynamicBonuses", &FAutoArchive::Variable::name);
    Check(field != city.archive.variables.end() && field->value == &rows, "archived list binding");
    field->dirty = false;
    const auto type = GameCore::DistrictTypes(campus);
    const auto terrain = GameCore::TerrainTypes(mountain);
    const auto feature = GameCore::FeatureTypes(-1);
    const auto yield = GameCore::YieldTypes(science);
    city.AddDynamicAdjacencyBonus(type, terrain, feature, false, -1, false, yield, 1, 3, "LOC_FIRST");
    Check(field->dirty && rows.size() == 1 && rows.front().description == "LOC_FIRST", "owned description and dirty add");
    f.rules.cities.back() = city.plot_state;
    f.neighbor(0).terrain = mountain;
    const auto total = [&] { return f.rules.GetDistrictYieldFrom(replacement, science, f.center); };
    city.AddDynamicAdjacencyBonus(type, terrain, feature, false, -1, false, yield, 2, 8, "LOC_NEXT");
    Check(total() == 7, "placement view reads later additions for a replacement district");
    field->dirty = false;
    city.RemoveDynamicAdjacencyBonus(type, terrain, feature, false, -1, false, yield);
    Check(field->dirty && rows.empty() && total() == 0, "remove both matches without reviving copied rows");
    field->dirty = false;
    city.RemoveDynamicAdjacencyBonus(type, terrain, feature, false, -1, false, yield);
    Check(field->dirty && rows.empty(), "absent removal still edits the list");
}

void CheckDynamicTiles() {
    Fixture f;
    auto& r = f.rules;
    auto& city = r.cities.back();
    f.neighbor(0).terrain = f.neighbor(5).terrain = mountain;
    f.neighbor(1).feature = jungle;
    f.neighbor(2).improvement = quarry;
    f.neighbor(2).pillaged = true;
    Check(r.GetYieldFromTerrain(mountain, 3, *f.center) == 6
        && r.GetYieldFromTerrain(-1, 3, *f.center) == 0, "dynamic terrain bonus");
    Check(r.GetYieldFromFeature(jungle, -1, *f.center) == -1
        && r.GetYieldFromFeature(-1, 80, *f.center) == 0, "dynamic feature bonus");
    Check(r.GetYieldFromImprovement(quarry, 2, *f.center) == 2
        && r.GetYieldFromImprovement(-1, 80, *f.center) == 0, "dynamic pillaged quarry counts");
    city.AddDynamicAdjacencyBonus(campus, mountain, -1, false, -1, false, science, 3, 4);
    city.AddDynamicAdjacencyBonus(campus, -1, jungle, false, -1, false, science, 2, -1);
    city.AddDynamicAdjacencyBonus(campus, mountain, jungle, false, -1, false, science, 1, 15);
    city.AddImprovementAdjacencyBonus(campus, quarry, science, 1, 2);
    city.AddImprovementAdjacencyBonus(campus, quarry, production, 1, 1);
    Check(r.GetDistrictYieldFrom(replacement, science, f.center) == 4
        && r.GetDistrictYieldFrom(replacement, -1, f.center) == 5,
        "dynamic selectors must stand alone and integer division truncates per bonus");
    f.row(replacement, science, -1, 2).feature = jungle;
    Check(r.GetDistrictYieldFrom(replacement, science, f.center) == 3,
        "static negative half floors before adding dynamic yields");
    f.plot.city_id = 9;
    Check(r.GetDistrictYieldFrom(replacement, science, f.center) == -1,
        "missing city preserves static yield only");
    f.plot.city_id = 8;
    Check(r.GetDistrictYieldFrom(replacement, science, f.center) == 3,
        "lookup uses the occupied slot");
}

void CheckDynamicDistricts() {
    Fixture f;
    auto& r = f.rules;
    py::DistrictState plaza{government, true, true}, hidden{internal, true}, building{campus, false};
    f.neighbor(0).district = &plaza;
    f.neighbor(1).district = &hidden;
    f.neighbor(2).district = &building;
    f.neighbor(3).district = &plaza;
    for (auto dir : {0, 1, 2}) f.neighbor(dir).owner = player;
    f.neighbor(3).owner = 0;
    const py::MapChange plan[] = {{f.tile(1).index, -1}, {f.tile(1).index, government},
        {f.tile(3).index, harbor}, {f.tile(4).index, internal}};
    Check(plan[0].MatchesPlot(f.tile(1)) && !plan[0].MatchesPlot(f.tile(0)), "plan plot predicate");
    Index total = 2;
    r.AccumulateAdjacentDistrict(player, 3, f.tile(0), {}, total);
    r.AccumulateAdjacentDistrict(player, 3, f.tile(1), plan, total);
    r.AccumulateAdjacentDistrict(player, 3, f.tile(3), plan, total);
    Check(total == 8, "pillaged district counts, first plan wins, new district bypasses ownership");
    Check(r.GetYieldFromAdjacentDistrict(2, f.center) == 2
        && r.GetYieldFromAdjacentDistrict(2, f.center, plan) == 6
        && r.GetYieldFromAdjacentDistrict(2, nullptr) == 0, "ring filtering and planned districts");
    r.cities.back().AddDynamicAdjacencyBonus(campus, mountain, -1, true, 3, true, science, 2, 3);
    f.row(campus, science, 7).district = harbor;
    f.neighbor(5).terrain = mountain;
    f.plot.appeal = 3;
    f.plot.river = true;
    Check(r.GetDistrictYieldFrom(campus, science, f.center) == 4
        && r.GetDistrictYieldFrom(campus, science, f.center->location, plan) == 7
        && r.GetDistrictYieldFrom(campus, science, 8, 2, plan) == 7
        && r.GetDistrictYieldFrom(campus, science, 0, -1, plan) == 0,
        "district, inclusive appeal and river share a divisor, static rows ignore plans");
    f.plot.owner = 0;
    Check(r.GetPlayerDistrictYieldFrom(player, city_id, campus, science, f.center, plan) == 3,
        "center owner gate only affects adjacent districts");
    f.plot.appeal = 2;
    Check(r.GetPlayerDistrictYieldFrom(player, city_id, campus, science, f.center) == 1
        && r.GetYieldFromAdjacentDistrict(2, f.center, plan) == 0, "appeal threshold and invalid owner");
}

void CheckDistrictModifiers() {
    Fixture f;
    py::DistrictState campus_state{campus, true};
    DistrictYields district{f.rules, campus_state, *f.center};
    f.row(campus, science, 1).terrain = mountain;
    f.neighbor(0).terrain = mountain;
    YieldIndexList list{{1, 2}};
    list[-1] = 9;
    list[1] = 8;
    const auto& view = list;
    Check(view[1] == 8 && view[2] == 9 && view[-2] == 9 && &list[2] == &list[-1],
        "mutable out-of-range fallback belongs to its list");
    district.ChangeYieldChange(science, 6);
    district.ChangeYieldChange(production, 1);
    district.ChangeBaseYieldChange(science, 2);
    district.ChangeAdjacencyYieldModifier(science, 150);
    district.ChangeAdjacencyYieldModifier(science, -50);
    Check(district.GetYieldChange(science) == 6 && district.GetBaseYieldChange(science) == 2
        && district.GetAdjacencyYieldModifier(science) == 100, "three independent yield arrays");
    district.ChangeBaseYieldChange(gold, std::numeric_limits<Index>::max());
    district.ChangeBaseYieldChange(gold, 1);
    Check(district.GetBaseYieldChange(gold) == std::numeric_limits<Index>::min(), "32-bit wrap");
    district.AddYieldAdjacencyBonusMirror(science, production);
    district.AddYieldAdjacencyBonusMirror(science, production);
    district.AddYieldAdjacencyBonusMirror(science, gold);
    Check(district.mirrors.size() == 2 && district.mirrors.front().m_iMirrorCount == 2
        && district.GetBaseYield(production) == 7 && district.GetYield(science) == 12,
        "two grants mirror just one copy of modified science adjacency");
    district.RemoveYieldAdjacencyBonusMirror(production, science);
    district.RemoveYieldAdjacencyBonusMirror(science, production);
    Check(district.mirrors.front().m_iMirrorCount == 1 && district.GetBaseYield(production) == 7,
        "missing and non-final removals preserve the mirror");
    f.neighbor(0).terrain = -1;
    Check(district.GetBaseYield(production) == 5, "mirror reads the live map");
    district.RemoveYieldAdjacencyBonusMirror(science, production);
    Check(district.mirrors.size() == 1 && district.mirrors.front().m_eYieldToGrant == GameCore::YieldTypes(gold)
        && district.GetBaseYield(production) == 1, "last grant removal erases matching pair");
}
} // namespace

int main() {
    try {
        CheckCampus();
        CheckResources();
        CheckBonuses();
        CheckCityBonuses();
        CheckDynamicTiles();
        CheckDynamicDistricts();
        CheckDistrictModifiers();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
