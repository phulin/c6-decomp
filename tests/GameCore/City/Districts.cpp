#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <array>
#include <iostream>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
namespace dp = DistrictConstruction;
namespace py = PlotYield;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : Test::ConstructionFixture {
    std::array<ZoningDefinition, 4> types{};
    GameCore::Player::Districts player{types, {1, 63, 25, 1}};
    GameCore::City::Districts districts{player, yields, {}, yields.cities.front().center};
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
        std::vector<GameCore::City::BuildQueue::FeatureOverride>{{2,0},{1,1}}, "remove all matching pairs");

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
    ProductionDiagnostics diagnostics;
    ZoningResults results;
    check(!f.queue.CanZone(1, f.p->index, false, &diagnostics) &&
          std::get<ProductionDiagnostics::Messages>(diagnostics.values.at(ProductionDiagnostics::failure)).front()
              == ProductionDiagnostic{"LOC_DISTRICT_ZONE_POPULATION_TOO_LOW_SHORT",{4}} &&
          !f.queue.CanZoneFront(1, f.p->index, &results) && results.population == 6 && !results.blocked,
          "public admission and the queued check report different population thresholds");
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
    GameCore::City::Districts another{f.player, f.yields, {&a}};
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

void front_results() {
    Fixture f;
    auto& work = f.districts;
    auto& queue = f.queue;
    const auto plot = f.p->index;
    ZoningResults out;
    queue.effects.delayed_death = true;
    check(!queue.CanZoneFront(1, plot, &out) && !out.blocked && !out.population &&
          out.civic == -1 && out.technology == -1, "delayed death is silent");
    queue.effects.delayed_death = false;
    check(!queue.CanZoneFront(0, plot, &out) && out.blocked, "internal district result");
    out = {};
    f.player.owner = &f.game.players[0];
    f.types[1].technology = 10;
    f.types[1].civic = 11;
    f.types[1].requires_population = true;
    f.city.city.population = 0;
    f.sites.population_per = 4;
    f.tile.mountain = true;
    check(!queue.CanZoneFront(1, plot, &out) && out.blocked && out.technology == 10 &&
          out.civic == 11 && out.population == 4, "aggregate front requirements before checking site");
    f.city.city.population = 1;
    out = {};
    check(!queue.CanZoneFront(1, plot, &out, {true,false,true}) && out.civic == 11 &&
          out.technology == -1 && !out.blocked, "only civic required");
    out = {};
    check(!queue.CanZoneFront(1, plot, &out, {false,true,true}) && out.technology == 10 &&
          out.civic == -1 && !out.blocked, "only technology required");
    check(queue.CanZoneFront(0x71d9cd60, plot, &out, {true,true,true}) && out.technology == 10 &&
          !out.resumed, "bypass leaves untouched fields alone");
    work.has_build_location = [](int index) { return index != 1; };
    check(!queue.CanZoneFront(1, -1, &out, {true,true,true}) && out.blocked,
          "external location result only when no plot supplied");
    out = {};
    queue.SetZoningPlot(1, plot);
    check(!queue.CanZoneFront(1, plot, &out) && !out.blocked, "orphaned zoning rejects silently");
    py::DistrictState state{1};
    DistrictWork district{state, plot};
    work.districts.push_back(&district);
    check(!work.IsComplete(nullptr) && !work.IsComplete(&district) &&
          queue.CanZoneFront(1, -1, &out) && out.resumed, "unfinished bypasses location search");
    out = {};
    check(!queue.CanZoneFront(1, plot+1, &out) && out.blocked && out.already_built,
          "different zoning location");
    state.complete = true;
    state.pillaged = true;
    f.tile.fallout = true;
    auto& units = f.grants.occupants;
    units.AddUnit({PlayerTypes(2), 1, ComponentID::UNIT}, f.p->location, 1, f.map);
    units.AddUnit({PlayerTypes(1), 2, ComponentID::UNIT}, f.p->location, 0, f.map);
    f.sites.at_war = [](int owner, int unit) { return owner == 0 && unit == 2; };
    out = {};
    check(work.IsComplete(&district) && queue.CanZoneFront(1, plot, &out) && out.contaminated &&
          out.resumed && !out.occupied, "fallout and enemy on another layer");
    units.AddUnit({PlayerTypes(2), 3, ComponentID::UNIT}, f.p->location, 0, f.map);
    out = {};
    check(!queue.CanZoneFront(1, plot, &out) && out.occupied && !out.blocked &&
          !out.contaminated && !out.resumed, "enemy on layer zero precedes fallout");
    state.pillaged = false;
    out = {};
    check(!queue.CanZoneFront(1, plot, &out) && out.blocked && out.already_built && !out.occupied,
          "intact district precedes enemy");
}

void public_admission() {
    Fixture f;
    auto& work = f.districts;
    auto& queue = f.queue;
    const auto plot = f.p->index;
    f.player.banned_districts = {2,1};
    check(f.player.IsCityProductionBanned(1) && !f.player.IsCityProductionBanned(0) &&
          !queue.CanZone(0x71d9cd60, plot, true) && queue.CanZoneFront(1, plot),
          "public production ban applies after resolving district hash");
    f.player.banned_districts.clear();
    check(queue.CanZone(0x71d9cd60, plot), "unbanned hash");

    py::DistrictState first{1,true}, broken{1,true,true}, other{2,true,true};
    DistrictWork a{first,plot+1}, b{broken,plot}, c{broken,plot+2}, d{other,plot+3};
    work.districts = {&a, nullptr, &d, &b, &c};
    for (auto* district : work.districts) {
        if (district) check(f.player.Add(*district), "register city district");
        f.city.districts.ids.push_back(district ? district->GetID() : UINT32_MAX);
    }
    const auto pillaged = work.GetMatchPillaged();
    check(!pillaged(nullptr) && !pillaged(&a) && pillaged(&b) &&
          work.GetNext(1, pillaged, 0) == &b && work.GetNext(1, pillaged, 1) == &c &&
          !work.GetNext(1, pillaged, 2) && !work.GetNext(0x71d9cd60, pillaged, 0),
          "only matching exact types consume ordinals, unresolved references skipped");
    check(queue.CanZone(1, plot), "first pillaged instance takes precedence over first complete match");
    std::vector<int> calls;
    work.flooded = [&](int id) { calls.push_back(id); return false; };
    work.fallout_turns = [&](int id) { calls.push_back(id); return id == plot ? 7 : 3; };
    work.blocked_location = [&](int id) { calls.push_back(id); return false; };
    using D = ProductionDiagnostics;
    D diagnostics;
    check(queue.CanZone(1, plot, true, &diagnostics) && calls == std::vector{plot,plot,plot} &&
          diagnostics.values.empty(), "preview samples hazards and canal before returning");
    calls.clear();
    check(!queue.CanZone(1, plot, false, &diagnostics) && calls == std::vector{plot,plot,plot,plot+1} &&
          std::get<D::Messages>(diagnostics.values.at(D::failure)) ==
              D::Messages{{"LOC_DISTRICT_REPAIR_LOCATION_CONTAMINATED",{3}}},
          "contamination gates on repair, diagnostics read first matching instance");
    work.blocked_location = {};
    work.fallout_turns = {};
    f.world.definitions[0].canal = f.world.definitions[1].canal = true;
    auto& adjacent = f.other(0);
    adjacent.owner = 0;
    adjacent.city_id = 42;
    adjacent.wonder = 0;
    check(!f.sites.IsAdjacentToCanalWonder(f.p->location, false), "last canal building wins");
    adjacent.wonder = 1;
    check(!queue.CanZone(1, plot, true) && !queue.CanZone(1, plot) &&
          f.sites.IsAdjacentToCanalWonder(f.p->location, false), "unfinished canal blocks preview and repair");
    f.city.buildings.entries.resize(2);
    f.city.buildings.entries[1].location = f.neighbor(0)->index;
    f.other(1).owner = 1;
    f.other(1).wonder = 1;
    check(f.sites.IsAdjacentToCanalWonder(f.p->location, true) && queue.CanZone(1, plot),
          "stop at first owned matching neighbor regardless of completion");
}

void site_diagnostics() {
    Fixture f;
    auto& q = f.queue;
    using D = ProductionDiagnostics;
    D out;
    auto prepare = [&](int n) {
        const auto id = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.city, n)->index;
        auto& tile = f.yields.plots.at(id);
        tile.terrain = 0;
        tile.owner = 0;
        tile.city_id = 42;
        return static_cast<unsigned>(id);
    };
    const auto a = prepare(1), b = prepare(2), c = prepare(3), d = prepare(5), e = prepare(6);
    f.builder.tiles.at(c).mountain = true;
    f.builder.tiles.at(e).mountain = true;
    f.yields.plots.at(d).feature = 1;
    f.cities.features[1].removable = true;
    f.processor.players[0].valid = true;
    f.game.players[0].chop_behaviors = {{1, true, -1, 0}};
    check(q.CanZone(1, -1, false, &out) && out.values.size() == 3 &&
          std::get<D::Plots>(out.values.at(D::mountains)) == D::Plots{c,e} &&
          std::get<D::Plots>(out.values.at(D::potential_sites)) == D::Plots{d} &&
          std::get<D::Plots>(out.values.at(D::valid_sites)) == D::Plots{a,b},
          "scan emits disjoint vectors in city order");
    f.yields.plots.at(a).owner = -1;
    f.plot.feature = 1;
    out = {};
    check(!q.CanZone(1, -1, false, &out) && !out.values.contains(D::valid_sites) &&
          std::get<D::Plots>(out.values.at(D::potential_sites)) == D::Plots{b,d} &&
          std::get<D::Messages>(out.values.at(D::failure)) ==
              D::Messages{{"LOC_DISTRICT_ZONE_NO_SUITABLE_LOCATION"}},
          "potential sites retained on failure");
    out = {};
    check(!q.CanZone(1, b, false, &out) && out.values.empty(), "explicit rejected site is silent");
    f.game.players[0].chop_behaviors.clear();
    f.plot.improvement = 3;
    f.world.removable_improvements.insert(3);
    f.plot.resource = 0;
    f.builder.harvestable.insert(0);
    f.districts.has_feature_removal = [](int) { return false; };
    f.districts.builder_cost = [] { return 11; };
    f.districts.production_yield_q8 = [] { return 4*256; };
    CityBuildOperation operation;
    BuildRequest request;
    const D::Messages expected{
        {"LOC_DISTRICT_ZONE_WILL_REMOVE_FEATURE",{1}},
        {"LOC_DISTRICT_ZONE_WILL_HARVEST_RESOURCE",{0}},
        {"LOC_DISTRICT_ZONE_WILL_REMOVE_IMPROVEMENT",{3}},
        {"LOC_DISTRICT_ZONE_WILL_COST_EXTRA_PRODUCTION",{1,5}}};
    check(operation.MakeDistrict(1, b, request) && operation.CanStart(q, request, false, &out) &&
          std::get<D::Messages>(out.values.at(D::warning)) == expected &&
          q.GetTurnsLeft({ProductionKind::district,1}, {}, 4*256, 0, 1) == 17 &&
          f.plot.improvement == 3 && f.plot.feature == 1 && f.plot.resource == 0 && !q.Front(),
          "explicit site warnings include extra turns and half builder cost without mutation");
    q.SetModifierValidFeatureDistricts(1,1);
    out = {};
    check(q.CanZone(1, b, false, &out) &&
          std::get<D::Messages>(out.values.at(D::warning)).size() == 2,
          "keeping feature suppresses feature and surcharge");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "diagnostics preserve both RNG streams");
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
    GameCore::Map::Terrain::Manager coastManager{&f.map};
    GameCore::Game::Climate::Manager climate{resources};
    climate.BindTerrain(coastManager);
    f.world.climate = &climate;
    coastManager.EditCoastalLowlands().EditList().push_back({0, f.p->index, true});
    check(!f.allowed() && !f.queue.CanZoneFront(1, f.p->index), "live flood blocks repair");
    coastManager.EditCoastalLowlands().EditList().clear();
    GameCore::Game::Fallout::Manager fallout{f.map};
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
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    Harvest::World harvest{f.builder, sight};
    GameCore::Map::Terrain::Builder terrain{harvest, f.world};
    f.cities.terrain_builder = &terrain;
    for (auto& plot : f.yields.plots) plot.terrain = 0;
    terrain.SetWOfRiver(*f.neighbor(facing), true, 0);
    check(terrain.edges.at(f.p->index).IsRiverCrossing(facing) && !f.allowed(), "river toward center excluded");
    terrain.SetWOfRiver(*f.p, true, 0);
    check(f.allowed() && f.queue.CanZone(1, f.p->index), "east bank supplies aqueduct");
    terrain.SetWOfRiver(*f.p, false, -1);
    check(!f.allowed() && !f.queue.CanZone(1, f.p->index), "removing the usable edge invalidates the site");
    terrain.SetNWOfRiver(*f.neighbor(5), true, 1);
    check(f.allowed(), "crossing stored on northwest neighbor supplies aqueduct");
    terrain.SetNWOfRiver(*f.neighbor(5), false, -1);
    terrain.SetWOfRiver(*f.neighbor(facing), false, -1);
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
    GameCore::Map::River::Instance river{4, {plot, other}}, empty{7};
    GameCore::Map::River::Manager manager{f.yields, {&river, &empty}};
    GameCore::Map::River::RiverDataModel model{manager.rivers};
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

void city_roster() {
    Fixture f;
    f.processor.players[0].valid = true;
    f.build.Bind(f.districts);
    auto& roster = f.city.districts;
    auto& owner = f.game.players[0];
    check(roster.GetPlayer() == &owner && roster.EditPlayer() == &owner &&
          &roster.GetOwnerDistricts() == &f.player && &roster.EditOwnerDistricts() == &f.player &&
          owner.GetDistricts() == &f.player && &f.player.GetPlayer() == &owner, "live player binding");
    check(roster.Begin() == roster.End() && roster.begin() == roster.end() &&
          !roster.GetDistrictByIndex(0) && !roster.EditDistrictByIndex(UINT32_MAX), "empty roster");
    const auto* other = f.neighbor(0);
    f.other(0).owner = 0;
    f.other(0).city_id = 42;
    int slot = 9;
    f.sites.register_district = [&](int, DistrictWork& work) { work.id = 0x70000 + slot; slot = 1; };
    auto* a = f.build.Create(6, 6, 1, true, false);
    auto* b = f.build.Create(other->location, 2, false, false);
    check(a && b && f.player.Begin()->second == b && roster.GetList() == std::vector<unsigned>{0x70009,0x70001} &&
          std::vector<unsigned>(roster.Begin(), roster.End()) == roster.GetList() &&
          std::vector<unsigned>(roster.begin(), roster.end()) == roster.GetList() &&
          f.cities.plots[f.p->index].district_id == 0x70009, "creation order independent of slot order");
    f.districts.extra_districts = 4;
    roster.InitializeLists();
    check(roster.GetList().size() == 2 && f.districts.extra_districts == 4, "definition query preserves state");
    roster.Initialize(f.city, f.cities);
    check(&roster.GetCity() == &f.city && &roster.EditCity() == &f.city &&
          f.districts.extra_districts == 0 && roster.GetList().size() == 2, "initialize only resets bonus");
    check(roster.Find(9) == a && roster.GetDistrictByID(0xfff00001) == b &&
          roster.EditDistrictByID(0x40009) == a && !roster.Find(UINT32_MAX) && !roster.EditDistrictByID(2) &&
          roster.GetDistrictByIndex(0) == a && roster.EditDistrictByIndex(1) == b &&
          !roster.GetDistrictByIndex(2) && !roster.EditDistrictByIndex(2), "bounds and stale generations");
    py::DistrictState state{1};
    DistrictWork sibling{state, 10};
    check(f.player.AddAt(0x90004, sibling) == &sibling && roster.GetDistrictByID(4) == &sibling &&
          roster.Find(0x20004) == &sibling && roster.EditDistrictByID(4) == &sibling,
          "ID lookup does not require city membership");
    check(f.sites.GetNumDistrictsOfType(0, 1, true, true) == 2,
          "player count includes registered districts outside the city projection");
    f.plot.city_id = UINT32_MAX;
    f.cities.plots[f.p->index].SetDistrict(0x10009);
    check(f.sites.EditDistrictAt(f.p->location) == a && f.sites.EditDistrictAt(unsigned(f.p->index)) == a &&
          !f.sites.EditDistrictAt(UINT32_MAX), "plot lookup resolves the player slot without the city");
    check(f.sites.EditDistrict({PlayerTypes(0), 9, ComponentID::CITY}) == a && !f.sites.EditDistrict({PlayerTypes(-1), 9, ComponentID::DISTRICT}) &&
          !f.sites.EditDistrict({PlayerTypes(0), UINT32_MAX, ComponentID::DISTRICT}) && f.sites.EditDistrict(0, 0xff010001) == b &&
          !f.sites.EditDistrict(1, 1) && !f.sites.EditDistrict(0, 3) && !f.sites.EditDistrict(65, 9),
          "district slot lookup ignores component type and generation but requires a valid player");
    const auto location = f.p->location;
    check(!f.sites.GetDefensibleDistrict(PlotCoord::Default()) && !f.sites.GetDefensibleDistrict(location),
          "invalid plot and nondefensible district");
    a->combat->garrison_max = 100;
    check(f.sites.GetDefensibleDistrict(location) == a, "current district slot independent of generation");
    a->state.pillaged = true;
    check(!f.sites.GetDefensibleDistrict(location), "pillaged district cannot defend");
    a->state.pillaged = false;
    a->combat->garrison_max = 0;
    f.cities.plots[f.p->index].SetDistrict(3);
    check(!f.sites.GetDefensibleDistrict(location), "unoccupied player slot");
    f.cities.plots[f.p->index].SetDistrict(0x10009);
    f.plot.city_id = 42;
    roster.ids.insert(roster.ids.begin(), 0x20003);
    check(!roster.GetDistrictByIndex(0) && !roster.EditDistrictByIndex(0) &&
          roster.EditDistrict(0x71d9cd60) == a && !roster.EditDistrict(-1) && !roster.EditDistrict(3),
          "type edit skips unresolved references and resolves hashes");
    const auto every = [](const DistrictWork*) { return true; };
    check(f.districts.size() == 3 && f.districts.GetNext(every, 0) == a &&
          f.districts.EditNext(2, 0) == b && f.player.FindCityConstructing(2) == f.city.key.id &&
          f.player.FindCityConstructing(1) == UINT32_MAX, "live city ID order skips holes");
    roster.ids[0] = 0xabcd0001;
    check(f.districts.GetNext(every, 0) == b && f.districts.EditNext(2, 1) == b &&
          f.districts.GetNext(2, every, 1) == b && f.districts.EditNext(every, 1) == a &&
          f.districts.GetNext(2, 0) == b, "resolve current player slot for each city ID");
    roster.ids[0] = 0x20003;
    roster.RemoveDistrict(3);
    roster.RemoveDistrict(nullptr);
    f.sites.DestroyDistrict(f.p->location);
    check(!roster.Find(9) && roster.GetList() == std::vector<unsigned>{0x20003,0x70001} &&
          f.cities.plots[f.p->index].district_id == UINT32_MAX && !f.gameplay.calls,
          "exact ID removed before recycling");
}

void district_removal() {
    Fixture f;
    auto& q = f.queue;
    auto& roster = f.city.districts;
    const auto index = f.p->index;
    std::array<BuildingDefinition,4> definitions{};
    definitions[1].rules.prerequisite_district = 1;
    definitions[2].rules.prerequisite_district = 2;
    BuildingProduction production{definitions};
    q.effects.buildings = &production;
    q.construction_plots.assign(4, -1);
    f.city.buildings.entries.resize(4);
    check(q.GetRequiredDistrict(1) == 1 && q.GetRequiredDistrict(0) == -1 &&
          q.GetRequiredDistrict(8) == -1, "missing definition or prerequisite");
    auto* complete = f.build.Create(f.p->location, 1, true, false);
    const auto reset = [&] {
        q.buildings_q8.assign(4, 37);
        q.SetConstructionPlot(0, index);
        q.SetConstructionPlot(1, index+1);
        q.SetConstructionPlot(2, index+1);
        q.entries = {{{ProductionKind::building,0}},{{ProductionKind::building,1}},{{ProductionKind::building,2}}};
    };
    reset();
    q.RemoveDistrictBuildings(nullptr);
    q.RemoveDistrictBuildings(complete);
    check(q.GetSize() == 2 && q.GetConstructionPlot(0) == -1 && q.buildings_q8[0] == 0 &&
          q.buildings_q8[1] == 37, "plot-specific building cancellation");
    q.RemoveDistrictDependentBuildings(1);
    check(q.GetSize() == 1 && q.GetConstructionPlot(1) == -1 && q.buildings_q8[1] == 0 &&
          q.buildings_q8[2] == 37 && q.buildings_q8[3] == 37, "cancel dependent building on other plot");
    CityTransfer::CityRules rules;
    reset();
    q.SetZoningPlot(1, index);
    q.districts_q8[1] = 18;
    rules.RemoveDistrict(f.city, complete);
    rules.OnDistrictRemoved(f.city, nullptr);
    check(q.GetSize() == 3 && q.GetZoningPlot(1) == index, "completed district ignored by unfinished remover");
    rules.OnDistrictRemoved(f.city, complete);
    check(q.GetSize() == 1 && q.GetZoningPlot(1) == -1 && !q.districts_q8[1] && roster.Find(0) == complete,
          "completed removal notification only updates queue");
    reset();
    for (int i : {0,1}) f.city.buildings.SetBuildingLocation(i, index);
    f.city.buildings.SetBuildingLocation(2, index+1);
    int removed = 0;
    f.world.report_destroy = [&](auto&, auto& district) {
        check(!f.city.buildings.HasBuilding(0) && !f.city.buildings.HasBuilding(1) &&
              f.city.buildings.HasBuilding(2) && q.GetSize() == 1 && district.IsMarkedForDelete(),
              "buildings and orders gone before completed destruction");
        ++removed;
    };
    roster.RemoveDistrict(0x71d9cd60);
    check(removed == 1 && roster.GetList().empty() && !f.plot.district && !f.player.GetCount(),
          "completed type removal releases slot");
    auto* unfinished = f.build.Create(f.p->location, 1, false, false);
    q.SetZoningPlot(1, index);
    q.districts_q8[1] = 11;
    q.entries = {{{ProductionKind::district,1}},{{ProductionKind::district,1}},{{ProductionKind::district,2}}};
    f.world.report_destroy = [&](auto&, auto&) {
        check(q.GetZoningPlot(1) == -1 && !q.districts_q8[1] && q.GetSize() == 3,
              "unfinished progress clears before destruction and order removal");
        ++removed;
    };
    roster.RemoveDistrict(unfinished);
    check(removed == 2 && q.GetSize() == 1 && q.Front()->GetDistrictType() == 2 &&
          q.pending_front && !f.plot.district && roster.GetList().empty(), "unfinished removed once");
    f.world.report_destroy = {};
    rules.RemoveDistrict(f.city, f.build.Create(f.p->location, 1, false, false));
    check(!f.plot.district && !f.gameplay.calls, "queue instance removal with no matching order");
}

void river_conflict() {
    Fixture f;
    f.game.lists.alive = {0,1};
    const auto* other = f.neighbor(0);
    const auto index = f.p->index;
    f.types[1].one_per_river = true;
    GameCore::Map::River::Instance river{4, {index,other->index}};
    GameCore::Map::River::Manager manager{f.yields, {&river}};
    f.sites.rivers = &manager;
    auto& rival = f.cities.players[1].cities.try_emplace(42, WorkerCityID{1,42},
        f.grants.State(1).religion).first->second;
    GameCore::Player::Districts player{f.types, {1,63,25,1}};
    GameCore::City::Districts work{player, f.yields, {}};
    dp::Construction rival_build{f.sites, rival};
    rival_build.Bind(work);
    f.other(0).owner = 1;
    f.other(0).city_id = 42;
    rival.queue.zoning_plots.assign(4, -1);
    rival.queue.districts_q8.assign(4, 0);
    const auto start = [&] {
        check(rival_build.Create(other->location, 1, false, false), "rival placement");
        rival.queue.entries = {{{ProductionKind::district,1},0,other->index}};
        rival.queue.SetZoningPlot(1, other->index);
    };
    start();
    f.sites.RemoveOnePerRiverDistrictFromCities(1, 4, rival.key);
    f.sites.RemoveOnePerRiverDistrictFromCities(1, 8, f.city.key);
    f.sites.RemoveOnePerRiverDistrictFromCities(2, 4, f.city.key);
    check(player.GetCount() == 1 && rival.queue.GetSize() == 1, "skip owner, different river or type");
    int checks = 0;
    rival.queue.effects.choose_production = [&] { ++checks; };
    f.sites.RemoveOnePerRiverDistrictFromCities(1, 4, f.city.key);
    check(!player.GetCount() && !rival.queue.GetSize() && checks == 2 && !f.other(0).district,
          "full owner and city ID comparison with both queue checks");
    start();
    auto* dam = f.build.Create(f.p->location, 1, false, false);
    dam->SetCost(63);
    f.queue.SetZoningPlot(1, index);
    f.queue.entries = {{{ProductionKind::district,1},0,index}};
    f.queue.districts_q8[1] = 63 * 256;
    BuildProgressStatus status;
    check(f.queue.CheckIfDistrictFinished({}, status) && dam->IsComplete() && checks == 4 &&
          !rival.queue.Front() && !player.GetCount(), "completion removes competing unfinished dam");
    f.sites.RemoveOnePerRiverDistrictFromCities(1, 4, rival.key);
    check(f.plot.district == &dam->state && !f.gameplay.calls, "completed dam survives conflict");
}

void setter() {
    struct Health : Combat::HealthEffects {
        using Unit = Combat::MeleeUnit;
        void Kill(Unit&, bool, int) override {}
        void DamageChanged(const Unit&, int, int, int) override {}
        bool HealOperationAtFront(const Unit&) override { return false; }
        void ClearOperations(Unit&) override {}
        void UnitHealed(const Unit&, int, int) override {}
    } health;
    Fixture f;
    auto& w = f.sites;
    std::vector<int> calls;
    UnitPillage::World pillage{f.builder,health};
    w.pillage = &pillage;
    pillage.improvement_changed = [&](const auto&, int type, bool pillaged) {
        check(type == 2 && !pillaged && f.plot.district && f.plot.improvement == 2,
              "repair subscriber precedes improvement removal");
        calls.push_back(0);
    };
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
    check(w.SetDistrictType(6,6,1,0) && w.SetDistrictType(f.p, 1, 1) && calls == std::vector{0,1,2},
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

void creation_yields() {
    Fixture f;
    auto& player = f.player;
    player.AddDistrictCreateYield(GameCore::YieldTypes(2), GameCore::DistrictTypes(1), 6, false, false,
        GameCore::ImprovementTypes(-1));
    player.AddDistrictCreateYield(GameCore::YieldTypes(2), GameCore::DistrictTypes(1), 3, true, true,
        GameCore::ImprovementTypes(2));
    player.AddDistrictCreateYield(GameCore::YieldTypes(3), GameCore::DistrictTypes(1), 4, false, false,
        GameCore::ImprovementTypes(5));
    player.AddDistrictCreateYield(GameCore::YieldTypes(4), GameCore::DistrictTypes(2), 5, false, false,
        GameCore::ImprovementTypes(-1));
    player.AddDistrictCreateYield(GameCore::YieldTypes(5), GameCore::DistrictTypes(1), -1, false, false,
        GameCore::ImprovementTypes(-1));
    const auto& award = player.CreationYields()[1];
    check(player.CreationYields().size() == 5 && int(award.m_eYield) == 2 && int(award.m_eDistrict) == 1 &&
          award.m_iAmount == 3 && award.m_bYieldBasedOnAppeal && award.m_bMustReplaceImprovement &&
          int(award.m_eImprovement) == 2, "creation yield key, award and replacement conditions");
    player.RemoveDistrictCreateYield(GameCore::YieldTypes(1), GameCore::DistrictTypes(1));
    player.RemoveDistrictCreateYield(GameCore::YieldTypes(2), GameCore::DistrictTypes(1));
    player.RemoveDistrictCreateYield(GameCore::YieldTypes(3), GameCore::DistrictTypes(2));
    check(player.CreationYields().size() == 4 && player.CreationYields()[0].m_iAmount == 3,
          "removal consumes only first matching yield and district");
    std::vector<std::pair<int,int>> grants;
    player.grant_yield = [&](int yield, int amount) { grants.emplace_back(yield, amount); };
    f.plot.appeal = -2;
    player.AwardDistrictCreateYield(1, 2, *f.p, f.yields);
    f.plot.appeal = 7;
    player.AwardDistrictCreateYield(1, 1, *f.p, f.yields);
    check(grants == std::vector<std::pair<int,int>>{{3,1024},{3,1024}},
          "nonpositive appeal or mismatched improvement suppresses conditional grant");
    f.plot.improvement = 2;
    f.builder.destroyed = [&](const auto&, int, int, bool) { f.plot.appeal = 4; };
    grants.clear();
    check(f.sites.SetDistrictType(f.p, 1, 0) && f.sites.SetDistrictType(f.p, 1, 0) &&
          grants == std::vector<std::pair<int,int>>{{2,3072},{3,1024}},
          "ordered Q8 grants on first placement using old improvement and updated appeal");
}

void creation() {
    using enum DistrictEvent;
    Fixture f;
    auto& q = f.queue;
    auto& work = f.districts;
    const auto id = f.p->index;
    std::vector<DistrictEvent> reports;
    std::vector<int> values;
    work.report = [&](DistrictEvent event, int index, int plot, int value) {
        check(index == 1 && (event == front ? plot == -1 : plot == id), "event target");
        reports.push_back(event);
        values.push_back(value);
    };
    check(!f.sites.EditDistrictAt({-1,-1}) && !f.sites.EditDistrictAt(f.p->location),
          "invalid or empty site");
    f.sites.allocate = [&](int owner, int type, int plot) {
        check(owner == 0 && type == 1 && plot == id && q.GetZoningPlot(1) == id,
              "allocation follows zoning");
        return false;
    };
    f.plot.improvement = 1;
    f.world.removable_improvements.insert(1);
    int awards = 0;
    f.sites.award_create_yield = [&](int, int, int, int) { ++awards; };
    q.entries = {{{ProductionKind::district,1},0,id}};
    check(!q.OnNewFrontDistrict() && q.Front() && q.GetZoningPlot(1) == -1 && !f.plot.district &&
          awards == 1 && f.plot.improvement == -1 && reports == std::vector{front},
          "failed allocation still removes improvement and awards yield, clears zoning and retains order");
    f.sites.allocate = {};
    f.sites.set_complete = [&](DistrictWork& d, bool done, bool notify) {
        check(done && notify && d.IsComplete() && work.GetDistrict(1) == &d &&
              f.sites.EditDistrictAt(f.p->location) == &d && f.plot.district == &d.state,
              "completion observes registered district");
    };
    auto* d = f.build.Create(f.p->location, 1, true, true);
    check(d && !f.build.Create(f.p->location, 1, false, false), "stable single district per site");
    work.revealed = [&](int plot) {
        check(plot == id+1, "placement visibility uses supplied coordinates");
        return 2;
    };
    reports.clear();
    values.clear();
    check(q.SetDistrictPlacement(*d, 7, 6) && reports == std::vector{placed, revealed} &&
          values == std::vector{100,2}, "complete placement at district with separate reveal plot");
    work.visibility_disabled = true;
    check(q.SetDistrictPlacement(*d, f.p->location) && reports == std::vector{placed,revealed,placed},
          "disabled visibility skips reveal query only");
    py::DistrictState state{1};
    DistrictWork orphan{state,id};
    check(!q.SetDistrictPlacement(orphan, 6, 6), "no city for unregistered instance");
    work.revealed = {};
    reports.clear();
    check(!q.OnNewFrontDistrict() && !q.Front() && reports == std::vector{front},
          "failed legality pops before reporting");
    d->state.complete = false;
    q.SetZoningPlot(1,id);
    q.districts_q8[1] = 21*256;
    q.entries = {{{ProductionKind::district,1}}};
    reports.clear();
    values.clear();
    check(q.OnNewFrontDistrict() && q.Front()->plot == id &&
          reports == std::vector{plot_progress,front} && values == std::vector{33,-1} && awards == 1,
          "resume restores plot, reports progress instead of placement and skips creation grant");
    f.sites.DestroyDistrict(f.p->location);
    f.sites.set_complete = {};
    q.SetZoningPlot(1,-1);
    q.Front()->plot = -1;
    check(!q.OnNewFrontDistrict() && q.Front() && !f.plot.district, "accepted no-site front remains queued");
    f.types[1].internal = true;
    f.plot.resource = 0;
    f.plot.feature = 1;
    f.cities.features[1].removable = true;
    f.builder.harvestable.insert(0);
    check(q.PreCreateDistrict(1,id) && f.plot.feature == 1 && f.plot.resource == 0,
          "internal creation skips feature and resource clearing");
    check(q.PostCreateDistrict(1,id,false) && f.plot.IsDistrictComplete() && q.GetZoningPlot(1) == -1,
          "completion resolves the registered district through the live plot");
    f.sites.DestroyDistrict(f.p->location);
    work.report = {};
    q.entries = {{{ProductionKind::district,1},0,id},{{ProductionKind::district,2},0,id}};
    check(!q.OnNewFrontDistrict() && q.Front()->GetDistrictType() == 2 && q.pending_front &&
          !f.plot.district, "rejection exposes the next order without executing it");
}

void clearing() {
    Fixture f;
    const auto id = f.p->index;
    f.config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, Test::init::major};
    f.game.grants = &f.grants;
    f.game.allocation = {0};
    f.processor.players[0].valid = f.processor.players[0].alive = true;
    f.game.lists.alive = f.game.lists.ever_alive = {0};
    f.game.local_observer = 0;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    sight.SetGroupRevealed(Visibility::own, 0, id, true);
    Harvest::World harvest{f.builder,sight};
    f.sites.harvest = &harvest;
    harvest.resource_count = harvest.land_resource_count = {0};
    f.tile.area = 3;
    harvest.area_resources[3] = {0};
    f.builder.harvestable.insert(0);
    check(harvest.SetResourceType(*f.p, 0, 3), "initial deposit");
    f.cities.features[2].removable = true;
    f.cities.plots[id].feature = f.plot.feature = 2;
    auto& work = f.districts;
    std::vector<int> order;
    work.report = [&](DistrictEvent event, int, int, int value) {
        if (event == DistrictEvent::feature_removed) {
            check(f.plot.feature == 2 && f.plot.district, "district set before clearing");
            order.push_back(1);
        } else if (event == DistrictEvent::placed) {
            check(value == 0, "initial progress");
            order.push_back(6);
        } else if (event == DistrictEvent::revealed) order.push_back(7);
        else if (event == DistrictEvent::front) order.push_back(9);
    };
    harvest.feature_removed = [&](const auto&, int feature) {
        check(feature == 2 && f.plot.feature == -1 && f.plot.resource == 0, "feature first");
        order.push_back(2);
    };
    harvest.resource_removed = [&](const auto&, int resource) {
        check(resource == 0 && f.plot.resource == -1 && sight.GetRevealedResourceType(0,id) == 0,
              "deposit before visibility");
        order.push_back(3);
    };
    harvest.reveal.resource_revealed = [&](int, int resource) {
        check(resource == -1 && !harvest.resource_count[0] && !harvest.land_resource_count[0] &&
              !harvest.area_resources.at(3)[0], "all deposit counters");
        order.push_back(4);
    };
    work.started = [&](int) {
        check(work.GetDistrict(1)->GetCost() == 63 && sight.GetRevealedResourceType(0,id) == -1,
              "cost lock and reveal before start");
        order.push_back(5);
    };
    work.revealed = [](int) { return 1; };
    work.reallocate_citizens = [&] { order.push_back(8); };
    f.queue.entries = {{{ProductionKind::district,1},0,id}};
    check(f.queue.OnNewFrontDistrict() && order == std::vector{1,2,3,4,5,6,7,8,9} &&
          !f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "precreation effects and RNG");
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
    f.processor.players[0].valid = true;
    f.game.players[0].chop_behaviors = {{1, true, -1, 0}};
    check(!q.CanZone(1, -1) && !f.sites.CanHaveDistrict(f.p, 1, 0, 42), "chop ban remains binding");
    f.game.players[0].chop_behaviors.clear();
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
        ::modifiers();
        counts();
        ownership();
        front_results();
        public_admission();
        site_diagnostics();
        repair();
        water();
        rivers();
        city_roster();
        district_removal();
        river_conflict();
        setter();
        creation_yields();
        creation();
        clearing();
        production();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}
