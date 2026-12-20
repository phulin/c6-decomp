#include "GameCore/Congress/Manager.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Player/CleanupOrders.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <stdexcept>
#include <utility>

namespace {
using namespace Simulation;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void feature_permissions() {
    GameCore::City::BuildQueue queue;
    queue.valid_wonder_features = std::vector<bool>(3);
    queue.SetModifierValidFeatureWonders(1, true);
    check(!queue.GetValidFeatureForWonder(-1) && !queue.GetValidFeatureForWonder(0) &&
          queue.GetValidFeatureForWonder(1) && !queue.GetValidFeatureForWonder(3), "feature bounds");
    queue.SetModifierValidFeatureWonders(1, false);
    check(!queue.GetValidFeatureForWonder(1), "clear permission");
}

namespace py = Simulation::PlotYield;

struct Fixture : Test::ConstructionFixture {
    Wonders::Definition& def = world.definitions[0];
    Wonders::Construction construction{world, city};
    BuildingWork work;
    BuildingCompletion completion{city.buildings, 3};
    BuildingDefinition row;
    BuildingProduction production{std::span{&row, 1}};
    Fixture() {
        completion.work = &work;
        row.rules.cost = 100;
        row.rules.wonder = true;
        row.requires_placement = true;
        row.completion = &completion;
        production.wonders = &construction;
        queue.effects.buildings = &production;
        queue.construction_plots = {-1};
        queue.buildings_q8 = {0};
        queue.valid_wonder_features = std::vector<bool>(3);
        queue.wonder_feature_multipliers_q8.resize(3, 256);
    }
    bool allowed(Wonders::Permissions permissions = {}) const {
        return world.CanHaveWonder(p, 0, 0, permissions, &city);
    }
};

void multipliers() {
    Fixture f;
    auto& q = f.queue;
    check(q.IsConstructionPlotValidAdjacentNaturalWonder(-1) == 0 &&
          q.IsConstructionPlotValidAdjacentNaturalWonder(1) == 0 &&
          q.IsConstructionPlotValidAdjacentNaturalWonder(0) == 256 && !q.IsConstructionPlotRiver(0),
          "unplaced or invalid index");
    q.SetConstructionPlot(0, f.p->index);
    f.plot.river = true;
    check(q.IsConstructionPlotRiver(0) && !q.IsConstructionPlotRiver(1), "live river");
    q.ChangeWonderAdjacentNaturalWonderProductionModifier(50, GameCore::FeatureTypes(1));
    q.ChangeWonderAdjacentNaturalWonderProductionModifier(10, GameCore::FeatureTypes(0));
    q.ChangeWonderAdjacentNaturalWonderProductionModifier(-10, GameCore::FeatureTypes(2));
    check(q.wonder_feature_multipliers_q8 == std::vector{281,384,230}, "signed Q8 feature changes");
    f.other(0).feature = 1;
    f.other(1).feature = 1;
    f.other(2).feature = 2;
    Wonders::AdjacentFeature visit{f.yields, q.wonder_feature_multipliers_q8};
    visit(f.neighbor(0));
    visit(f.neighbor(2));
    visit(f.neighbor(3));
    check(visit.result_q8 == 384 && q.IsConstructionPlotValidAdjacentNaturalWonder(0) == 576,
          "each occurrence above one multiplies");
    f.other(1).feature = 3;
    bool threw = false;
    try {
        (void)q.IsConstructionPlotValidAdjacentNaturalWonder(0);
    } catch (const std::out_of_range&) {
        threw = true;
    }
    check(threw && q.wonder_feature_multipliers_q8.size() == 3, "failed visit releases only copied factors");
    f.other(1).feature = 0;
    check(q.IsConstructionPlotValidAdjacentNaturalWonder(0) == 421, "no natural wonder flag filter");
}

void improvement() {
    Fixture f;
    f.def.adjacent_improvement = 2;
    auto& plot = f.other(3);
    auto* p = f.neighbor(3);
    plot.improvement = 2;
    Wonders::AdjacentImprovement visit{f.world, 2};
    visit(nullptr);
    visit(p);
    check(!visit.found, "unowned improvement");
    plot.owner = 1;
    plot.pillaged = true;
    visit(p);
    check(!visit.found, "pillaged improvement");
    plot.pillaged = false;
    GameCore::ObjectPairing::Manager pairs;
    ImprovementCapture capture{1, true, f.map, pairs};
    Simulation::Movement::Unit movement;
    movement.combat = 10;
    Combat::MeleeUnit health;
    health.owner = 2;
    SkipTurn::Operations operations;
    TurnUnit unit{movement, health, operations};
    capture.plots[p->index].layer_zero.push_back(&unit);
    capture.improvement_plots = {p->index};
    capture.at_war = [](int owner) { return owner == 2; };
    f.world.improvements[1] = &capture;
    visit(p);
    check(!visit.found && !f.allowed(), "occupied improvement");
    health.delayed_death = true;
    visit(p);
    visit(f.neighbor(2));
    check(visit.found && f.allowed(), "foreign improvement survives later misses");
}

void ownership() {
    Fixture f;
    check(f.allowed() && !f.world.CanHaveWonder(f.p, 1, 0, {}, &f.city), "definition and owner");
    f.plot.owner = -1;
    f.plot.city_id = UINT32_MAX;
    check(!f.allowed() && f.allowed({.potential = true}), "unclaimed potential plot");
    f.plot.owner = 0;
    f.plot.city_id = 43;
    check(!f.allowed({.potential = true}) && f.world.CanHaveWonder(f.p, 0, 0, {}, nullptr),
          "city mismatch still matters for potential plots");
    f.plot.city_id = 42;
    f.city.identity.location = {2, 6};
    check(!f.allowed(), "four tiles away");
    f.city.identity.location = {3, 6};
    check(f.allowed(), "three tiles away");
    f.tile.national_park = true;
    check(!f.allowed(), "protected land");
    f.tile.national_park = false;
    py::DistrictState district{1};
    f.plot.district = &district;
    check(!f.allowed(), "unfinished district");
    f.plot.district = nullptr;
    f.plot.wonder = 0;
    check(f.allowed(), "incomplete wonder alone");
    f.city.buildings.SetBuildingLocation(0, f.p->index);
    check(!f.allowed(), "complete wonder");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no random draws");
}

void land() {
    Fixture f;
    f.plot.resource = 0;
    check(!f.allowed() && !f.allowed({.harvest = true}), "visible with no harvest row");
    f.builder.harvestable.insert(0);
    check(f.allowed({.harvest = true}), "visible and harvestable");
    f.defs.conditions.push_back(py::Condition{400, true});
    check(f.allowed(), "hidden resource");
    f.plot.improvement = 1;
    check(!f.allowed(), "permanent improvement");
    f.world.removable_improvements.insert(1);
    f.def.river = f.def.coast = true;
    check(!f.allowed(), "missing river");
    f.plot.river = true;
    check(!f.allowed(), "missing coast");
    f.tile.coastal_land = true;
    check(f.allowed(), "river and coast");
    f.def.adjacent_mountain = true;
    check(!f.allowed(), "no mountain");
    f.builder.tiles[f.neighbor(5)->index].mountain = true;
    check(f.allowed(), "mountain at final direction");
    f.def.adjacent_capital = true;
    py::DistrictState center{0, true};
    auto& other = f.other(0);
    other.district = &center;
    other.city_id = 42;
    other.owner = 0;
    check(!f.allowed(), "ordinary city fails capital check");
    f.city.identity.capital = true;
    check(f.allowed(), "adjacent capital");
    other.owner = 1;
    check(!f.allowed(), "foreign city");
}

void features() {
    Fixture f;
    f.plot.terrain = 1;
    check(!f.allowed(), "water by default");
    f.def.valid_terrains = {1};
    f.plot.impassable = true;
    check(f.allowed(), "explicit terrain overrides impassable");
    f.def.valid_terrains = {0};
    f.def.required_features = {1};
    check(!f.allowed(), "required feature absent");
    f.plot.feature = 0;
    check(!f.allowed({.valid_feature = true}), "modifier does not replace requirement");
    f.plot.feature = 1;
    check(f.allowed(), "required feature bypasses terrain");
    f.def.required_features.clear();
    check(!f.allowed(), "feature has no permission");
    f.def.valid_features = {1};
    check(f.allowed() && !f.allowed({.valid_feature = true}), "city permission takes terrain path");
    f.world.valid_wonder_placement.insert(1);
    check(!f.allowed(), "XP2 flag also takes terrain path");
    f.world.valid_wonder_placement.clear();
    f.cities.features[1].removable = true;
    check(!f.allowed({.remove_feature = true}), "feature removal takes terrain path");
    f.def.valid_terrains = {1};
    f.def.valid_features.clear();
    check(f.allowed({.remove_feature = true}) && !f.allowed(), "removal permission");
    f.def.required_features = {1};
    f.tile.flooded = true;
    check(!f.allowed(), "flooded required feature");
    f.tile.flooded = false;
    GameCore::Game::Fallout::Manager fallout{f.map};
    f.world.fallout = &fallout;
    fallout.OnMapInitialized();
    fallout.SetFalloutTurnsRemaining(f.p->index, 2);
    fallout.SetFalloutPreventsWork(f.p->index, true);
    check(!f.allowed(), "fallout prevents work");
    fallout.SetFalloutPreventsWork(f.p->index, false);
    check(f.allowed(), "nonblocking fallout");
}

void district_and_resource() {
    Fixture f;
    f.def.adjacent_district = 1;
    f.def.adjacent_resource = 1;
    f.defs.districts[1].replaced_by = {-1, 2};
    auto& other = f.other(1);
    other.owner = 0;
    other.city_id = 42;
    py::DistrictState district{2, false, true};
    other.district = &district;
    check(!f.allowed({.skip_district = true}), "resource still required");
    f.other(4).resource = 1;
    check(f.allowed({.skip_district = true}) && !f.allowed(), "incomplete replacement");
    district.complete = true;
    check(f.allowed(), "completed replacement counts even pillaged");
    district.type = 1;
    check(f.allowed(), "direct district");
    other.city_id = 41;
    check(!f.allowed(), "same player other city");
    other.city_id = 42;
    other.owner = 1;
    check(!f.allowed(), "different player same numeric ID");
}

void water() {
    Fixture f;
    f.def.valid_terrains = {1};
    f.def.lake = true;
    check(f.world.LandmassIsLake(true, 9) && !f.world.LandmassIsLake(false, 9) &&
          !f.world.LandmassIsLake(true, 10), "lake size and water");
    f.plot.terrain = 1;
    check(!f.world.IsLake(*f.p) && !f.allowed(), "no landmass");
    f.cities.plots[f.p->index].landmass = 7;
    f.cities.landmass_sizes[7] = 9;
    check(f.world.IsLake(*f.p) && f.allowed(), "lake limit");
    f.def.lake = false;
    f.def.not_lake = true;
    check(!f.allowed(), "lake exclusion");
    f.cities.landmass_sizes[7] = 10;
    f.def.adjacent_land = true;
    for (int d = 0; d < 6; ++d) f.other(d).terrain = 1;
    check(!f.allowed(), "no adjacent land");
    f.other(0).terrain = 0;
    check(f.allowed(), "adjacent land");
    f.def.bridge = true;
    f.world.shallow_terrains.insert(1);
    check(!f.allowed(), "too few water transitions");
    f.other(3).terrain = 0;
    check(f.allowed(), "three transitions and opposing banks");
    f.other(3).impassable = true;
    check(!f.allowed(), "impassable bank");
    f.other(3).impassable = false;
    f.other(3).terrain = 2;
    check(!f.allowed(), "deep water does not count as land");
    f.other(2).terrain = 0;
    f.other(4).terrain = 0;
    f.other(3).terrain = 1;
    check(!f.allowed(), "five transitions");
    f.other(0).terrain = f.other(2).terrain = 1;
    f.other(1).terrain = 0;
    check(f.allowed(), "four transitions");
    f.def.bridge = false;
    f.def.canal = true;
    f.world.can_have_canal = [](const auto&) { return true; };
    check(!f.allowed(), "ordinary canal excluded");
    f.world.can_have_canal = [](const auto&) { return false; };
    f.world.canal_wonder_direction = [](const auto&) { return -1; };
    check(!f.allowed(), "canal direction missing");
    f.world.canal_wonder_direction = [](const auto&) { return 0; };
    check(f.allowed(), "canal direction zero");
}

void permissions() {
    Fixture f;
    f.game.AllocateInstance(0);
    auto& w = f.world;
    f.cities.features[0].removable = true;
    f.plot.feature = 0;
    f.plot.resource = 0;
    f.plot.improvement = 1;
    w.removable_improvements.insert(1);
    f.builder.harvestable.insert(0);
    check(!w.CanCityRemoveFeature(nullptr, f.city, true) &&
          !w.CanCityAutoHarvestResource(nullptr, f.city, true), "missing plot");
    check(w.CanPlayerRemoveFeature(f.p, 0) && w.CanCityRemoveFeature(f.p, f.city, false) &&
          !w.CanPlayerHarvestResource(f.p, 0, false, false) &&
          w.CanCityAutoHarvestResource(f.p, f.city, false), "city permits existing improvement");
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    w.feature_remove_tech[0] = w.first_harvest_tech[0] = 0;
    check(!w.CanPlayerRemoveFeature(f.p, 0) && !w.CanPlayerHarvestResource(f.p, 0, false, true) &&
          w.CanPlayerHarvestResource(f.p, 0, true, true), "removal research");
    f.grants.players.at(0).techs.acquired = {true};
    f.processor.players[0].valid = true;
    f.game.players[0].chop_behaviors = {{0, false, -1, 0}, {1, false, -1, 0}, {0, true, -1, 0}};
    w.prevent_harvest[0] = 1;
    w.prevent_harvest[1] = -1;
    check(w.IsChopBanned(0, 0) && !w.IsChopBanned(0, 1) && !w.IsChopBanned(1, 0) &&
          w.IsPreventHarvestResource(0) && !w.IsPreventHarvestResource(1), "active bans only");
    check(!w.CanPlayerRemoveFeature(f.p, 0) && !w.CanPlayerHarvestResource(f.p, 0, true, true),
          "chop and harvest bans");
    f.game.players[0].chop_behaviors.clear();
    w.prevent_harvest.clear();
    GameCore::Game::Fallout::Manager fallout{f.map};
    GameCore::Map::Player::Visibility::Instance local_visibility;
    CleanupOrders::World cleanup{f.builder, fallout, local_visibility};
    fallout.OnMapInitialized();
    cleanup.BindBuilder();
    check(fallout.AddFallout(f.p->index, 1), "contaminate plot");
    check(!f.builder.CanWorkFallout(-1, f.p->index) && f.builder.CanWorkFallout(0, f.p->index) &&
          w.CanPlayerRemoveFeature(f.p, 0) && w.CanPlayerHarvestResource(f.p, 0, false, true),
          "valid-player fallout permission");
    fallout.RemoveFallout(f.p->index);
    f.plot.owner = -1;
    f.plot.city_id = UINT32_MAX;
    check(!w.CanCityRemoveFeature(f.p, f.city, false) && !w.CanCityAutoHarvestResource(f.p, f.city, false) &&
          w.CanCityRemoveFeature(f.p, f.city, true) && w.CanCityAutoHarvestResource(f.p, f.city, true),
          "city bypass for planning");
    check(w.CanHaveWonder(f.p, 0, 0, 42) && !w.CanHaveWonder(f.p, 0, 1, 42) &&
          !w.CanHaveWonder(f.p, 0, 0, 41) && !w.CanHaveWonder(nullptr, 0, 0, 42), "potential city lookup");
}

struct Site : Fixture {
    std::array<ZoningDefinition, 4> zones{};
    GameCore::Player::Districts player{zones, std::vector<int>(4, 1)};
    GameCore::City::Districts districts{player, yields, {}};
    py::DistrictState state{3};
    DistrictWork district{state, p->index};
    Site() {
        zones[3].internal = true;
        queue.effects.districts = &districts;
        queue.zoning_plots.assign(4, -1);
        queue.districts_q8.resize(4);
        districts.set_district_type = [&](int type, int plot) {
            check(type == 3 && plot == p->index, "wonder district creation");
            if (districts.districts.empty()) districts.districts.push_back(&district);
            return true;
        };
        world.destroy_district = [&](auto& record, int index) {
            check(&record == &city && index == p->index && plot.wonder == -1, "clear before destruction");
            districts.districts.clear();
        };
    }
};

void clearing_diagnostics() {
    using D = ProductionDiagnostics;
    Site f;
    auto& w = f.world;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    sight.Initialize(16, 12, true, false);
    Harvest::World harvest{f.builder, sight};
    w.harvest = &harvest;
    f.techs.definitions.resize(2);
    Simulation::Test::SetResearchNodes(f.techs, {{0}, {1}});
    f.culture.definitions.resize(1);
    auto& acquired = f.grants.players.at(0).techs.acquired;
    acquired = {false, false};
    f.city.EditResources().ChangeHarvestBonusModifier(25);
    f.plot.resource = f.plot.feature = f.plot.improvement = 0;
    f.cities.features[0].removable = true;
    harvest.resources[0] = {{py::gold, 40, 0}, {py::food, 0}, {py::science, -1}, {py::food, 12, 1}};
    harvest.features[0] = {0, {{-1, 20}, {1, 9}, {5, 4}, {7, 8}}};
    D out;
    std::vector<std::string> order;
    out.to_utf8 = [&](const auto& msg) { order.push_back(msg.key); return msg.key; };
    check(!w.CanPlayerHarvestResource(f.p, 0, false, false, &out) &&
          w.CanPlayerHarvestResource(f.p, 0, true, true, &out) && out.values.empty(),
          "existing improvement and technology bypass produce no preview");
    check(!w.CanPlayerHarvestResource(f.p, 0, false, true, &out) &&
          order == std::vector<std::string>{"LOC_OPERATION_HARVEST_YIELDS_RESOURCE_AMOUNT",
              "LOC_OPERATION_HARVEST_YIELDS_RESOURCE_AMOUNT", "LOC_OPERATION_HARVEST_REMOVES_RESOURCE",
              "LOC_OPERATION_HARVEST_REQUIRES_TECH"}, "positive rows in order, then removal before technology failure");
    const auto& yields = std::get<D::Messages>(out.values.at(0xa3540d8d));
    check(yields[0].arguments == std::vector{25,2} && yields[1].arguments == std::vector{7,0} &&
          yields[2].arguments == std::vector{0} && std::get<D::Messages>(out.values.at(D::failure))[0].arguments ==
          std::vector{0}, "improvement loss precedes city bonus and removal names the resource");
    out = {};
    f.processor.players[0].valid = true;
    f.game.players[0].chop_behaviors = {{0, true, -1, 0}};
    check(!w.CanPlayerRemoveFeature(f.p, 0, true, &out) && out.values.size() == 1 &&
          std::get<D::Messages>(out.values.at(D::failure)) ==
              D::Messages{{"LOC_OPERATION_HARVEST_REQUIRES_TECH", {0}}}, "removal checks technology before ban");
    out.values.clear();
    acquired[0] = true;
    check(w.CanPlayerHarvestResource(f.p, 0, false, true) && !w.CanPlayerRemoveFeature(f.p, 0, false, &out) &&
          out.values.size() == 1 && std::get<D::Messages>(out.values.at(D::description)) ==
              D::Messages{{"LOC_OPERATION_REMOVE_FEATURE_BANNED"}}, "first resource technology only, ban describes rejection");
    out.values.clear();
    f.game.players[0].chop_behaviors.clear();
    harvest.players[0].prevent_harvest = 1;
    check(!w.CanPlayerHarvestResource(f.p, 0, true, true, &out) && out.values.empty(), "ban before bypass");
    harvest.players[0].prevent_harvest = 0;
    check(w.CanPlayerRemoveFeature(f.p, 0, true, &out) && std::get<int>(out.values.at(0x947248c1)) == 0 &&
          std::get<D::Messages>(out.values.at(D::description)) == D::Messages{
              {"LOC_OPERATION_REMOVE_FEATURE_YIELDS_PRODUCTION_AMOUNT", {11,1}},
              {"LOC_OPERATION_REMOVE_FEATURE_YIELDS_FAITH_AMOUNT", {5,5}},
              {"LOC_OPERATION_REMOVE_FEATURE_REMOVES_FEATURE", {0}}}, "only recognized feature yields are described");
    out.values.clear();
    harvest.feature_plots[f.p->index].added = true;
    check(w.CanPlayerRemoveFeature(f.p, 0, false, &out) && std::get<int>(out.values.at(D::removed_feature)) == 0 &&
          std::get<D::Messages>(out.values.at(D::description)) ==
              D::Messages{{"LOC_OPERATION_REMOVE_FEATURE_SECOND_GROWTH", {0}}}, "added feature has no yield message");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount() && f.plot.feature == 0 &&
          f.plot.resource == 0 && f.plot.improvement == 0, "previews do not clear the plot or draw");
    f.plot.improvement = -1;
    f.cities.plots[f.p->index].feature = 0;
    f.tile.resource_count = 2;
    harvest.resource_count = harvest.land_resource_count = {1, 0};
    f.game.local_observer = 1000;
    sight.SetRevealedResourceType(1000, f.p->index, 0);
    int removed = 0;
    harvest.resource_removed = [&](auto&, int type) {
        check(type == 0 && !harvest.resource_count[0] && f.plot.feature == -1, "feature clears before resource");
        ++removed;
    };
    check(f.construction.Start(0, f.p->index, f.work) && removed == 1 && !harvest.land_resource_count[0] &&
          f.plot.resource == -1 && !f.tile.resource_count && sight.GetRevealedResourceType(1000, f.p->index) == -1,
          "placement clears deposits and visible resources through the shared harvest manager");
}

void setter() {
    Site f;
    auto& w = f.world;
    Wonders::SetWonderType(f.plot, 65536);
    check(f.plot.wonder == 0 && !w.SetWonderType(f.p, 0, 0), "signed short and unchanged");
    f.plot.owner = -1;
    check(!w.SetWonderType(f.p, 1, 0) && f.plot.wonder == -1, "missing city clears the wonder");
    f.plot.owner = 0;
    f.plot.improvement = 1;
    f.plot.pillaged = true;
    bool removed = false;
    f.builder.destroyed = [&](const auto&, int, int type, bool pillaged) {
        removed = type == 1 && !pillaged;
    };
    check(!w.SetWonderType(f.p, 1, 0) && removed && f.plot.improvement == -1,
          "improvement removed before missing building rejection");
    check(w.SetWonderType(6, 6, 0, 0) && f.plot.wonder == 0 && f.plot.IsDistrictComplete(),
          "creates complete internal district");
    check(w.SetWonderType(f.p, -1, -1) && f.plot.wonder == -1 && !f.plot.district &&
          f.districts.districts.empty(), "destroy matching internal district");
    f.districts.set_district_type = [](int, int) { return false; };
    check(!w.SetWonderType(f.p, 0, 0) && f.plot.wonder == -1, "district creation failed");
}

void district_removal() {
    Site f;
    auto& w = f.world;
    const auto index = f.p->index;
    DistrictConstruction::World placement{w, f.zones};
    DistrictConstruction::Construction construction{placement, f.city};
    construction.Bind(f.districts);
    auto* instance = construction.Create(f.p->location, 3, true, false);
    f.districts.districts.insert(f.districts.districts.begin(), nullptr);
    check(instance && !instance->IsMarkedForDelete() && f.districts.EditDistrictAt(index) == instance &&
          f.districts.GetDistrictAt(index) == instance && !f.districts.EditDistrictAt(-1) &&
          !f.districts.GetDistrictAt(index + 1), "plot searches skip unresolved district IDs");
    check(w.SetWonderType(f.p, 0, 0) && f.plot.district == &instance->state, "reuse an existing district");
    std::vector<int> log;
    w.report_destroy = [&](auto& city, DistrictWork& d) {
        check(&city == &f.city && d.IsMarkedForDelete() && f.plot.wonder == -1 &&
              f.plot.district == &d.state, "mark and report before unlinking");
        log.push_back(1);
    };
    w.player_destroy = [&](auto&, auto&) { log.push_back(2); };
    w.game_destroy = [&](auto&, auto&) { log.push_back(3); };
    w.DestroyDistrict(f.city, nullptr);
    check(w.SetWonderType(f.p, -1, 0) && log == std::vector{1,2,3} && !f.plot.district &&
          f.cities.plots[index].district == -1 && f.yields.cities[0].districts.empty() &&
          !f.districts.GetDistrictAt(index) && placement.placed.empty() && !f.districts.Roster().GetCount() &&
          f.city.plot_state.districts.empty(), "release all bound district views");
    f.zones[1].canal = true;
    f.cities.plots[index].valid_domains = 5;
    auto* canal = construction.Create(f.p->location, 1, true, false);
    check(canal && canal->GetID() == 0x20000 && w.SetWonderType(f.p, 0, 0) && w.SetWonderType(f.p, -1, 0) &&
          f.districts.GetDistrictAt(index) == canal && log.size() == 3, "preserve a non-wonder district");
    w.shutting_down = true;
    w.DestroyDistrict(f.city, canal);
    check(log == std::vector{1,2,3,1} && f.cities.plots[index].valid_domains == 4 &&
          placement.placed.empty(), "shutdown keeps report and canal cleanup but skips signals");
    f.district.MarkForDelete();
    check(f.district.IsMarkedForDelete(), "deletion flag");
}

struct Health : Combat::HealthEffects {
    void Kill(Combat::MeleeUnit&, bool, int) override {}
    void DamageChanged(const Combat::MeleeUnit&, int, int, int) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, int, int) override {}
};

void setter_effects() {
    Site f;
    Health health;
    UnitPillage::World pillage{f.builder, health};
    f.world.pillage = &pillage;
    std::vector<int> log;
    f.plot.improvement = 0;
    f.plot.pillaged = true;
    pillage.improvement_changed = [&](auto&, int type, bool value) {
        check(type == 0 && !value && f.plot.improvement == 0, "repair signal before improvement removal");
        log.push_back(1);
    };
    pillage.update_appeal = [&](auto&) { log.push_back(2); };
    f.builder.destroyed = [&](auto&, int, int, bool pillaged) {
        check(!pillaged, "destroy repaired improvement");
        log.push_back(3);
    };
    check(!f.world.SetWonderType(f.p, 7, 0) && log == std::vector{1,2,3}, "failed placement still repairs first");
    f.game.local_observer = 1000;
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.visibility = &sight;
    sight.Initialize(16, 12, true, false);
    sight.SetRevealedResourceType(1000, f.p->index, 0);
    f.builder.plot_report = [&](unsigned event, PlotCoord at, int value) {
        check(event == 0x9aea8529 && value == 0 && at == f.p->location && f.plot.wonder == 0,
              "report zero for the local observer after writing the wonder");
        log.push_back(4);
    };
    check(f.world.SetWonderType(f.p, 0, 0) && !f.world.SetWonderType(f.p, 0, 0) &&
          f.world.SetWonderType(f.p, -1, 0) && log == std::vector{1,2,3,4}, "only successful placement reports");
    f.game.visibility_disabled = true;
    check(f.world.SetWonderType(f.p, 0, 0) && f.world.SetWonderType(f.p, -1, 0), "disabled messages");
    f.game.visibility_disabled = false;
    sight.SetRevealedResourceType(1000, f.p->index, -1);
    check(f.world.SetWonderType(f.p, 0, 0) && log.size() == 4, "unrevealed resource skips report");
    f.districts.districts.clear();
    check(f.world.SetWonderType(f.p, -1, 0) && f.plot.district == &f.state, "orphaned cache is not a city district");
    f.districts.set_district_type = [](int, int) { return false; };
    check(!f.world.SetWonderType(f.p, 0, 0) && !f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(),
          "city district required after a failed allocation despite the cached pointer");
}

void building_location() {
    Site f;
    auto& buildings = f.city.buildings;
    auto& production = f.production;
    Relics::Buildings works{f.city.identity, buildings};
    Relics::Rules slots;
    slots.buildings.resize(1);
    slots.buildings[0].rows = {{4, 2}};
    production.great_works = &works;
    production.slot_rules = &slots;
    f.row.capital = true;
    f.row.requires_placement = true;
    int signals = 0;
    f.cities.dispatch = [&](auto step, auto* city, auto*, int) {
        if (step != FoundCity::Step::capital_changed) return;
        ++signals;
        check(city == &f.city && buildings.GetBuildingLocation(0) == f.p->index &&
              works.works.empty() && f.plot.wonder == -1, "capital follows location and precedes slots");
    };
    const auto create = f.districts.set_district_type;
    f.districts.set_district_type = [&](int type, int plot) {
        check(works.GetNumGreatWorkSlots(0) == 2 && buildings.GetEraCreated(0) == -1,
              "slot allocation precedes placement and era");
        return create(type, plot);
    };
    check(f.queue.PostCreateBuilding(0, f.p->index, f.completion) && signals == 1 &&
          f.game.players[0].capital == f.city.identity.location && f.plot.wonder == 0 &&
          buildings.GetEraCreated(0) == 3 && works.works.size() == 1, "bound completion places the building");
    buildings.SetBuildingLocation(0, f.p->index + 65536, &production);
    buildings.SetBuildingLocation(3, f.p->index, &production);
    buildings.SetBuildingLocation(0, {0, -9999}, f.map, &production);
    check(works.works.size() == 1 && signals == 1 && f.plot.wonder == 0, "narrowed equality and invalid requests");
    auto& next = f.other(0);
    const auto* target = f.neighbor(0);
    next.owner = 0;
    next.city_id = f.city.key.id;
    py::DistrictState existing{3, true};
    next.district = &existing;
    DistrictWork target_district{existing, target->index};
    f.districts.districts.push_back(&target_district);
    int clears = 0;
    f.world.destroy_district = [&](auto&, int index) {
        ++clears;
        check(index == f.p->index && buildings.GetBuildingLocation(0) == target->index &&
              works.works.size() == 2 && next.wonder == -1, "old wonder cleared after slots and before new placement");
    };
    buildings.SetBuildingLocation(0, target->location, f.map, &production);
    check(f.plot.wonder == -1 && next.wonder == 0 && clears == 1, "coordinate setter moves the wonder");
    next.wonder = 1;
    buildings.SetBuildingLocation(0, -1, &production);
    check(!buildings.HasBuilding(0) && next.wonder == 1 && works.works.size() == 2 &&
          f.city.identity.capital && clears == 1, "removal leaves an unrelated wonder, slots and capital alone");
    f.row.requires_placement = false;
    buildings.SetBuildingLocation(0, target->index, &production);
    check(next.wonder == 1 && works.works.size() == 3, "ordinary buildings also add slots");
    f.row.requires_placement = true;
    next.wonder = 0;
    f.world.destroy_district = [&](auto&, int index) {
        ++clears;
        check(index == target->index && !buildings.HasBuilding(0), "cleared location before district removal");
    };
    buildings.SetBuildingLocation(0, -1, &production);
    check(next.wonder == -1 && clears == 2 && works.works.size() == 3, "remove matching wonder without adding slots");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "location changes draw no RNG");
}

void building_removal() {
    Site f;
    const int site = f.p->index, submerged = f.neighbor(0)->index, foreign = f.neighbor(1)->index;
    auto& buildings = f.city.buildings;
    buildings.entries[0] = {static_cast<std::int16_t>(site), 2, true, 4};
    f.plot.wonder = 0;
    f.plot.district = &f.state;
    f.districts.districts = {&f.district};
    f.other(0).owner = 0;
    f.other(0).city_id = f.city.key.id;
    f.other(1).owner = 1;
    f.other(1).city_id = f.city.key.id;
    ResourceClimate resources;
    GameCore::Map::Terrain::Manager coastManager{&f.map};
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    climate.BindTerrain(coastManager);
    coastManager.EditCoastalLowlands().EditList() = {{0, site, false, false, true}, {1, submerged, false, true}, {2, foreign, false, false, true}};
    f.world.climate = &climate;
    GameCore::Game::Fallout::Manager fallout{f.map};
    f.world.fallout = &fallout;
    fallout.AddNuclearReactor(site, 0);
    fallout.AddNuclearReactor(foreign, 1);
    Relics::Buildings works{f.city.identity, buildings};
    works.works = {{0, {{4, 7}}}, {1, {{3, 9}}}, {0, {{2, 11}}}};
    f.production.great_works = &works;
    f.row.nuclear_reactor = true;
    f.row.blocks_coastal_flooding = true;
    std::vector<int> log;
    f.city.districts.world = &f.cities;
    auto disconnect = f.game.GetSignals().building_destroyed.Subscribe(
        [&](GameCore::City::Instance* city, int i, int plot, bool complete) {
            check(city == &f.city && i == 0 && plot == site && complete &&
                  buildings.HasBuilding(0) && works.works.size() == 3, "destroyed signal sees intact city");
            log.push_back(0);
        });
    f.work.removing = [&](int i, int plot, bool complete) {
        check(i == 0 && plot == site && complete && works.works.size() == 3 &&
              fallout.HasNuclearReactor(site) && buildings.IsPillaged(0), "signal precedes slot and reactor removal");
        log.push_back(1);
    };
    climate.effects.report_protection = [&](int plot, bool value) {
        check(plot == site && !value && works.works.size() == 1 && works.GetGreatWorkInSlot(1, 0) == 9 &&
              f.city.identity.great_works == 1 && !fallout.HasNuclearReactor(site) && buildings.HasBuilding(0), "remove protection after slots and reactor");
        log.push_back(2);
    };
    f.production.report_coastal = [&](auto event, int i, int plot, int at, int) {
        check(event == BuildingEvent::coastal_removed && i == 0 && plot == site &&
              !coastManager.GetCoastalLowlands().GetCoastalLowLand(at)->protected_from_flooding, "report even unprotected submerged tile");
        log.push_back(at);
    };
    f.world.destroy_district = [&](auto&, int plot) {
        check(plot == site && f.plot.wonder == -1 && !buildings.HasBuilding(0) &&
              buildings.IsPillaged(0) && buildings.GetEraCreated(0) == 2, "location cleared before flags");
        log.push_back(3);
    };
    f.work.report = [&](auto event, int i, int plot, int) {
        check(event == BuildingEvent::removed && i == 0 && plot == site && !f.plot.district &&
              !buildings.IsPillaged(0) && buildings.GetEraCreated(0) == -1, "report uses saved site after removal");
        log.push_back(4);
    };
    for (int i : {-1, 1, 0, 0}) buildings.RemoveBuilding(i, {}, &f.queue);
    disconnect();
    check(log == std::vector{0,1,2,site,submerged,3,4} && fallout.HasNuclearReactor(foreign) &&
          coastManager.GetCoastalLowlands().GetCoastalLowLand(foreign)->protected_from_flooding && buildings.GetNumUnitsSupported(0) == 4,
          "rejected and duplicate calls preserve unrelated state");
    log.clear();
    f.row.blocks_coastal_flooding = false;
    f.production.OnBuildingRemoved(0, site, true);
    f.production.OnBuildingRemoved(-1, site, false);
    check(log.empty(), "ordinary or missing building skips coastal rules");
    f.row.blocks_coastal_flooding = true;
    climate.effects.report_protection = {};
    climate.SetProtected(site, true);
    f.work.shutting_down = true;
    CoastalConstruction{f.production, climate, 0, site}.Removed(site);
    check(!coastManager.GetCoastalLowlands().GetCoastalLowLand(site)->protected_from_flooding && log.empty(),
          "shutdown suppresses only the coastal report");
    f.work.removing = {};
    f.work.report = [&](auto event, int, int plot, int) {
        check(event == BuildingEvent::removed && plot == -2, "report preserves the original signed plot");
        log.push_back(5);
    };
    buildings.entries[0] = {-2, 3, true};
    buildings.RemoveBuilding(0, {}, &f.queue);
    check(log == std::vector{5} && buildings.GetBuildingLocation(0) == -1,
          "only minus one skips removal and the building report survives shutdown");
    log.clear();
    f.work.shutting_down = false;
    f.work.report = {};
    f.queue.SetConstructionPlot(0, site);
    const auto owner = f.city.key;
    f.production.report_coastal = [](auto...) { throw std::runtime_error("unexpected fallback coastal event"); };
    climate.effects.report_coastal = [&](auto event, WorkerCityID city, int index, PlotCoord origin,
                                         PlotCoord tile, int percent) {
        check(city == owner && event == BuildingEvent::coastal_removed && index == 0 &&
              origin == f.p->location && percent == 0, "cancellation retains original city across reports");
        log.push_back(f.map.GetPlotIndex(tile));
        ++f.city.key.id;
    };
    f.queue.JustRemoveBuilding(0, f.work);
    f.city.key = owner;
    check(log == std::vector{site,submerged} && !f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(),
          "cancellation runs the same coastal rule with no draws");
}

void coastal_sites() {
    Site f;
    ResourceClimate resources;
    Components::Context context;
    GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    GameCore::Game::Climate::Manager::RegisterComponent(game, "GameClimate", [&] {
        return GameCore::Game::Climate::Manager::CreateComponent(resources).release();
    });
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    GameCore::Map::Terrain::Manager coastManager{&f.map};
    auto& climate = *GameCore::Game::Climate::Manager::Edit(game);
    climate.BindTerrain(coastManager);
    climate.Initialize(&game);
    climate.map = &f.yields;
    f.world.climate = &climate;
    const auto key = f.city.key;
    const auto* adjacent = f.neighbor(0);
    auto& other = f.other(0);
    other.owner = key.owner;
    other.city_id = key.id + 1;
    coastManager.EditCoastalLowlands().EditList() = {{0, adjacent->index}, {1, f.p->index, true, true}};
    const BuildingTerrain terrain{f.yields, coastManager};
    check(int(coastManager.GetCoastalLowlandType(f.p->index)) == 1 && int(coastManager.GetCoastalLowlandType(-1)) == -1 &&
          coastManager.IsFlooded(f.p->index) && coastManager.IsSubmerged(f.p->index) && !coastManager.IsFlooded(adjacent->index),
          "terrain manager reads live lowlands");
    std::vector<PlotCoord> visits;
    const auto record = [&](PlotCoord p) { visits.push_back(p); };
    terrain.EnumerateCityCoastalLowlands({key.owner, key.id + 1}, record);
    terrain.EnumerateCityCoastalLowlands(key, record);
    check(visits == std::vector{f.p->location}, "skip unknown city and filter lowlands by owning city");
    other.city_id = key.id;
    visits.clear();
    terrain.EnumerateCityCoastalLowlands(key, record);
    check(visits == std::vector{adjacent->location, f.p->location}, "coastal list order retained");
    check(climate.GetSeverityForLastSeaLevelEvent() == 0 &&
          climate.GetFloodBarrierCostMultiplier(f.yields, key, 2, 3) == 12,
          "pricing counts both dry and submerged coastal lowlands");
    climate.EditValues().last_severity = 2;
    check(climate.GetSeverityForLastSeaLevelEvent() == 2 &&
          climate.GetFloodBarrierCostMultiplier(f.yields, key, 2, 3) == 36 &&
          climate.GetFloodBarrierCostMultiplier(f.yields, key, -2, 3) == 0 &&
          climate.GetFloodBarrierCostMultiplier(f.yields, key, INT32_MAX, 2) == -12 &&
          climate.GetFloodBarrierCostMultiplier(f.yields, key, 1, -1) == -6,
          "positive tile multiplier and signed sea-level multiplier scale severity plus one");
    other.owner = 2;
    std::int32_t tiles = 0;
    CoastalBuildingCost count{terrain, key, tiles};
    count({0, -1});
    count(adjacent->location);
    count(f.neighbor(1)->location);
    count(f.p->location);
    check(tiles == 1, "cost checks the full owning city and includes submerged lowlands");
    auto copy = count;
    count.city = {2, key.id};
    copy(f.p->location);
    check(tiles == 2 && copy.city == key && &copy.count == &tiles, "copy holds its own city and shares count");
    const auto moved = std::move(copy);
    moved(adjacent->location);
    other.owner = key.owner;
    moved(adjacent->location);
    check(tiles == 3 && moved.city == key && copy.city == key && &moved.count == &tiles,
          "move retains city and counts a changed owner against the live terrain");
    other.owner = 2;
    f.config.eras = {{0x901, 0}};
    f.config.start_eras = {{0x901, -4000}};
    f.config.start_era = 0;
    const int rates[]{25};
    BuildingCosts costs{f.config, rates};
    f.production.costs = &costs;
    f.completion.definition_cost = 7;
    f.completion.economic = Economic{67};
    f.row.cost_per_tile = 2;
    f.row.cost_per_sea_level = 3;
    check(f.queue.GetBuildingProductionCost(0) == 63, "multiply 7 by 18 before speed and start era discounts");
    climate.events = {{3, 71, 4, 0, 3}};
    int observed_price = -1;
    climate.effects.sea_level_signal = [&](int) { observed_price = f.queue.GetBuildingProductionCost(0); };
    check(GameCore::Game::Climate::Manager::Edit(game)->TriggerEvent({3}) && observed_price == 84 &&
          f.queue.GetBuildingProductionCost(0) == 84, "live queue sees the new severity before the signal");
    CoastalBuildingSite test{terrain, key};
    test({0, -1});
    test(adjacent->location);
    test(f.neighbor(1)->location);
    test(f.p->location);
    check(!test.found, "foreign or submerged plots do not count");
    f.row.rules.wonder = f.row.requires_placement = false;
    f.row.blocks_coastal_flooding = true;
    ConstructionResults result;
    check(!f.queue.CanConstruct(0, result) && result.blocked && !f.queue.CanConstruct(0, -1, true),
          "flood barrier requires an eligible lowland even on preview");
    other.owner = key.owner;
    check(f.queue.CanConstruct(0, result) && !result.blocked, "later submerged tile preserves prior qualifying site");
    other.owner = 2;
    coastManager.EditCoastalLowlands().EditList()[1].submerged = false;
    test(f.p->location);
    test(adjacent->location);
    check(test.found && f.queue.CanConstruct(0, -1), "flooded but unsubmerged coast qualifies");
    coastManager.EditCoastalLowlands().EditList()[1].type = GameCore::CoastalLowlandTypes(-1);
    check(!f.queue.CanConstruct(0, -1) && f.queue.GetBuildingProductionCost(0) == 0,
          "invalid coastal type does not qualify or add cost");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no coastal eligibility RNG");
}

void city_requirements() {
    Site f;
    auto& q = f.queue;
    auto& owner = f.grants.players.at(0);
    auto& row = f.row;
    row.technology = row.civic = 0;
    Simulation::Test::SetResearchNodes(f.techs, {{0}});
    Simulation::Test::SetResearchNodes(f.culture, {{0}});
    owner.techs.acquired = {false};
    owner.culture.acquired = {false};
    ConstructionResults result;
    check(!q.CanConstruct(0, result) && result.technology == 0 && result.civic == 0 &&
          !q.CanConstruct(0, -1, true) &&
          q.CanConstruct(0, -1, true, {.ignore_tech = true, .ignore_civic = true}),
          "independent research requirements and bypass flags");
    owner.techs.acquired[0] = true;
    check(!q.CanConstruct(0, result) && result.technology == -1 && result.civic == 0,
          "research reads live technology");
    owner.culture.acquired[0] = true;
    check(q.CanConstruct(0, result), "research reads live civic");
    row.requires_adjacent_river = true;
    row.city_adjacent_terrain = 2;
    auto& center = f.yields.plots.at(f.map.GetPlotIndex(f.city.identity.location));
    f.plot.river = true;
    check(!q.CanConstruct(0, result) && result.blocked, "wonder river differs from city river");
    center.river = true;
    center.terrain = 2;
    check(!q.CanConstruct(0, -1), "city center is excluded from terrain scan");
    f.yields.plots.at(f.map.GetAdjacentPlot(f.city.identity.location, 5)->index).terrain = 2;
    check(q.CanConstruct(0, result) && q.CanConstruct(0, f.p->index), "last city neighbor accepted");
    row.government_tier_sorting = 4;
    const int sorting[]{4, 3};
    f.production.government_tier_sorting = sorting;
    f.policies.governments.resize(1);
    check(!q.CanConstruct(0, result), "no current government");
    owner.policies.current = 0;
    f.policies.governments[0].tier = 1;
    check(!q.CanConstruct(0, result), "tier compares sorting values");
    f.policies.governments[0].tier = 0;
    check(q.CanConstruct(0, result), "equal tier sorting");
    row.requires_religion = true;
    check(!q.CanConstruct(0, result), "religion must have been founded by owner");
    auto& rows = f.religions.religions.Edit();
    rows.push_back({1, 0, f.city.identity.location});
    check(q.CanConstruct(0, result), "owner founded religion");
    f.work.religious = true;
    check(!q.CanConstruct(0, result), "religious building requires city majority");
    f.city.faith.SetMajorityReligion(2);
    rows[0].enabled_buildings = {GameCore::BuildingTypes{0}};
    check(!q.CanConstruct(0, result) && !f.religions.IsEnabledByThisReligion(2, 0),
          "founder's religion cannot enable building for another majority");
    rows.push_back({2, 1, {}});
    rows.push_back({2, 2, {}});
    rows.back().enabled_buildings = {GameCore::BuildingTypes{1}, GameCore::BuildingTypes{0}};
    check(f.religions.IsEnabledByThisReligion(2, 0) && !f.religions.IsEnabledByThisReligion(2, 3) &&
          q.CanConstruct(0, result), "religion search continues through all matching records");
    f.city.buildings.entries.resize(2);
    f.city.buildings.SetBuildingLocation(1, f.p->index);
    f.city.buildings.entries[1].pillaged = true;
    const BuildingDefinition catalog[]{row, row};
    f.production.definitions = catalog;
    check(!q.CanConstruct(0, result) && result.blocked, "pillaged religious building still excludes another");
    check(!q.Front() && !q.HasBuildingBeenPlaced(0) && !f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(),
          "city eligibility preserves queue and RNG");
}

void selection() {
    Site f;
    auto& q = f.queue;
    const auto plot = f.p->index;
    CityBuildOperation build;
    BuildRequest request;
    check(build.MakeBuilding(0, plot, request), "make request");
    f.def.adjacent_district = 3;
    f.districts.districts.push_back(&f.district);
    f.state.complete = f.state.pillaged = true;
    ConstructionResults status;
    check(!q.CanConstruct(0, status) && status.pillaged && q.CanConstruct(0, -1, true),
          "queue reads adjacent district from wonder rules");
    f.districts.districts.clear();
    f.state.complete = f.state.pillaged = false;
    f.def.adjacent_district = -1;
    f.tile.flooded = true;
    f.city.buildings.SetBuildingLocation(0, plot);
    f.city.buildings.entries[0].pillaged = true;
    check(q.CanConstruct(0, -1) && !q.CanConstruct(0, plot), "repair skips only the automatic site scan");
    f.city.buildings.entries[0] = {};
    check(!q.CanConstruct(0, -1) && !build.CanStart(q, request) && !build.Start(q, request) &&
          !q.Front() && !f.plot.district && !q.HasBuildingBeenPlaced(0), "rejected before queue insertion");
    q.entries.push_back(*request.parameters);
    check(!q.OnNewFrontBuilding() && q.entries.empty(), "invalidated explicit site popped");
    f.tile.flooded = false;
    check(f.construction.Allows(0, plot) && f.construction.Allows(0, -1) &&
          q.CanConstruct(0, -1) && !q.CanConstruct(0, plot + 1), "scan versus explicit site");
    f.plot.feature = 1;
    check(!q.CanConstruct(0, -1) && q.CanConstruct(0, -1, true), "preview skips placement");
    q.SetModifierValidFeatureWonders(1, true);
    check(q.CanConstruct(0, plot), "feature permission consumed by queue");
    check(!f.construction.GetBestWonderLocation(0) && build.MakeBuilding(0, request) &&
          !build.Start(q, request) && !q.Front(), "automatic selector ignores feature modifier");
    f.def.valid_features.insert(1);
    check(f.construction.GetBestWonderLocation(0) == f.p, "first eligible site");
    const auto* existing = FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.city, 7);
    f.yields.plots.at(existing->index).wonder = 0;
    check(f.construction.GetBestWonderLocation(0) == existing, "existing site wins before eligibility scan");
    f.yields.plots.at(existing->index).wonder = -1;
    check(build.Start(q, request) && q.GetConstructionPlot(0) == plot && f.plot.feature == 1,
          "automatic site preserves permitted feature");
    check(q.JustRemoveBuilding(0, f.work) && !f.plot.district && f.plot.wonder == -1 &&
          !q.HasBuildingBeenPlaced(0), "remove live construction");
}

void placement_diagnostics() {
    using D = ProductionDiagnostics;
    Site f;
    D out;
    auto& q = f.queue;
    const auto probe = [&](int plot) { return q.CanConstruct(0, plot, false, {}, false, &out); };
    const auto site = [&](int i) {
        return static_cast<unsigned>(FoundCity::CityHexspace::GetPlotFromCityIndex(f.map, f.city, i)->index);
    };
    const auto mountain = site(7), potential = site(9), first = site(11), last = site(14);
    for (auto index : {mountain, potential, first, last}) {
        auto& tile = f.yields.plots.at(index);
        tile.owner = 0;
        tile.city_id = 42;
        tile.terrain = 0;
    }
    f.plot.owner = -1;
    f.builder.tiles.at(mountain).mountain = true;
    f.yields.plots.at(potential).city_id = UINT32_MAX;
    check(probe(-1) && out.values.size() == 3 &&
          std::get<D::Plots>(out.values.at(D::mountains)) == D::Plots{mountain} &&
          std::get<D::Plots>(out.values.at(D::potential_sites)) == D::Plots{potential} &&
          std::get<D::Plots>(out.values.at(D::valid_sites)) == D::Plots{first, last},
          "city scan partitions sites in city index order");
    out.values.clear();
    f.builder.tiles.at(first).flooded = f.builder.tiles.at(last).flooded = true;
    check(!probe(-1) && std::get<bool>(out.values.at(0x42fe8848)) && !out.values.contains(D::valid_sites) &&
          std::get<D::Messages>(out.values.at(D::failure)) ==
              D::Messages{{"LOC_BUILDING_CONSTRUCT_NO_SUITABLE_LOCATION"}},
          "no legal plots sets both message and invalid location flag");
    out.values.clear();
    check(!probe(first) && out.values.size() == 1 && std::get<bool>(out.values.at(D::invalid_location)),
          "failed explicit plot sets only the invalid location flag");

    out.values.clear();
    f.plot.owner = 0;
    f.plot.feature = 1;
    f.cities.features[1].removable = true;
    f.plot.resource = 0;
    f.builder.harvestable.insert(0);
    f.plot.improvement = 2;
    f.world.removable_improvements.insert(2);
    f.config.eras = {{0x901, 0}};
    f.config.start_eras = {{0x901, -4000}};
    f.config.start_era = 0;
    const int rates[]{0};
    const unsigned removals[]{1, 0};
    BuildingCosts costs{f.config, rates, removals};
    f.production.costs = &costs;
    f.completion.definition_cost = 100;
    TrainingDefinition builder{.hash = GameCore::Utilities::MakeHash("UNIT_BUILDER")};
    PlayerUnitProduction owner;
    owner.entries = {{.cost = 51}};
    UnitTraining units{{&builder, 1}, owner, nullptr};
    q.effects.units = &units;
    q.unit_modifiers.resize(1);
    int yields = 0;
    f.production.production_yield_q8 = [&] { ++yields; return 5 * 256; };
    check(q.CanConstruct(0, f.p->index, true, {}, false, &out) && out.values.empty() && !yields,
          "preview skips all placement probes");
    check(probe(f.p->index) && yields == 2 && out.values.size() == 1 &&
          std::get<D::Messages>(out.values.at(D::warning)) ==
              D::Messages{{"LOC_DISTRICT_ZONE_WILL_REMOVE_FEATURE", {1}},
                          {"LOC_DISTRICT_ZONE_WILL_HARVEST_RESOURCE", {0}},
                          {"LOC_DISTRICT_ZONE_WILL_REMOVE_IMPROVEMENT", {2}},
                          {"LOC_DISTRICT_ZONE_WILL_COST_EXTRA_PRODUCTION", {5, 25}}},
          "ordered removal warnings include turn and production cost differences");
    out.values.clear();
    q.SetModifierValidFeatureWonders(1, true);
    check(probe(f.p->index) && yields == 2 && std::get<D::Messages>(out.values.at(D::warning)).size() == 2 &&
          f.plot.feature == 1 && f.plot.resource == 0 && f.plot.improvement == 2 &&
          !q.Front() && !f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(),
          "retained feature skips surcharge and probes do not alter the site or RNG");
}

void placement_flags() {
    Site f;
    auto& queue = f.queue;
    const auto site = f.p->index;
    const auto center = f.map.GetPlotIndex(f.city.identity.location);
    f.row.requires_placement = false;
    f.work.center = -1;
    f.work.revealed = [](int) { return 7; };
    int reports = 0;
    f.work.report = [&](BuildingEvent event, int, int plot, int value) {
        if (event == BuildingEvent::revealed) {
            check(value == 7 && plot == center, "ordinary site reports full reveal state");
            ++reports;
        }
    };
    queue.entries = {{{ProductionKind::building, 0}, 0, site}};
    check(queue.OnNewFrontBuilding() && queue.GetConstructionPlot(0) == center && reports == 1 &&
          !f.plot.district, "placement flag is independent of wonder yield eligibility");
    f.row.rules.wonder = false;
    f.row.requires_placement = true;
    queue.SetConstructionPlot(0, -1);
    f.work.report = {};
    queue.Front()->plot = 999;
    check(!queue.OnNewFrontBuilding() && !queue.Front(), "invalid required site removes the order");
    int last = -1;
    f.work.report = [&](auto event, int, int, int value) {
        if (event == BuildingEvent::revealed) last = value;
    };
    check(queue.PreCreateBuilding(0, site, f.row.rules, f.completion) &&
          queue.GetConstructionPlot(0) == site && f.plot.wonder == 0 && last == 7,
          "non-wonder with placement uses map and start reports");
    f.work.visibility_disabled = true;
    last = -1;
    check(!queue.CreateBuilding(0, site, -7, false, false) && !queue.buildings_q8[0] && last == -1,
          "negative percentage writes zero and keeps saved site");
}

void coastal_completion() {
    Site f;
    ResourceClimate resources;
    GameCore::Map::Terrain::Manager coastManager{&f.map};
    GameCore::Game::Climate::Manager climate{resources, &f.yields};
    climate.BindTerrain(coastManager);
    f.world.climate = &climate;
    const int plot = f.p->index, submerged = f.neighbor(0)->index, foreign = f.neighbor(1)->index;
    f.other(0).owner = 0;
    f.other(0).city_id = f.city.key.id;
    f.other(1).owner = 1;
    f.other(1).city_id = f.city.key.id;
    coastManager.EditCoastalLowlands().EditList() = {{0, plot, true}, {1, submerged, false, true}, {2, foreign, true}};
    climate.EditValues().tiles_flooded = 2;
    f.row.rules.wonder = f.row.requires_placement = false;
    f.row.blocks_coastal_flooding = true;
    const int center = f.map.GetPlotIndex(f.city.identity.location);
    CoastalConstruction coast{f.production, climate, 0, center};
    std::vector<int> log;
    climate.effects.report_change = [&](int at, bool sea, bool value) {
        check(at == plot && !sea && !value, "flood cleared for this city only");
        log.push_back(1);
    };
    climate.effects.report_protection = [&](int at, bool value) {
        check(at == plot && value && coastManager.GetCoastalLowlands().GetCoastalLowLand(at)->protected_from_flooding,
              "protection flag precedes signal");
        log.push_back(2);
    };
    f.production.report_coastal = [&](auto event, int index, int site, int at, int percent) {
        check(index == 0 && site == center && at == plot, "coastal signal includes both locations");
        check(event == (percent == 25 ? BuildingEvent::coastal_progress : BuildingEvent::coastal_started),
              "coastal start and progress differ");
        log.push_back(percent);
    };
    climate.ClearCoastalFlooding(nullptr);
    climate.ClearFlood(f.city.key, foreign);
    climate.ClearFlood(f.city.key, -1);
    coast.Complete(submerged);
    coast.Changed(submerged, 10, false);
    check(log.empty() && coastManager.IsFlooded(foreign), "reject foreign flood and submerged reports");
    climate.ClearCoastalFlooding(&f.city);
    coast.Complete(plot);
    coast.Changed(plot, 25, false);
    climate.SetProtected(plot, true);
    climate.SetProtected(-1, true);
    check(log == std::vector{1,2,100,25} && climate.EditValues().tiles_flooded == 1, "coastal clearing and protection");
    resources.generating = true;
    climate.SetProtected(plot, false);
    climate.SetFlooded(plot, true);
    resources.generating = false;
    check(log.size() == 4 && !coastManager.GetCoastalLowlands().GetCoastalLowLand(plot)->protected_from_flooding,
          "generation suppresses reports only");
    log.clear();
    f.production.OnConstructionChanged(-1, center, 25, false);
    f.production.OnConstructionChanged(0, center, 25, false);
    check(log == std::vector{25}, "only valid barrier rows enumerate owned lowlands");
    log.clear();
    const auto owner = f.city.key;
    f.production.report_coastal = [](auto...) { throw std::runtime_error("unexpected fallback coastal event"); };
    climate.effects.report_coastal = [&](auto event, WorkerCityID city, int index, PlotCoord site,
                                         PlotCoord tile, int percent) {
        check(city == owner && index == 0 && site == f.city.identity.location && tile == f.p->location,
              "barrier event preserves city and both coordinates");
        check(event == (percent == 25 ? BuildingEvent::coastal_progress : BuildingEvent::coastal_started),
              "live climate receives progress and start events");
        log.push_back(percent);
    };
    check(!f.queue.CreateBuilding(0, -1, 25, false, false) && f.queue.GetProgress({ProductionKind::building, 0}) == 25 &&
          log == std::vector{0,25}, "creation emits coastal start and partial progress");
    check(f.queue.CreateBuilding(0, -1, 100, false, false) && log == std::vector{0,25,1,2,100} &&
          coastManager.IsFlooded(foreign) && !coastManager.IsFlooded(plot) && !coastManager.GetCoastalLowlands().GetCoastalLowLand(submerged)->protected_from_flooding,
          "barrier clears flooding before protecting all unsubmerged sites");
    GameCore::Game::Fallout::Manager fallout{f.map};
    f.world.fallout = &fallout;
    f.row.blocks_coastal_flooding = false;
    f.row.nuclear_reactor = true;
    f.production.culture_bomb_trigger = [](int) { return std::optional{true}; };
    f.production.culture_bomb = [&](int at, bool flag) {
        check(at == plot && flag && fallout.HasNuclearReactor(center) &&
              fallout.GetReactorByIndex(0)->owner == GameCore::PlayerTypes{0}, "reactor uses stored site before culture bomb");
        log.push_back(3);
    };
    f.production.OnConstructionComplete(f.queue, 0, plot, true);
    check(log.back() == 3 && fallout.GetReactorCount() == 1, "transfer processes ordinary rule effects");
}

void wonder_race() {
    Site f;
    auto& site = f.construction;
    auto& w = f.world;
    auto& other = f.cities.players[1].cities.try_emplace(42, WorkerCityID{1, 42},
        f.grants.State(1).religion).first->second;
    other.identity.location = {4, 4};
    const auto lost = f.neighbor(0)->index;
    auto& queue = other.queue;
    BuildingWork work;
    BuildingCompletion completion{.buildings = other.buildings, .game_era = 3, .work = &work};
    auto row = f.row;
    row.completion = &completion;
    Wonders::Construction construction{w, other};
    BuildingProduction production{std::span{&row, 1}};
    production.wonders = &construction;
    queue.effects.buildings = &production;
    const GameCore::City::BuildQueueNode order{{ProductionKind::building, 0}};
    queue.entries = {order, order};
    queue.construction_plots = {static_cast<short>(lost)};
    queue.buildings_q8 = {5 * 256 + 255};
    f.other(0).owner = 1;
    f.other(0).city_id = 42;
    f.other(0).wonder = 0;
    f.game.lists.alive = {0, 2, 1, 3};
    for (int player : {0, 1, 2}) f.processor.players[player].human = true;
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats{f.grants.State(1).treasury, congress};
    w.statistics[1] = &stats;
    std::vector<int> trace;
    using enum Simulation::Wonders::WonderNotice;
    w.has_met = [](int player, int owner) { return player == 1 && owner == 0; };
    w.notify = [&](auto notice, int recipient, WorkerCityID city, int index, int plot, int amount) {
        check(index == 0, "expected wonder");
        if (notice == salvage) {
            check(recipient == 1 && city.owner == 1 && plot == f.map.GetPlotIndex(
                f.cities.players.at(1).cities.at(city.id).identity.location), "salvage is sent at losing city center");
            trace.push_back(10 + amount);
        } else {
            check(city == f.city.key && plot == f.p->index, "completion identifies winner");
            trace.push_back(notice == own ? 1 : notice == met ? 2 : 3);
        }
    };
    work.remove = [&](int, int plot) {
        check(stats.IsWonderLostPlot(plot), "lost statistic before order cancellation");
        trace.push_back(4);
    };
    GameCore::Player::Influence influence;
    site.influence = &influence;
    f.city.ChangeWonderGrantEnvoys(-1);
    site.PostWonderConstructionComplete(0, false);
    check(!influence.GetTokensToGive() && f.city.GetWonderGrantEnvoys() == -1, "no negative envoy grant");
    f.city.ChangeWonderGrantEnvoys(3);
    site.PostWonderConstructionComplete(0, true);
    f.production.OnPostConstructionComplete(-1, false);
    site.WonderConstructionComplete(0, f.p->index, true);
    check(trace.empty() && !influence.GetTokensToGive() && queue.Front(), "transfer skips victory effects");
    site.observe_influence = [&](const auto&, auto signal) {
        if (signal == Influence::Signal::InfluenceChanged) trace.push_back(7);
    };
    f.work.game_constructed = [&](int, int, bool) {
        check(!queue.Front() && queue.salvage_q8 == 640 && !influence.GetTokensToGive(),
              "half of whole loser progress refunded before game signal");
        trace.push_back(5);
    };
    f.work.player_constructed = [&](int, unsigned) { trace.push_back(6); };
    check(f.queue.CreateBuilding(0, f.p->index, 100, false, false) &&
          trace == std::vector{1,3,2,4,12,5,6,7} && influence.GetTokensToGive() == 2 &&
          f.plot.wonder == 0 && f.other(0).wonder == -1 && stats.lost_plots == std::vector{lost},
          "alive order, cancellation across equal numeric city IDs, player signal and envoys");
    trace.clear();
    f.config.game_mode = 0xe9685ee7;
    f.processor.players[1].active = true;
    queue.buildings_q8[0] = 3 * 256 + 1;
    queue.SetConstructionPlot(0, lost);
    queue.entries = {{{ProductionKind::unit, 0}}};
    queue.units_q8 = {10};
    queue.effects.rules_for = [](const auto&) { return ProductionRules{10, 81}; };
    site.WonderConstructionComplete(0, f.p->index, false);
    check(trace == std::vector{3,2,4,11} && queue.units_q8[0] == 394 && queue.salvage_q8 == 640 &&
          !queue.buildings_q8[0] && stats.lost_plots == std::vector{lost, lost},
          "single-player omits own notice, active owner immediately receives saved-site refund");
    trace.clear();
    work.remove = {};
    queue.SetConstructionPlot(0, lost);
    queue.buildings_q8[0] = 255;
    w.RemoveWonderFromCities(0, f.city.key);
    check(trace.empty() && !queue.buildings_q8[0] && !queue.HasBuildingBeenPlaced(0) &&
          stats.lost_plots.size() == 2, "fractional progress neither refunded nor counted");
    queue.entries = {order};
    queue.buildings_q8[0] = 8 * 256;
    w.RemoveWonderFromCities(0, f.city.key);
    check(!queue.Front() && !queue.buildings_q8[0] && trace.empty(), "orders without a site are removed");
    auto& reused = f.cities.players[1].cities.try_emplace(0x30001, WorkerCityID{1, 0x30001},
        f.grants.State(1).religion).first->second;
    reused.queue.effects.buildings = &production;
    reused.queue.construction_plots = {static_cast<short>(lost + 1)};
    reused.queue.buildings_q8 = {512};
    queue.SetConstructionPlot(0, lost);
    queue.buildings_q8[0] = 512;
    f.processor.players[1].active = false;
    stats.lost_plots.clear();
    w.RemoveWonderFromCities(0, f.city.key);
    check(stats.lost_plots == std::vector{lost + 1, lost}, "recycled city slot order precedes serial order");
    f.production.OnPostConstructionComplete(0, false);
    check(influence.GetTokensToGive() == 4 && !f.gameplay.GetCallCount(), "post-construction dispatch");
}

void canal_connections() {
    Site f;
    f.zones[1].canal = true;
    f.zones[1].cost = 50;
    f.def.canal = true;
    f.world.canal_wonder_direction = [](const auto&) { return 0; };
    f.builder.harvestable.insert(0);
    const int first = f.neighbor(0)->index, second = f.neighbor(3)->index;
    py::DistrictState left{1}, right{1}, center{0, true};
    DistrictWork a{left, first}, b{right, second};
    f.districts.districts = {&a, &b};
    f.other(1).district = &center;
    f.world.MarkAdjacentCitiesNavigable(*f.p);
    check(f.cities.plots[f.neighbor(1)->index].valid_domains == 1 &&
          !f.cities.plots[first].valid_domains, "only adjacent city centers become navigable");
    std::vector<int> log;
    for (auto plot : {first, second}) {
        auto& tile = f.yields.plots[plot];
        tile.owner = f.city.key.owner;
        tile.city_id = f.city.key.id;
        tile.resource = 0;
        f.builder.tiles[plot].resource_count = 1;
    }
    f.world.can_connect_canal = [&](const auto& plot, const auto& neighbor, bool allow_district) {
        check(&neighbor == f.p && allow_district, "test against the canal wonder");
        return plot.index == first;
    };
    f.districts.set_district_type = [&](int type, int plot) {
        check(type == 1, "canal district");
        log.push_back(plot);
        return true;
    };
    check(f.queue.PreCreateCanalConnection(1, second, f.p->index) && f.other(3).resource == 0 &&
          log == std::vector{second}, "failed optional harvest check still places canal");
    log.clear();
    check(f.construction.OnPreCreateWonder(0, *f.p) && log == std::vector{first, second} &&
          f.other(0).resource == -1 && f.builder.tiles[first].resource_count == 0 && f.other(3).resource == 0,
          "opposite directions and conditional auto-harvest");
    log.clear();
    f.other(3).district = &center;
    f.world.shallow_terrains.insert(1);
    f.other(0).terrain = 1;
    check(f.construction.OnPreCreateWonder(0, *f.p) && log.empty(), "shallow water and cities skip connections");
    f.other(0).terrain = 0;
    f.other(3).district = &right;
    right.complete = true;
    f.production.OnConstructionComplete(f.queue, 0, f.p->index, true);
    check(log == std::vector{first} && left.complete && f.cities.plots[f.p->index].valid_domains == 1,
          "finish only adjacent unfinished canals even during transfer");
    f.def.canal = false;
    f.def.bridge = true;
    f.production.OnConstructionComplete(f.queue, 0, f.p->index, true);
    check(f.cities.plots[f.p->index].valid_domains == 5, "bridges add land access and preserve sea");
    f.def.canal = true;
    left.complete = false;
    f.game.lists.alive = {0};
    f.queue.construction_plots = {static_cast<short>(f.p->index)};
    f.world.destroy_district = [&](auto& city, int plot) {
        check(&city == &f.city && plot == first, "loser removes only incomplete connection");
        log.push_back(plot);
    };
    f.world.RemoveWonderFromCities(0, {1, 42});
    check(log == std::vector{first,first}, "cancel canal connection with the losing site");
}

void wonder_free_plots() {
    Site f;
    const auto left = f.neighbor(0)->index, right = f.neighbor(1)->index;
    int requests = 0;
    f.cities.buyable = [&](const auto& city) {
        check(!city.buildings.HasBuilding(0), "acquisition before placement");
        return std::vector{requests++ ? right : left};
    };
    f.cities.workers = [](auto&) {
        return WorkerInputs{.food_surplus_q8 = [] { return 0; }};
    };
    f.gameplay.Initialize(123);
    auto expected = f.gameplay;
    (void)expected.Get(1);
    (void)expected.Get(1);
    check(f.queue.CreateBuilding(0, f.p->index, 100, false, false) &&
          f.cities.plots[left].purchased == f.city.key && f.cities.plots[right].purchased == f.city.key &&
          f.city.turn.culture.plots_acquired == 2 && requests == 2 &&
          f.gameplay.GetCallCount() == 2 && f.gameplay == expected && !f.map_rng.GetCallCount(),
          "two free plots use city acquisition and gameplay draws");
}

void construction() {
    Site f;
    auto& q = f.queue;
    const int index = f.p->index;
    auto& site = f.construction;
    f.plot.feature = f.cities.plots[index].feature = 0;
    f.cities.features[0].removable = true;
    f.plot.resource = 0;
    f.tile.resource_count = 1;
    f.builder.harvestable.insert(0);
    f.plot.improvement = 1;
    f.world.removable_improvements.insert(1);
    f.other(1).feature = 1;
    q.ChangeWonderAdjacentNaturalWonderProductionModifier(50, GameCore::FeatureTypes(1));
    q.ChangeRiverWonderProductionModifier(100);

    std::vector<int> order;
    site.pre_create = [&](int, int) { order.push_back(1); };
    f.builder.destroyed = [&](const auto&, int, int, bool) { order.push_back(2); };
    f.districts.completed = [&](auto&) { order.push_back(3); };
    f.work.report = [&](BuildingEvent event, int, int, int) {
        if (event == BuildingEvent::started) {
            check(q.GetConstructionPlot(0) == index && f.plot.wonder == 0 && f.plot.resource == 0, "site first");
            order.push_back(4);
        } else if (event == BuildingEvent::feature_removed) {
            check(f.plot.feature == 0 && f.plot.resource == 0, "announce before clearing");
            order.push_back(5);
        }
    };
    auto started = f.game.GetSignals().wonder_started.Subscribe([&](auto* city, GameCore::BuildingTypes building) {
        check(city == &f.city && building == GameCore::BuildingTypes{0} &&
              f.plot.feature == -1 && f.cities.plots[index].feature == -1 &&
              f.plot.resource == -1 && f.tile.resource_count == 0, "cleared before wonder start signal");
        order.push_back(6);
    });
    site.reallocate_citizens = [&] { order.push_back(7); };
    CityBuildOperation operation;
    BuildRequest request;
    check(operation.MakeBuilding(0, index, request) && operation.Start(q, request) &&
          order == std::vector{1,2,3,4,5,6,7}, "placement order");
    check(q.PreCreateBuilding(0, index, f.row.rules, f.completion) && site.Start(0, -1, f.work) &&
          order == std::vector{1,2,3,4,5,6,7,7,7}, "resume only reallocates");
    check(q.GetTurnsLeft(f.row.rules, 10 * 256) == 7, "adjacency affects estimate");
    f.plot.river = true;
    check(q.GetTurnsLeft(f.row.rules, 10 * 256) == 4 &&
          !q.AddProgress(f.row.rules, 10 * 256) && q.buildings_q8[0] == 30 * 256,
          "live adjacency and river affect estimate and progress");
    check(!f.yields.IsWonderComplete(f.plot), "placed but not built");
    f.city.per_wonder = {10, -5};
    f.city.ChangeYieldPerWonderComplete(GameCore::YieldTypes(0), 5);
    check(f.city.GetYieldPerWonderComplete(GameCore::YieldTypes(0)) == 15, "wonder yield table");
    const std::array<int, 2> building_yields{0, 90};
    f.completion.yield_percent = building_yields;
    f.completion.definition_cost = 120;
    site.acquire_plots = [&](int count, bool flag) {
        check(count == 2 && !flag && !f.city.buildings.HasBuilding(0), "tile grant first");
        order.push_back(8);
    };
    f.completion.grant_yield = [&](int yield, int amount) {
        check(order.back() == 8 && yield == 0 && amount == 18 * 256 && !f.city.buildings.HasBuilding(0),
              "wonder percentage of definition cost before location");
        order.push_back(9);
    };
    check(q.AddProgress(f.row.rules, 25 * 256) && order.back() == 9 && f.yields.IsWonderComplete(f.plot) &&
          f.city.buildings.GetBuildingLocation(0) == index && f.city.buildings.GetEraCreated(0) == 3 &&
          !q.HasBuildingBeenPlaced(0) && !q.Front(), "completion");
    check(!f.gameplay.GetCallCount() && !f.map_rng.GetCallCount(), "no construction RNG");
}
} // namespace

int main() {
    feature_permissions();
    multipliers();
    improvement();
    ownership();
    land();
    features();
    district_and_resource();
    water();
    permissions();
    clearing_diagnostics();
    setter();
    district_removal();
    setter_effects();
    building_location();
    building_removal();
    coastal_sites();
    city_requirements();
    selection();
    placement_diagnostics();
    placement_flags();
    coastal_completion();
    wonder_race();
    canal_connections();
    wonder_free_plots();
    construction();
}
