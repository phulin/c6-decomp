#include "construction_fixture.hpp"
#include "c6/climate.hpp"
#include "c6/district_placement.hpp"
#include "c6/fallout.hpp"

#include <array>
#include <iostream>

namespace {
using namespace c6;
namespace dp = district_placement;
namespace py = plot_yield;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    std::array<ZoningDefinition, 4> types{};
    PlayerDistrictProduction player{types, {1, 63, 25, 1}};
    DistrictProduction districts{player, yields, {}, yields.cities.front().center};
    dp::World sites{world, types};
    dp::Construction build{sites, city};
    py::DistrictState center{0, true};

    Fixture() {
        types[0].internal = true;
        types[1] = {.type = "campus", .hash = 0x71d9cd60, .cost = 63};
        types[2].cost = 25;
        city.city.population = 1;
        queue.zoning_plots.assign(4, -1);
        queue.districts_q8.assign(4, 0);
        queue.district_multipliers_q8.assign(4, 256);
        build.Bind(districts);
    }
    bool allowed(dp::Permissions flags = {}) const {
        return sites.CanHaveDistrict(p, 1, 0, flags, &city);
    }
    void add_center() {
        auto& home = yields.plots.at(districts.center);
        home.district = &center;
        home.city_id = 42;
        home.owner = 0;
    }
};

void modifiers() {
    Fixture f;
    auto& q = f.queue;
    q.SetModifierValidFeatureDistricts(1, 0);
    q.SetModifierValidFeatureDistricts(2, 0);
    q.SetModifierValidFeatureDistricts(1, 1);
    q.SetModifierValidFeatureDistricts(1, 0);
    const auto copy = q.GetModifierValidFeatureDistricts();
    check(q.GetValidFeatureForDistrict(1, 0) && !q.GetValidFeatureForDistrict(2, 1), "exact override");
    q.RemoveModifierValidFeatureDistricts(1, 0);
    check(copy.size() == 4 && q.GetModifierValidFeatureDistricts() ==
        std::vector<CityBuildQueue::FeatureOverride>{{2,0},{1,1}}, "remove all matching pairs");

    auto& player = f.player;
    player.RemoveFeatureRequiredForSpecialtyDistricts(1);
    player.AddFeatureRequiredForSpecialtyDistricts(1);
    check(!player.HasAnyRequiredFeatures(), "zero counter");
    player.AddFeatureRequiredForSpecialtyDistricts(1);
    check(player.HasAnyRequiredFeatures() && !player.HasThisRequiredFeatureForSpecialtyDistrict(1, 1),
          "requires a specialty");
    f.types[1].requires_population = true;
    check(player.HasThisRequiredFeatureForSpecialtyDistrict(1, 1) &&
          !player.HasThisRequiredFeatureForSpecialtyDistrict(-1, 1), "positive specialty override");
    f.add_center();
    check(!f.allowed({.valid_feature = true}), "player requirement outranks queue override");
    const int required[]{2};
    f.types[1].required_features = required;
    f.plot.feature = 1;
    check(f.allowed(), "player requirement replaces district list");
    player.RemoveFeatureRequiredForSpecialtyDistricts(1);
    check(!f.allowed({.valid_feature = true}), "definition requirement outranks queue");
    f.plot.feature = 2;
    check(f.allowed(), "required feature present");

    player.AddDistrictCannotBeBuiltAdjacentToCity(1);
    player.AddDistrictCannotBeBuiltAdjacentToCity(1);
    player.RemoveDistrictCannotBeBuiltAdjacentToCity(1);
    check(player.GetDistrictCannotBeBuiltAdjacentToCity(1) && !player.GetDistrictCannotBeBuiltAdjacentToCity(-1) &&
          f.sites.CanBeBuiltAdjacentToCity(1, 0) && !f.allowed(), "positive adjacency ban");
    player.RemoveDistrictCannotBeBuiltAdjacentToCity(1);
    check(f.allowed(), "ban removed");
    f.types[1].no_adjacent_city = true;
    check(f.sites.CanBeBuiltAdjacentToCity(1, 0) && !f.sites.CanBeBuiltAdjacentToCity(1, -1) &&
          !f.sites.CanBeBuiltAdjacentToCity(-1, 0) && !f.allowed(), "definition prohibition");
}

void counts() {
    Fixture f;
    auto& work = f.districts;
    py::DistrictState incomplete{1}, pillaged{2,true,true};
    DistrictWork a{incomplete, 10}, b{pillaged, 11}, internal{f.center, work.center};
    f.types[1].requires_population = true;
    f.defs.districts.at(1).replaced_by = {2};
    work.districts = {&internal, &a, nullptr, &b};
    check(a.IsSpecialty(f.player) && !b.IsSpecialty(f.player), "specialty reads district definition");
    check(work.GetNumDistricts(false,false,false,false,false) == 3 &&
          work.GetNumDistricts(true,true,false,false,false) == 1 &&
          work.GetNumDistricts(true,false,true,false,false) == 1 &&
          work.GetNumDistricts(false,false,false,true,false) == 1 &&
          work.GetNumDistricts(true,true,false,false,true) == 0, "independent filters");
    check(work.GetNumDistrictsOfType(1, false, true) == 2 && work.GetNumDistrictsOfType(1, true, true) == 1 &&
          work.GetNumDistrictsOfType(1, true, false) == 0 &&
          work.GetNumDistrictsOfType(0x71d9cd60, false, false) == 1 &&
          work.GetNumDistrictsOfType(-1, false, true) == 0, "hash and replacements");
    check(f.sites.GetNumDistrictsOfType(0, 1, true, false) == 0 &&
          f.sites.GetNumDistrictsOfType(0, 1, false, true) == 1 &&
          f.sites.GetNumDistrictsOfType(0, 2, false, true) == 0 &&
          f.sites.GetNumDistrictsOfType(0, 2, true, false) == 1, "player counts omit replacements");
    f.city.city.population = 3;
    check(work.GetNumAllowedDistricts(f.city.city, 3) == 1, "population boundary");
    f.city.city.population = 4;
    work.ChangeExtraDistricts(2);
    check(work.GetExtraDistricts() == 2 && work.GetNumAllowedDistricts(f.city.city, 3) == 4 &&
          work.GetNumAllowedDistricts(f.city.city, 0) == 1, "round up then add");
    work.ChangeExtraDistricts(-2);
    f.types[2].requires_population = true;
    work.districts = {&b};
    check(!f.allowed(), "one per city counts replacements");
    f.defs.districts[1].replaced_by.clear();
    f.city.city.population = 3;
    check(f.allowed() && !f.queue.CanZone(1, f.p->index) && !f.queue.CanZoneFront(1, f.p->index),
          "pillaged specialty counts against the queue cap");
    f.city.city.population = 4;
    check(f.queue.CanZone(1, f.p->index) && f.queue.CanZoneFront(1, f.p->index), "live population unlock");
    const int exclusive[]{3}, table[]{0, 1, 2, 2};
    f.types[1].exclusive = exclusive;
    f.player.build_districts = table;
    check(!f.allowed(), "exclusion resolves the player's replacement");
    f.types[1].exclusive = {};
    f.types[1].one_per_city = false;
    f.types[1].max_per_player = 2;
    work.districts.clear();
    auto& second = f.cities.players[0].cities.try_emplace(43, WorkerCityID{0,43},
        f.grants.State(0).religion).first->second;
    DistrictProduction another{f.player, f.yields, {&a}};
    dp::Construction site{f.sites, second};
    site.Bind(another);
    check(!f.allowed() && f.queue.CanZone(1, f.p->index, true), "map rejects prior instance in another city");
    f.types[1].max_per_player = 1;
    check(!f.queue.CanZone(1, f.p->index, true), "queue compares actual numeric limit");
    const int replacements[]{0, 1, 1, 3};
    f.player.build_districts = replacements;
    check(f.player.district_count(2) == 1 && f.sites.GetNumDistrictsOfType(0, 2, true, true) == 0,
          "production stats include replacements, map checks exact type");
}

void ownership() {
    Fixture f;
    auto& w = f.sites;
    check(f.allowed() && !w.CanHaveDistrict(nullptr, 1, 0, {}, &f.city) &&
          !w.CanHaveDistrict(f.p, -1, 0, {}, &f.city), "plot and definition");
    f.plot.owner = -1;
    f.plot.city_id = UINT32_MAX;
    check(!f.allowed() && f.allowed({.potential = true}) && w.CanHaveDistrict(f.p, 1, 0, 42) &&
          w.CanHaveDistrict(f.p, 1, 0, 0x1002a) && !w.CanHaveDistrict(f.p, 1, 0, 43) &&
          !w.CanHaveDistrict(f.p, 1, -1, 42), "potential placement with owner slot lookup");
    f.plot.owner = 0;
    f.plot.city_id = 43;
    check(!w.CanHaveDistrict(f.p, 1, 0, 42) && w.CanHaveDistrict(f.p, 1, 0, {}, nullptr), "foreign city");
    f.plot.city_id = 42;
    f.city.identity.location = {2,6};
    check(!f.allowed(), "outside radius");
    f.city.identity.location = {3,6};
    check(f.allowed(), "inclusive radius");
    f.plot.district = &f.center;
    check(!f.allowed(), "city center");
    f.plot.district = nullptr;
    f.tile.national_park = true;
    check(!f.allowed(), "protected");
    f.tile.national_park = false;
    f.plot.wonder = 0;
    check(f.allowed(), "unfinished wonder");
    f.city.buildings.SetBuildingLocation(0, f.p->index);
    check(!f.allowed(), "finished wonder");
    f.plot.wonder = -1;
    f.plot.resource = 0;
    check(!f.allowed({.harvest = true}), "no harvest row");
    f.defs.conditions.push_back(py::Condition{400, true});
    check(f.allowed(), "hidden resource");
    f.viewer.unlocked[0] = true;
    check(!f.allowed(), "revealed resource");
    f.builder.harvestable.insert(0);
    check(f.allowed({.harvest = true}), "visible harvest");
    f.plot.improvement = 1;
    check(!f.allowed({.harvest = true}), "permanent improvement");
    f.world.removable_improvements.insert(1);
    f.plot.resource = -1;
    f.plot.feature = 0;
    check(!f.allowed({.remove_feature = true}), "non-removable feature");
    w.valid_district_placement.insert(0);
    check(f.allowed(), "valid XP2 feature");
    f.plot.impassable = true;
    const int valid[]{0};
    f.types[1].valid_terrains = valid;
    check(!f.allowed(), "terrain list cannot bypass impassability");
    f.plot.impassable = false;
    f.tile.mountain = true;
    check(!f.allowed(), "mountain");
    f.tile.mountain = false;
    f.plot.terrain = 1;
    check(!f.allowed(), "land district on water");
    f.types[1].coast = true;
    f.world.shallow_terrains.insert(1);
    check(!f.allowed(), "terrain list");
    f.types[1].valid_terrains = {};
    f.types[1].adjacent_land = true;
    for (int d = 0; d < 6; ++d) f.other(d).terrain = 1;
    check(!f.allowed(), "no adjacent land");
    f.other(2).terrain = 0;
    check(f.allowed(), "shallow and adjacent");
    f.plot.terrain = 2;
    check(!f.allowed(), "deep water");
}

void repair() {
    Fixture f;
    py::DistrictState state{1};
    DistrictWork current{state, f.p->index};
    f.districts.districts.push_back(&current);
    f.plot.district = &state;
    f.plot.resource = 1;
    f.types[1].max_per_player = 1;
    check(f.allowed(), "unfinished skips resource and cap");
    f.plot.feature = 1;
    check(!f.allowed(), "unfinished still checks feature");
    state.complete = true;
    check(!f.allowed(), "intact district");
    state.pillaged = true;
    check(f.allowed() && !f.sites.CanHaveDistrict(f.p, 2, 0, {}, &f.city) &&
          !f.sites.CanHaveDistrict(f.p, 1, 0, {}, nullptr), "matching repair");
    f.plot.owner = 1;
    check(!f.allowed({.potential = true}), "repair checks full city identity");
    f.plot.owner = 0;
    ResourceClimate resources{};
    climate::Manager climate{resources};
    f.world.climate = &climate;
    climate.lowlands.push_back({0, f.p->index, true});
    check(!f.allowed() && !f.queue.CanZoneFront(1, f.p->index), "live flood blocks repair");
    climate.lowlands.clear();
    world::Fallout fallout{f.map};
    fallout.OnMapInitialized();
    f.world.fallout = &fallout;
    fallout.SetFalloutTurnsRemaining(f.p->index, 1);
    fallout.SetFalloutPreventsWork(f.p->index, true);
    check(f.allowed() && !f.queue.CanZone(1, f.p->index) && f.queue.CanZoneFront(1, f.p->index),
          "public admission adds contamination gate to map repair");
    f.plot.district = nullptr;
    f.plot.feature = f.plot.resource = -1;
    f.districts.districts.clear();
    check(!f.allowed(), "fallout prevents new work");
}

void water() {
    Fixture f;
    f.types[1].aqueduct = true;
    check(!f.allowed(), "aqueduct needs its own city center");
    f.add_center();
    const auto facing = f.map.GetDirectionToPlot(f.p->index, f.districts.center);
    const auto other = (facing + 1) % 6;
    f.sites.river_crossing = [&](int, int d) { return d == facing; };
    check(!f.allowed(), "river toward center excluded");
    f.sites.river_crossing = [&](int plot, int d) { return plot == f.p->index && d == other; };
    check(f.allowed(), "river on another edge");
    f.sites.river_crossing = {};
    auto& tile = f.builder.tiles.at(f.neighbor(other)->index);
    tile.mountain = true;
    check(f.allowed(), "mountain");
    tile.mountain = false;
    f.defs.features[1].hash = 0x621f53a3;
    f.other(other).feature = 1;
    check(f.allowed(), "feature by hash");
    f.other(other).feature = -1;
    f.other(other).terrain = 1;
    f.cities.plots[f.neighbor(other)->index].landmass = 7;
    f.cities.landmass_sizes[7] = 9;
    check(f.allowed(), "lake");
    f.cities.landmass_sizes[7] = 10;
    check(!f.allowed(), "large water body");

    Fixture c;
    auto& w = c.sites;
    check(w.GetCanalDistrict() == -1 && !w.CanHaveCanal(c.p, nullptr, false), "no canal row");
    c.types[1].canal = c.types[2].canal = true;
    const int order[]{-1,2,1};
    w.expansion_order = order;
    check(w.GetCanalDistrict() == 2, "first resolved XP2 canal");
    w.expansion_order = {};
    c.types[2].canal = false;
    c.world.shallow_terrains.insert(1);
    c.other(0).terrain = 1;
    check(w.GetCanalDistrict() == 1 && !c.allowed() && w.CanHaveCanal(c.p, c.neighbor(3), false),
          "second connection supplied by wonder");
    c.other(3).terrain = 1;
    check(w.CanHaveCanal(c.p, nullptr, false) && c.allowed(), "separate water groups");
    c.other(1).terrain = c.other(2).terrain = 1;
    check(!c.allowed(), "single contiguous water group");
    c.other(1).terrain = c.other(2).terrain = 0;
    w.hill_terrains.insert(0);
    check(!c.allowed(), "hill terrain");
    w.hill_terrains.clear();
    py::DistrictState canal{1};
    c.other(4).district = &canal;
    check(!c.allowed(), "unfinished adjacent canal");
    c.other(4).district = nullptr;
    c.plot.district = &canal;
    check(!w.CanHaveCanal(c.p, nullptr, false) && w.CanHaveCanal(c.p, nullptr, true),
          "existing site permitted on resume");
    c.plot.feature = 1;
    check(!w.CanHaveCanal(c.p, nullptr, true), "canal independently checks removal");
    w.valid_district_placement.insert(1);
    c.plot.resource = 0;
    check(!w.CanHaveCanal(c.p, nullptr, true), "canal requires harvest");
    c.builder.harvestable.insert(0);
    check(w.CanHaveCanal(c.p, nullptr, true), "canal feature and resource permissions");
}

void rivers() {
    Fixture f;
    const int plot = f.p->index;
    const int other = f.neighbor(0)->index;
    f.types[1].one_per_river = true;
    py::River river{4, {plot, other}}, empty{7};
    map_turn::RiverManager manager{f.yields, {&river, &empty}};
    map_turn::RiverDataModel model{manager.rivers};
    f.sites.rivers = &manager;
    check(model.GetRiverForFloodplain(plot) == 4 && model.CanBeFlooded(plot) &&
          !model.CanBeFlooded(-1) && manager.GetRiverForFloodplain(-1) == -1, "floodplain lookup");
    river.edges = {{plot,plot},{other,-1}};
    check(model.GetRiverEdgesAtPlot(plot) == 1 && model.GetRiverEdgesAtPlot(-1) == 0 &&
          !f.allowed() && f.sites.CanHaveDistrict(f.p, 1, 0, {}, nullptr), "edge counted once, city gate");
    river.edges.push_back({other,plot});
    check(manager.GetRiverEdgesAtPlot(plot) == 2 && f.allowed(), "two edges");
    int owner = 123;
    check(!model.HasDistrictOnFloodplain(f.yields, 1, 8, true, -1, owner) && owner == 123 &&
          model.HasDistrictOnFloodplain(f.yields, 1, 7, true, -1, owner) && owner == 123,
          "missing versus non-floodable river, output preserved");
    py::DistrictState dam{1};
    f.other(0).district = &dam;
    f.other(0).owner = 1;
    check(!manager.HasDistrictOnFloodplain(1, 4, true, -1, owner) && owner == 123 &&
          manager.HasDistrictOnFloodplain(1, 4, false, -1, owner) && owner == 1 && f.allowed(),
          "foreign unfinished district");
    dam.complete = true;
    check(!f.allowed(), "operational foreign district");
    dam.pillaged = true;
    check(f.allowed(), "foreign pillaged district");
    f.other(0).owner = 0;
    check(!f.allowed(), "own pillaged district");
    f.other(0).district = nullptr;
    dam.complete = dam.pillaged = false;
    f.plot.district = &dam;
    check(f.allowed(), "same unfinished dam");
}

void setter() {
    Fixture f;
    auto& w = f.sites;
    std::vector<int> calls;
    f.plot.improvement = 2;
    f.plot.pillaged = true;
    const auto index = f.p->index;
    f.builder.destroyed = [&](const auto&, int, int type, bool pillaged) {
        check(type == 2 && !pillaged && f.plot.district, "clear improvement after placing");
        calls.push_back(1);
    };
    w.award_create_yield = [&](int player, int district, int improvement, int plot) {
        check(player == 0 && district == 1 && improvement == 2 && plot == index && f.plot.improvement == -1,
              "award uses prior improvement");
        calls.push_back(2);
    };
    check(!w.SetDistrictType(f.p, 1, 1) && f.plot.improvement == 2 && !f.plot.district, "foreign rejection");
    f.plot.city_id = 43;
    check(!w.SetDistrictType(f.p, 1, 0) && calls.empty(), "unknown city");
    f.plot.city_id = 42;
    check(w.SetDistrictType(6,6,1,0) && w.SetDistrictType(f.p, 1, 1) && calls == std::vector{1,2},
          "unchanged returns before owner check");
    check(f.districts.districts.size() == 1 && f.plot.district == &f.districts.districts[0]->state &&
          f.yields.cities.front().districts.front() == f.plot.district &&
          f.cities.plots[index].district == 1, "shared district views");
    w.DestroyDistrict(f.p->location);
    check(!f.plot.district && f.districts.districts.empty() && w.placed.empty() &&
          f.yields.cities.front().districts.empty() && f.cities.plots[index].district == -1,
          "remove all references");
    w.award_create_yield = {};
    check(w.SetDistrictType(f.p, 1, 0) && w.SetDistrictType(f.p, 2, 0) &&
          f.districts.districts.size() == 1 && f.plot.GetDistrictType() == 2 &&
          w.SetDistrictType(f.p, -1, -1) && !f.plot.district, "replace then destroy without owner");
}

void production() {
    Fixture f;
    auto& q = f.queue;
    const auto index = f.p->index;
    CityBuildOperation operation;
    BuildRequest request;
    check(operation.MakeDistrict(1, index, request), "district request");
    f.types[1].model = 0;
    f.types[1].parameter = 7;
    f.plot.feature = f.cities.plots[index].feature = 1;
    f.plot.resource = 0;
    f.tile.resource_count = 2;
    f.builder.harvestable.insert(0);
    check(!f.build.Allows(1, index) && !q.CanZone(1, -1) && !q.CanZoneFront(1, index) &&
          q.CanZone(1, -1, true) && !operation.Start(q, request) && !q.Front() &&
          !q.HasDistrictBeenPlaced(1) && !f.plot.district && f.plot.resource == 0 && f.plot.feature == 1,
          "reject without consuming the resource or inserting an order");
    q.SetModifierValidFeatureDistricts(1, 1);
    check(f.build.Allows(1, -1) && f.build.Probe(1, index).without_feature_removal, "queue override");
    q.RemoveModifierValidFeatureDistricts(1, 1);
    f.cities.features[1].removable = true;
    f.world.chop_rules[0] = {{1, true}};
    check(!q.CanZone(1, -1) && !f.sites.CanHaveDistrict(f.p, 1, 0, 42), "chop ban remains binding");
    f.world.chop_rules.clear();
    auto conditions = f.build.Probe(1, index);
    check(conditions.allowed && !conditions.without_feature_removal && !conditions.without_harvest &&
          q.CanZone(1, -1) && operation.CanStart(q, request), "separate clearing probes");
    f.districts.started = [&](int type) {
        check(type == 1 && f.plot.feature == -1 && f.cities.plots[index].feature == -1 &&
              f.plot.resource == -1 && !f.tile.resource_count && q.GetZoningPlot(1) == index,
              "clear map before start signal");
    };
    check(operation.Start(q, request) && f.plot.district && !f.plot.IsDistrictComplete() &&
          f.districts.GetDistrict(1)->GetCost() == 63 && f.player.GetCost(1) == 70 && q.CanZoneFront(1, index) &&
          !q.CanZoneFront(1, index + 1), "placed and locked to site");
    check(q.AddProgress({}, 16641, 16385, true) && f.plot.IsDistrictComplete() && !q.Front() &&
          q.GetZoningPlot(1) == -1 && q.previous_type_hash == 0x71d9cd60 && q.overflow_q8 == 257 &&
          !q.CanZone(1, index), "completion updates shared state and overflow");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no RNG consumption");
}

} // namespace

int main() {
    try {
        modifiers();
        counts();
        ownership();
        repair();
        water();
        rivers();
        setter();
        production();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}
