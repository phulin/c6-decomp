#include "c6/builder_operations.hpp"
#include "c6/terrain.hpp"
#include "c6/trade.hpp"
#include "c6/trade_effects.hpp"
#include "c6/unit_activation.hpp"
#include "c6/unit_pillage.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::builder;
namespace init = c6::initialization;
namespace ops = c6::skip_turn;
namespace py = c6::plot_yield;
namespace uo = c6::unit_operations;

constexpr Hash actor = 262146, city_id = 65536;
constexpr PlotCoord home{0, 6}, next{11, 6};
constexpr Hash forest_hash = 0x2c5b585e, route_hash = 0x06e68aef, remove_hash = 0xb1a33524,
               adjacent_hash = 0x38541ac6;
constexpr ops::Event observer_event{ops::EventType(0xb6b48d9c), 0, home.x, home.y};
constexpr auto charges = static_cast<ops::EventType>(0xb2176dc4);
constexpr auto consumed = static_cast<ops::EventType>(0xc1300ee7);

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, combat::HealthEffects,
                 movement::Reporter, ops::Effects {
    init::Configuration config;
    Processor processor;
    Random gameplay{true}, map_rng;
    Map map{12, 12, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules yields{map, defs};
    py::Player viewer;
    World build{cities, yields};
    visibility::Manager sight{game};
    harvest::World harvest{build, sight};
    wonders::World land{build};
    terrain::Builder terrain{harvest, land};
    Planting planting{terrain};
    unit_pillage::World pillage{build, *this};
    ResourceClimate climate;
    Routes routes{pillage, climate};
    PlayerResources stock{Economic{100}, {ResourceConsumption{true, 0, 1, 50}, std::nullopt}};
    uo::Definitions operations{{{route_hash}, {forest_hash}, {adjacent_hash}, {remove_hash}}};
    uo::Registry registry{operations};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    ops::PathCache cache;
    std::vector<ops::Event> events;
    std::function<void(ops::Event)> on_report{};
    std::vector<movement::Event> moves;
    const Plot& source = *map.GetPlot(home);
    const Plot& target = *map.GetPlot(next);
    py::Plot& plot = yields.plots.at(source.index);
    py::Plot& adjacent = yields.plots.at(target.index);

    Fixture() {
        config.slots[0] = init::Slot{3, 1, 2, init::major};
        config.eras = {{111, 20}, {222, 10}, {333, 30}};
        game.players[0].era = 0;
        game.grants = &grants;
        game.allocation = {0};
        game.lists.alive = game.lists.ever_alive = {0};
        game.local_observer = 0;
        sight.Initialize(12, 12, true, false);
        processor.players[0].valid = true;
        techs.definitions = {{25}};
        techs.nodes = {{0}};
        culture.definitions.resize(2);
        culture.nodes = {{0}, {1}};
        grants.types.resize(2);
        auto& type = grants.types[0];
        type.hash = init::MakeHash("UNIT_BUILDER");
        type.formation_class = init::MakeHash("FORMATION_CLASS_CIVILIAN");
        type.base_moves = 2;
        type.build_charges = 2;
        grants.types[1].hash = 0x1234;
        auto& state = grants.State(0);
        state.units.emplace(actor, StartingUnit{0, 0, actor});
        state.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = home;
        grants.occupants.AddUnit({0, actor}, home, 0, map);
        grants.layer_zero_counts[source.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        defs.terrains = {{0x3000}, {0x3001, true}};
        defs.features = {{0x1000}, {init::MakeHash("FEATURE_FOREST")}};
        terrain.features.resize(2);
        terrain.features[1].valid_terrains = {0};
        defs.districts = {{py::city_center}, {0x7000}};
        defs.yields = {{py::food}, {py::production}};
        defs.improvements = {{0x2010, {{1, 2}}}, {0x2011}};
        defs.resources = {{0x4400, 0x5500, "strategic", 0}, {0x4401, 0x5501, "bonus"}};
        viewer.techs = &state.techs;
        viewer.culture = &state.culture;
        viewer.unlocked.resize(2);
        yields.techs = &techs;
        yields.culture = &culture;
        yields.players.slots[0] = {0, &viewer};
        for (auto& p : yields.plots) p.terrain = 0;
        plot.owner = adjacent.owner = 0;
        build.definitions.resize(2);
        for (auto& row : build.definitions) {
            row.units = {{0}};
            row.terrains = {{0}};
        }
        build.definitions[0].adjacent_plot = true;
        build.players[0].stock = &stock;
        routes.definitions = {{0x3333, 1}, {0x4444, 3, 0, 0, 1, true, true, true, true, 0.25f}};
        routes.builders = {{0, 0}, {0, 1}};
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        registry.Initialize();
        registry.RegisterAvailable({.build = &build, .planting = &planting, .routes = &routes});
        registry.Bind(context);
        gameplay.Initialize(123456);
        gameplay.calls = 5;
        moves.clear();
        events.clear();
    }

    init::GrantPlayer& roster() { return grants.players.at(0); }
    StartingUnit& unit() { return roster().units.at(actor); }
    ops::Manager manager() {
        return {roster().movement.units.at(actor), unit().operations, &cache, context, *this};
    }
    void Kill(combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const combat::MeleeUnit&) override { return false; }
    void ClearOperations(combat::MeleeUnit&) override {}
    void UnitHealed(const combat::MeleeUnit&, Id, Id) override {}
    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override { throw std::runtime_error("setup"); }
    void Send(movement::Event event) override { moves.push_back(event); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(religion::CityReligion&, Id, Id) override {}
    void ReportReligion(const religion::CityReligion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const religion::CityReligion&, const religion::CityReligion&, Id, bool) const override {
        return 0;
    }
    std::optional<bool> CanStartOperation(Id, Id, Id) override { return true; }
    void Send(Id, Hash, ops::Event event) override {
        events.push_back(event);
        if (on_report) on_report(event);
    }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void requests() {
    Fixture f;
    uo::Definitions empty{{}};
    uo::Registry missing{empty};
    ops::Request out{ops::Operation{12}};
    check(!BuildRoute::MakeRequest(missing, out) && !BuildImprovementAdjacent::MakeRequest(missing, 0, next, out)
          && out.runtime_id == 12, "missing registrations preserve the output request");
    check(PlantForest::GetOperationHash() == forest_hash && RemoveImprovement::GetOperationHash() == remove_hash &&
          BuildRoute::GetOperationHash() == route_hash && BuildImprovementAdjacent::GetOperationHash() == adjacent_hash,
          "native operation hashes");
    check(PlantForest::Create(f.planting)->hash == forest_hash && RemoveImprovement::Create(f.build)->hash == remove_hash &&
          BuildRoute::Create(f.routes)->hash == route_hash &&
          BuildImprovementAdjacent::Create(f.build, &f.routes)->hash == adjacent_hash, "handler factories");
    check(BuildRoute::GetOperationType(f.context) == 0 && PlantForest::GetOperationType(f.context) == 1 &&
          BuildImprovementAdjacent::GetOperationType(f.context) == 2 &&
          RemoveImprovement::GetOperationType(f.context) == 3, "bound operation IDs");
    check(PlantForest::MakeRequest(f.context).runtime_id == 1 &&
          RemoveImprovement::MakeRequest(f.context).runtime_id == 3, "parameterless requests");
    check(PlantForest::Register(f.registry, f.planting) && RemoveImprovement::Register(f.registry, f.build) &&
          BuildRoute::Register(f.registry, f.routes) && BuildImprovementAdjacent::Register(f.registry, f.build, &f.routes),
          "re-register active handlers");
    f.registry.Bind(f.context);
    BuildRoute route(f.routes);
    check(route.GetRequestRouteType({}) == -1, "null route parameters");
    route.SetAsRequestRouteType({}, 3);
    auto parameters = route.MakeParameters();
    route.SetAsRequestRouteType(parameters, 1);
    check(parameters->Read({}) && route.GetRequestRouteType(parameters) == 1, "absent key preserves route");
    RouteParameters direct(f.routes);
    check(direct.Read({{0x27394309, 0x3333}}) && direct.route == 0, "route type from hash");
    check(f.registry.MakeRequest(route_hash, {{0x27394309, 0x4444}, {uo::key::modifiers, 17}}, out) &&
          route.GetRequestRouteType(out.parameters) == 1 && out.parameters->modifiers == 17,
          "inherited route parameter reader");
    std::stringstream route_bytes;
    out.parameters->WriteStream(route_bytes);
    direct.ReadStream(route_bytes);
    check(direct.route == 1 && direct.modifiers == 17 &&
          route_bytes.str() == std::string("\1\0\0\0\x11\0\0\0\x44\x44\0\0", 12),
          "route hash follows modifiers");
    check(route.MakeRequest(f.registry, out) && out.runtime_id == 0 && out.parameters &&
          route.GetRequestRouteType(out.parameters) == 0, "fresh route parameters");
    BuildImprovementAdjacent adjacent(f.build);
    check(adjacent.GetImprovementReference(0x2011) == 1 && adjacent.GetImprovementReference(0) == 0 &&
          adjacent.GetImprovementReference(-1) == -1, "adjacent reference");
    auto fresh = adjacent.MakeParameters();
    check(!fresh->target.IsValid() && fresh->improvement == 0, "default location and zeroed improvement");
    AdjacentParameters supplied(f.build);
    check(supplied.Read({{uo::key::improvement, 0x2011}, {uo::key::x, 5}}) &&
          !supplied.target.IsValid() && supplied.improvement == 1 && supplied.Read({}) &&
          supplied.improvement == -1, "incomplete coordinates and absent improvement");
    check(f.registry.MakeRequest(adjacent_hash,
          {{uo::key::improvement, 0x2010}, {uo::key::x, 11}, {uo::key::y, 6}}, out) &&
          out.parameters->target == next && out.parameters->improvement == 0, "parsed target");
    auto before = out.parameters;
    check(adjacent.MakeRequest(f.registry, 0x2011, home, out) && out.runtime_id == 2 &&
          out.parameters->target == home && out.parameters->improvement == 0x2011 &&
          before->improvement == 0, "explicit request preserves supplied key and replaces parameters");
    std::stringstream adjacent_bytes;
    out.parameters->WriteStream(adjacent_bytes);
    supplied.ReadStream(adjacent_bytes);
    check(supplied.improvement == 1 && supplied.target == home && adjacent_bytes.str().size() == 20,
          "adjacent improvement hash and plot");
}

void forest() {
    Fixture f;
    PlantForest handler(f.planting);
    auto m = f.manager();
    auto& unit = f.unit();
    auto& b = f.planting;
    Id missing = -1;
    b.add_civic[1] = 0;
    check(!b.CanPlayerAddFeature(1, nullptr, 0, false) &&
          !b.CanPlayerAddFeature(1, &f.source, 0, true, &missing) && missing == 0, "missing add civic");
    check(!b.CanUnitAddFeature(1, nullptr, &unit, false) && !b.CanUnitAddFeature(1, &f.source, nullptr, false) &&
          !handler.CanStart(m, {}, home, true), "unit and visible-only eligibility");
    b.unlocks[0] = {{0, 1}, {1, 0}, {1, 1}};
    check(!b.HasFeaturesModifiedUnlock(0, 1), "locked overrides");
    f.roster().culture.acquired[1] = true;
    check(b.HasFeaturesModifiedUnlock(0, 1) && b.CanUnitAddFeature(1, &f.source, &unit, true),
          "later modified civic unlock");
    f.plot.owner = 1;
    check(!b.CanUnitAddFeature(1, &f.source, &unit, false), "foreign tile");
    f.plot.owner = 0;
    f.build.tiles[f.source.index].flooded = true;
    check(!handler.CanStart(m, {}, home, false), "flooded tile");
    f.build.tiles[f.source.index].flooded = false;
    f.plot.resource = 1;
    check(!handler.CanStart(m, {}, home, false), "visible resource");
    f.plot.resource = 0;
    check(handler.CanStart(m, {}, home, false), "unrevealed resource");
    f.plot.resource = -1;
    f.plot.improvement = 1;
    check(!b.CanPlayerAddFeature(1, &f.source, 0, false), "existing improvement");
    f.plot.improvement = -1;
    py::DistrictState district{1};
    f.plot.district = &district;
    check(!handler.CanStart(m, {}, home, false), "district");
    f.plot.district = nullptr;
    unit.great_person_class = unit.great_person_individual = 0;
    check(!handler.CanStart(m, {}, home, false), "great person");
    unit.great_person_class = -1;
    f.grants.types[0].formation_class = 0;
    check(!handler.CanStart(m, {}, home, false), "formation");
    f.grants.types[0].formation_class = init::MakeHash("FORMATION_CLASS_CIVILIAN");
    b.SetFeatureHasBeenAdded(f.source, true);
    b.SetFeatureHasBeenAdded(f.source, false);
    check(!f.harvest.feature_plots.at(f.source.index).added, "reset added flag");
    f.game.visibility = &f.sight;
    f.sight.EditVisibility(0).SetGroupVisibilityCount(visibility::combined, f.source.index, 1);
    f.on_report = [&](ops::Event event) {
        if (event.type == ops::EventType::started)
            f.sight.EditVisibility(0).SetGroupVisibilityCount(visibility::combined, f.source.index, 0);
    };
    bool reported = false;
    f.harvest.terrain_report = [&](Hash event, PlotCoord location, Id value) {
        if (event == 0x878cd252 && value == 0) {
            reported = true;
            check(f.harvest.feature_plots.at(f.source.index).added && f.plot.feature == -1 &&
                  location == home && f.events.size() == 3, "report after marking and before terrain write");
        }
    };
    ops::StartData data;
    handler.Start(m, {}, data);
    check(data.action && !data.remove && reported && f.plot.feature == 1 &&
          f.cities.plots[f.source.index].feature == 1 && unit.build_charges == 1 && !m.unit.CanMove() &&
          f.events == std::vector<ops::Event>{observer_event, {ops::EventType::started, forest_hash, 0},
              {ops::EventType(0x981a9186), 0xeebd0d4c}, {charges, 0, 1, 2}},
          "planting leaves removal flag alone and spends one charge");
    Fixture g;
    g.game.local_observer = 1;
    g.processor.local_player = 0;
    g.game.visibility = &g.sight;
    auto actor = g.manager();
    g.unit().build_charges = 1;
    actor.unit.combat = 10;
    auto request = PlantForest::MakeRequest(g.context);
    check(actor.CanStart(request), "manager resolves plot");
    actor.operations.queue.emplace_back(request);
    actor.Start(data);
    check(std::ranges::none_of(g.events, [](const ops::Event& event) {
        return event == observer_event || event.type == ops::EventType(0x981a9186);
    }),
          "foreign observer and fog suppress planting reports");
    check(g.unit().operations.delayed_death && g.events.back().type == consumed && g.gameplay.calls == 5,
          "last planting charge exhausts even combat units without drawing RNG");
}

void removal() {
    Fixture f;
    RemoveImprovement handler(f.build);
    auto m = f.manager();
    auto legal = [&] { return handler.CanStart(m, {}, home, true); };
    check(!legal() && !handler.CanStart(m, {}, {}, false), "no improvement or plot");
    f.build.SetImprovementType(&f.source, 0, 0, -1, false);
    auto& row = f.build.definitions[0];
    check(!row.IsRemovable() && !legal(), "removal definition");
    row.removable = true;
    f.unit().build_charges = 0;
    check(!legal(), "requires at least one charge");
    f.unit().build_charges = 1;
    auto& tile = f.build.tiles[f.source.index];
    tile.fallout = true;
    check(!legal(), "fallout");
    tile.fallout = false;
    tile.flooded = true;
    check(!legal(), "flooded");
    tile.flooded = false;
    f.plot.owner = -1;
    check(legal(), "improvement owner on unowned tile");
    f.build.SetImprovementOwner(f.source, -1);
    check(!legal(), "unowned tile");
    py::Player other;
    f.yields.players.slots[1] = {1, &other};
    f.plot.owner = 1;
    check(!legal(), "foreign plot");
    other.suzerain = 0;
    check(legal(), "suzerain");
    f.plot.owner = 0;
    check(legal(), "plot owner");
    f.build.destroyed = [&](const Plot&, Id, Id type, bool) {
        check(type == 0 && f.events.size() == 2 && m.unit.CanMove(), "destruction before finishing moves");
    };
    ops::StartData data;
    handler.Start(m, {}, data);
    check(data.action && data.remove && f.plot.improvement == -1 && !m.unit.CanMove() &&
          f.unit().build_charges == 1 && f.events == std::vector<ops::Event>{
          {ops::EventType(0xb6b48d9c), 0, home.x, home.y}, {ops::EventType::started, remove_hash, 0}},
          "remove without charge cost");
    data = {};
    handler.Start(m, {}, data);
    check(data.remove && !data.action && f.events.size() == 3 && f.events.back() == f.events.front() &&
          f.gameplay.calls == 5, "already cleared target still reports to owner");
    f.game.local_observer = 1;
    handler.Start(m, {}, data);
    check(f.events.size() == 3, "foreign observer skips report");
}

void route_selection() {
    Fixture f;
    auto& routes = f.routes;
    auto& road = f.pillage.routes[f.source.index];
    const auto& rail = routes.definitions[1];
    check(rail.GetPlacementValue() == 3 && rail.IsBuildOnlyWithUnit() && rail.IsSupportsBridges() &&
          rail.IsPlacementRequiresRoutePresent() && rail.IsPlacementRequiresOwnedTile() &&
          rail.GetBuildWithUnitChargeCost() == 1 && RouteCost{1, 0, 5}.GetBuildWithUnitCost() == 5,
          "route definition fields");
    check(routes.GetTypeIndex(0) == 0 && routes.GetTypeIndex(0x4444) == 1 &&
          routes.GetIndex(0x3333) == 0 && routes.GetIndex(77) == -1 && routes.GetIndex(0x9999) == -1,
          "route indices and definition hashes");
    check(!routes.CanHaveRoute(nullptr, -1) && !routes.CanHaveRoute(home, 1) &&
          routes.CanHaveRoute(&f.source, 0) && !routes.CanHaveRoute(home, 2), "presence and bounds");
    check(routes.GetBestRouteToBuild(nullptr, 0, 0) == -1 &&
          routes.GetBestRouteToBuild(home, -1, 0) == -1 && routes.GetBestRouteToBuild(home, 0, 0) == 0,
          "route selection without a base road");
    std::vector<Id> changed;
    routes.route_changed = [&](PlotCoord location, Id type, Id owner) {
        check(location == home && owner == 0 && road.type == type, "signal sees new route");
        changed.push_back(type);
    };
    routes.SetRouteType(home.x, home.y, 0, 0);
    check(routes.route_era.at(f.source.index) == 1 && routes.GetBestRouteToBuild(&f.source, 0, 0) == 0,
          "chronological first era and locked upgrade");
    f.roster().techs.acquired[0] = true;
    check(routes.GetBestRouteToBuild(home, 0, 0) == 1 && routes.GetBestRouteToBuild(home, 0, -1) == 0,
          "unit-only route");
    f.game.players[0].era = 1;
    check(routes.GetBestRouteToBuild(home, 0, 0) == 0, "era comparisons use chronology");
    f.game.players[0].era = 2;
    f.plot.owner = 1;
    check(routes.GetBestRouteToBuild(home, 0, 0) == 0, "owned placement");
    f.plot.owner = 0;
    road.movement.pillaged = true;
    routes.SetRouteType(home, 0, 0);
    check(road.IsRoutePillaged() && changed.size() == 1, "same type does not repair");
    routes.SetRouteType(&f.source, 1, 0);
    check(!road.IsRoutePillaged() && road.movement.bridged && road.movement.cost == 0.25f &&
          routes.route_era.at(f.source.index) == 0 && !routes.CanHaveRoute(home, 0) &&
          routes.CanHaveRoute(home, 1), "upgrade clears pillage and disallows downgrade");
    routes.SetRouteType(home, -1, 0);
    check(!road.IsRoute() && !road.movement.bridged && !road.movement.cost &&
          routes.route_era.at(f.source.index) == -1 && changed == std::vector<Id>{0, 1, -1}, "remove route");
    routes.world_builder_active = true;
    routes.SetRouteType(home, 0, 0);
    check(changed.size() == 3 && road.type == 0, "world builder suppresses route signal");
    f.plot.owner = 1;
    routes.definitions.push_back({0x5555, 3, 0, -1, 0, false, true});
    routes.definitions.push_back({0x6666, 3, 0, -1, 0, false, true});
    routes.improved_level[1] = 2;
    check(routes.GetImprovedRouteLevel(0) == 0 && routes.GetImprovedRouteLevel(1) == 2 &&
          routes.GetBestRouteToBuild(home, 0, 0) == 3, "owner trade upgrade takes last exact match");
    routes.improved_level[1] = 1;
    check(routes.GetBestRouteToBuild(home, 0, 0) == 0, "trade upgrade does not round up");
    f.plot.terrain = 1;
    check(routes.CanHaveRoute(home, -1) && !routes.CanHaveRoute(home, 0), "water permits removal");
}

void route_connectivity() {
    Fixture f;
    auto& r = f.routes;
    auto neighbor = [&](Id dir) { return f.map.GetAdjacentPlot(home, dir); };
    auto& roads = f.pillage.routes;
    auto bits = r.CalculateRouteConnectivity(nullptr, 0x3f);
    check(bits.GetHighBits() == 0 && bits.GetLowBits() == 0, "null connectivity");
    roads[f.source.index].type = 0;
    roads[neighbor(5)->index].type = 1;
    roads[neighbor(5)->index].movement.pillaged = true;
    std::vector<PlotCoord> updates;
    r.connection_update = [&](PlotCoord q, Id high, Id low) {
        updates.push_back(q);
        if (updates.size() == 1)
            check(high == 0x30000000 && low == 0, "single neighbor points back to the center");
    };
    bits = r.CalculateRouteConnectivity(&f.source, 0x20);
    check(bits.GetHighBits() == 0x60000000 && bits.GetLowBits() == 0 &&
          updates == std::vector{neighbor(5)->location}, "pillaged neighbor still connects");
    for (Id i = 0; i < 5; ++i) roads[neighbor(i)->index].type = 0;
    bits = r.CalculateRouteConnectivity(&f.source, 0x09);
    check(bits.GetHighBits() == 0x0fffffff && bits.GetLowBits() == -1 &&
          updates == std::vector{neighbor(5)->location, neighbor(0)->location, neighbor(3)->location},
          "mask selects reports only, without a second hop");
    f.game.visibility_disabled = true;
    bits = r.CalculateRouteConnectivity(&f.source, 0x3f);
    check(updates.size() == 3 && bits.GetLowBits() == -1, "disabled reports preserve bits");
    f.game.visibility_disabled = false;
    r.connection_report = [&](Hash event, PlotCoord p, Id high, Id low) {
        check(event == 0x5d0f4014 && p == home && high == 0x0fffffff && low == -1,
              "builder uses computed connections");
        updates.push_back(p);
    };
    check(r.RestoreVisualState(f.source, false) && updates.size() == 7 && updates.back() == home,
          "three masked neighbors before center");
    updates.clear();
    r.connection_update = [&](PlotCoord p, Id, Id) {
        updates.push_back(p);
        roads[neighbor(5)->index].type = -1;
    };
    bits = r.CalculateRouteConnectivity(&f.source, 0x21);
    check(updates == std::vector{neighbor(0)->location} && bits.GetHighBits() == 0x0fffffff,
          "report rechecks live neighbor after callback, center retains original snapshot");
    f.game.map = nullptr;
    bits = r.CalculateRouteConnectivity(&f.source, 0x3f);
    check(bits.GetHighBits() == 0 && bits.GetLowBits() == 0, "detached map");
}

void route_upgrades() {
    Fixture f;
    auto& r = f.routes;
    check(r.GetBestRoutePossibleInGame() == 1, "unrestricted maximum includes locked unit routes");
    r.definitions.push_back({0x5500, 3});
    check(r.GetBestRoutePossibleInGame() == 1, "first maximum wins ties");
    auto& roads = f.pillage.routes;
    roads[f.source.index].type = roads[f.target.index].type = roads[0].type = 0;
    roads[f.source.index].movement.pillaged = true;
    f.yields.plots[0].owner = 1;
    f.yields.plots[1].owner = 0;
    f.yields.plots[2].owner = 0;
    f.yields.plots[2].terrain = 1;
    roads[2].type = 0;
    std::vector<Id> order;
    r.route_changed = [&](PlotCoord p, Id type, Id player) {
        const Id index = f.map.GetPlotIndex(p);
        check(player == 0 && type == 2 && !roads[index].IsRoutePillaged(), "signal before repillage");
        order.push_back(index);
    };
    r.UpgradePlayerRoutes(0);
    r.UpgradePlayerRoutes(0);
    check(order == std::vector{f.source.index, f.target.index} &&
          roads[f.source.index].IsRoutePillaged() && !roads[f.target.index].IsRoutePillaged() &&
          roads[0].type == 0 && !roads[1].IsRoute() && roads[2].type == 0,
          "existing owned roads only, in plot order, preserving pillage");
    r.definitions = {{1, -1}, {2, -2}};
    check(r.GetBestRoutePossibleInGame() == -1, "unavailable placements");
    r.definitions.clear();
    check(r.GetBestRoutePossibleInGame() == -1 && f.gameplay.GetCallCount() == 5,
          "no cached result or random call");
}

void grant_routes() {
    Fixture f;
    auto& roads = f.routes;
    trade::Manager game{f.map};
    auto& roster = f.cities.players[0].cities;
    auto& source = roster.try_emplace(7, WorkerCityID{0,7}, f.roster().religion).first->second;
    auto& capital = roster.try_emplace(9, WorkerCityID{0,9}, f.roster().religion).first->second;
    source.trade.plot = f.source.index;
    capital.trade.plot = f.target.index;
    f.game.players[0].city_order = {7, 9};
    game.cities = {source.trade, capital.trade};
    trade_effects::GrantCityRoadToCapital road;
    Id requests = 0;
    game.effects.find_path = [&](auto a, auto b) {
        check(a == source.key && b == capital.key, "road goes toward the owner's capital");
        ++requests;
        return trade::Path{f.source.index, f.target.index};
    };
    check(!road.Apply(source, game, roads) && !requests, "missing capital");
    capital.identity.capital = true;
    f.game.map = nullptr;
    check(!road.Apply(source, game, roads) && !requests, "missing map");
    f.game.map = &f.map;
    check(!road.Apply(source, game, roads) && requests == 1 &&
          !road.Remove() && !road.SupportsRemove() && f.pillage.routes.at(f.source.index).type == 0 &&
          f.pillage.routes.at(f.target.index).type == 0, "capital road persists");

    game.players[0].Initialize(0, true, {});
    trade_effects::GrantCityTradingPost post;
    Id changes = 0;
    game.effects.post_changed = [&](auto key, Id player, bool value) {
        check(key == source.key && !player && value && source.trade.posts[0] &&
              game.cities[0].HasActiveTradingPost(0, game), "post before report");
        ++changes;
    };
    check(!post.Apply(source, &game) && !post.Apply(source, &game) && !post.Remove() &&
          !post.SupportsRemove() && source.trade.posts[0] && !source.trade.posts[1] &&
          changes == 1 && f.gameplay.GetCallCount() == 5, "post grant is permanent and idempotent");
}

void radius_routes() {
    Fixture f;
    trade_effects::GrantRouteInRadius effect;
    auto& roads = f.routes;
    auto& states = f.pillage.routes;
    std::vector<Id> order;
    roads.route_changed = [&](PlotCoord at, Id type, Id player) {
        check(type == 1 && player == (order.empty() ? 0 : 2), "read center owner before each write");
        order.push_back(f.map.GetPlotIndex(at));
        f.plot.owner = 2;
    };
    check(effect.Initialize({}) && effect.radius == 0 && effect.route == -1 &&
          effect.Apply(&f.source, roads) && effect.Initialize({.radius_q8 = -1, .route = 1}) &&
          effect.radius == -1 && effect.Apply(&f.source, roads) && order.empty(), "invalid type and empty range");
    const auto index = [&](Id dx, Id dy) { return f.map.GetPlotFromDelta(home, dx, dy)->index; };
    const auto water = index(0, -1), pass = index(1, -1), blocked = index(-1, 0);
    const auto equal = index(1, 0), high = index(-1, 1), low = index(0, 1);
    f.yields.plots.at(water).terrain = f.yields.plots.at(pass).terrain = 1;
    f.cities.plots.at(water).valid_domains = 4;
    f.cities.plots.at(pass).attributes = 1;
    f.cities.plots.at(pass).valid_domains = 5;
    f.yields.plots.at(blocked).impassable = true;
    roads.definitions.push_back({0x7777, 4});
    states.at(equal).type = 1;
    states.at(equal).movement.pillaged = true;
    states.at(high).type = 2;
    states.at(low).type = 0;
    check(effect.Initialize({.radius_q8 = 511, .route = 1}) && effect.radius == 1 &&
          effect.Apply(nullptr, roads) && order.empty() && effect.Apply(&f.source, roads) &&
          order == std::vector<Id>{pass, f.source.index, low} && !effect.Remove(),
          "land-valid water, center then lower road in row order, ignoring ordinary build restrictions");
    check(states.at(water).type == -1 && states.at(blocked).type == -1 &&
          states.at(equal).IsRoutePillaged() && states.at(high).type == 2 &&
          states.at(low).type == 1 && states.at(index(-1, -1)).type == -1, "range and placement filters");
    f.cities.plots.at(water).attributes = 1;
    f.cities.plots.at(water).valid_domains = 1;
    check(effect.Apply(&f.source, roads) && order.size() == 3 && f.gameplay.GetCallCount() == 5,
          "sea-only city attributes do not admit a road");
}

void route_placement() {
    Fixture f;
    auto& r = f.routes;
    trade::Manager trade{f.map};
    trade.cities = {{{0, 123}, f.source.index}, {{1, 456}, f.target.index}};
    auto* a = &trade.cities[0];
    auto* b = &trade.cities[1];
    Id queries = 0;
    trade.effects.find_path = [&](trade::CityID from, trade::CityID to) {
        check(from == a->key && to == b->key, "ordered endpoints");
        if (++queries == 1) return trade::Path{};
        return trade::Path{a->plot, b->plot};
    };
    std::vector<PlotCoord> changed;
    r.route_changed = [&](PlotCoord p, Id type, Id player) {
        check(trade.HasExistingPath(a->key, b->key) && player == 0 && type == 0, "cache before build");
        changed.push_back(p);
    };
    r.PlaceRouteForPlayer(trade, a, nullptr, 0);
    r.PlaceRouteForPlayer(trade, nullptr, b, 0);
    r.PlaceRouteForPlayer(trade, a, b, -1);
    r.PlaceRouteForPlayer(trade, a, a, 0);
    f.game.game_attached = false;
    r.PlaceRouteForPlayer(trade, a, b, 0);
    f.game.game_attached = true;
    r.PlaceRouteForPlayer(trade, a, b, 0);
    check(queries == 1 && changed.empty() && trade.graph.edges.empty(), "invalid or failed requests");
    r.PlaceRouteForPlayer(trade, a, b, 0);
    check(changed == std::vector{home, next} && queries == 2, "cold route placement");
    auto& roads = f.pillage.routes;
    roads[a->plot].movement.pillaged = true;
    roads[b->plot].type = -1;
    r.PlaceRouteForPlayer(trade, a, b, 0);
    check(changed == std::vector{home, next, next} && queries == 2 && roads[a->plot].IsRoutePillaged(),
          "warm path reused and same type remains pillaged");
    f.game.visibility_disabled = true;
    f.yields.plots[0].terrain = 1;
    std::vector<PlotCoord> reports;
    r.connection_update = [&](PlotCoord p, Id, Id) { reports.push_back(p); };
    r.PlaceRoadAlongPath({}, 0);
    r.PlaceRoadAlongPath({-1, 0, b->plot, a->plot}, 0);
    check(reports == std::vector{next, home} && !roads[0].IsRoute() &&
          f.gameplay.GetCallCount() == 5, "skip invalid and water, always report path roads in order");
}

void route_cities() {
    Fixture f;
    auto& r = f.routes;
    const py::DistrictState center{0};
    auto city = [&](Id x, Id owner) {
        auto& p = f.yields.plots[f.map.GetPlotIndex(x, 6)];
        p.district = &center;
        p.owner = owner;
    };
    city(0, 0);
    city(11, 1);
    city(9, 0);
    auto& road = f.pillage.routes[f.map.GetPlotIndex(10, 6)];
    road.type = 1;
    road.movement.pillaged = true;
    Routes::CityPair cities;
    check(r.HasTwoCitiesConnectedByRoute(home, 1, 0, cities) && cities.first == home &&
          cities.second == PlotCoord{9, 6}, "foreign city and pillaged road across seam");
    check(!r.HasTwoCitiesConnectedByRoute(home, 0, 0, cities) && cities.first == home &&
          !cities.second.IsValid(), "exact type, partial result retained");
    std::set<Id> visited;
    check(!r.FindTwoCitiesConnectedByRoute(next, 1, 0, cities, visited, nullptr), "no map");
    visited.insert(f.source.index);
    check(!r.FindTwoCitiesConnectedByRoute(home, 1, 0, cities, visited, &f.map), "visited guard");
    bool found = false;
    r.VisitRouteNeighbor(nullptr, found, 1, 0, cities, visited, &f.map);
    r.VisitRouteNeighbor(&f.target, found, 1, 0, cities, visited, &f.map);
    check(found && cities.second == PlotCoord{9, 6}, "neighbor shares visited and city pair");
    const auto count = visited.size();
    r.VisitRouteNeighbor(f.map.GetPlot(0), found, 1, 0, cities, visited, &f.map);
    check(visited.size() == count && r.FindTwoCitiesConnectedByRoute(home, 1, 0, cities, visited, nullptr),
          "completed pair terminates traversal");
    f.game.map = nullptr;
    check(!r.HasTwoCitiesConnectedByRoute(home, 1, 0, cities) && !cities.first.IsValid() &&
          !cities.second.IsValid(), "reset before map check");
}

void route_visibility() {
    Fixture f;
    auto& routes = f.routes;
    auto& road = f.pillage.routes[f.source.index];
    const Id plot = f.source.index;
    f.game.visibility = &f.sight;
    auto& view = f.sight.EditVisibility(0);
    view.SetGroupRevealed(visibility::combined, plot, true);
    std::string order;
    f.build.plot_report = [&](Hash event, PlotCoord coord, Id value) {
        check(coord == home && !road.IsRoutePillaged(), "report after repair");
        if (event == 0xc197426a) {
            check(road.IsRoute(), "removal report precedes type change");
            order += 'R';
        } else {
            check(event == 0x33d8725a && value == Id(view.GetRevealedState(plot)),
                  "local route report uses observer reveal state");
            order += 'V';
        }
    };
    routes.calculate_connectivity = [&](const Plot& p, Hash mask) {
        check(p.index == plot && road.IsRoute() && (mask == 0x1c || mask == 0x3f), "connectivity mask");
        order += mask == 0x1c ? 'P' : 'C';
        return std::pair{17, -3};
    };
    routes.connection_report = [&](Hash event, PlotCoord coord, Id high, Id low) {
        check(event == 0x5d0f4014 && coord == home && high == 17 && low == -3, "connection bits");
        order += 'B';
    };
    routes.route_changed = [&](PlotCoord, Id, Id) { order += 'S'; };
    check(routes.RestoreVisualState(f.source, true) && order.empty(), "no route to refresh");
    routes.SetRouteType(&f.source, 0, 0);
    check(order == "CBS" && f.sight.GetRevealedRouteType(0, plot) == -1 &&
          f.sight.GetRevealedRouteType(1000, plot) == 0, "revealed land without current sight");
    order.clear();
    view.SetGroupVisibilityCount(visibility::combined, plot, 1);
    road.movement.pillaged = true;
    f.pillage.connectivity = [&](const Plot&, Hash) { order += 'F'; };
    routes.SetRouteType(&f.source, 1, 0);
    check(order == "FRCBVS" && f.sight.GetRevealedRouteType(0, plot) == 1 &&
          f.sight.GetRevealedRouteType(1000, plot) == 1, "repair, removal, connections, reveal, signal");
    order.clear();
    view.SetGroupVisibilityCount(visibility::combined, plot, 0);
    check(routes.RestoreVisualState(f.source, false) && order == "PBV",
          "matching remembered route still reports in fog");
    order.clear();
    f.game.visibility_disabled = true;
    view.SetGroupVisibilityCount(visibility::combined, plot, 1);
    routes.SetRouteType(&f.source, 0, 0);
    check(order == "CS" && f.sight.GetRevealedRouteType(0, plot) == 0,
          "disabled messages preserve connection calculation, cache and signal");
    order.clear();
    f.game.visibility_disabled = false;
    routes.SetRouteType(&f.source, -1, 0);
    check(order == "RS" && f.sight.GetRevealedRouteType(0, plot) == 0,
          "removal skips restoration and leaves remembered type");
    order.clear();
    routes.SetRouteType(&f.source, 88, 0);
    check(order.empty() && road.type == 88 && routes.route_era.at(plot) == -1,
          "unresolved route writes the byte then returns");
}

void route_build() {
    Fixture f;
    BuildRoute handler(f.routes);
    auto m = f.manager();
    ops::Request request;
    check(handler.MakeRequest(f.registry, request), "build request");
    handler.SetAsRequestRouteType(request.parameters, 0);
    const auto legal = [&] { return handler.CanStart(m, request, home, false); };
    f.unit().type = 1;
    f.grants.types[1].hash = init::MakeHash("UNIT_WARRIOR");
    check(!legal() && !handler.CanStart(m, request, home, true) && f.events.empty() &&
          !f.pillage.routes[f.source.index].IsRoute() && f.gameplay.calls == 5,
          "Warrior lacks a valid build row after route selection");
    f.unit().type = 0;
    f.routes.SetRouteType(home, 0, 0);
    check(!legal() && handler.CanStart(m, request, home, true) && handler.CanStart(m, request, next, false),
          "visible-only ignores duplicates and full check uses supplied plot");
    f.roster().techs.acquired[0] = true;
    f.routes.builders = {{1, 1}, {0, -1}, {-1, 1}};
    check(!handler.CanStart(m, request, home, true), "unresolved or wrong unit rows");
    f.routes.builders.emplace_back(0, 1);
    f.routes.costs = {{0, 0, 100}, {1, -1, 20}, {1, 0, 2}, {1, 0, 2}, {1, 1, 1}};
    f.stock.Stock()[0].amounts[0] = 3;
    f.stock.Stock()[0].reserved = 2;
    f.stock.Stock()[1].amounts[0] = 1;
    check(!legal(), "reserved resources unavailable");
    f.stock.Stock()[0].reserved = 1;
    f.unit().build_charges = 0;
    check(!legal(), "route charge shortage");
    f.unit().build_charges = 1;
    m.unit.remaining_q8 = 0;
    check(legal() && f.events.empty() && f.stock.Stock()[0].amounts[0] == 3,
          "row-wise resource checks and no movement gate");
    m.unit.remaining_q8 = 512;
    f.game.visibility = &f.sight;
    f.game.local_observer = 1000;
    f.processor.local_player = 0;
    f.sight.EditVisibility(0).SetGroupVisibilityCount(visibility::combined, f.source.index, 1);
    f.sight.effects.team_visibility = [&](const TurnUnit&) {
        check(f.events.size() == 2 && f.events.back().type == ops::EventType::started,
              "route queries unit visibility after started");
        return false;
    };
    f.climate.definitions[0] = {2, 3};
    std::vector<Id> order;
    f.routes.route_changed = [&](PlotCoord where, Id route, Id owner) {
        check(where == home && route == 1 && owner == 0 && f.events == std::vector<ops::Event>{observer_event},
              "observer before route before started event");
        order.push_back(1);
    };
    f.build.players[0].effects.amount_changed = [&](Id resource, ResourceOwnership kind, Id delta) {
        check(kind == ResourceOwnership::Owned && delta == (resource ? -1 : -2) &&
              f.events.size() == 3 && f.unit().build_charges == 1, "resources before charge");
        order.push_back(2 + resource);
    };
    f.climate.report = [&](Id owner, Id resource, Id amount) {
        check(owner == 0 && resource == 0 && amount == 2 && f.stock.Stock()[0].amounts[0] == 1,
              "consumption after stock debit");
        order.push_back(4);
    };
    ops::StartData data;
    handler.Start(m, request, data);
    check(data.action && data.remove && f.pillage.routes[f.source.index].type == 1 &&
          order == std::vector<Id>{1, 2, 4, 3} && f.climate.co2_by_usage[2] == 12 &&
          f.stock.Stock()[1].amounts[0] == 0 && f.unit().operations.delayed_death &&
          f.events == std::vector<ops::Event>{observer_event, {ops::EventType::started, route_hash, 1},
              {ops::EventType(0x981a9186), 0x5b4aebc1},
              {charges, 0, 0, 1}, {consumed, 0, 0}} && f.gameplay.calls == 5,
          "best route ignores requested type, rechecks each debit and exhausts civilian");
    Fixture g;
    g.game.local_observer = 1;
    g.game.visibility = &g.sight;
    g.processor.local_player = 0;
    g.sight.EditVisibility(0).SetGroupVisibilityCount(visibility::combined, g.source.index, 1);
    g.sight.effects.team_visibility = [](const TurnUnit&) { return std::nullopt; };
    BuildRoute road(g.routes);
    auto other = g.manager();
    other.unit.combat = 10;
    other.unit.embarked = true;
    g.unit().build_charges = 0;
    check(road.CanStart(other, {}, home, false), "no charge required for basic road");
    road.Start(other, {}, data);
    check(!other.unit.CanMove() && !other.operations.delayed_death && g.events.size() == 1,
          "zero-cost route and embarked combat survivor");
    g.plot.terrain = 1;
    g.game.local_observer = 0;
    data = {};
    road.Start(other, {}, data);
    check(data.remove && !data.action && g.events.size() == 2 && g.events.back() == observer_event,
          "observer sees attempt even without a route at execution");
}

void captured_improvement() {
    Fixture f;
    f.cities.players[0].cities.try_emplace(city_id, WorkerCityID{0, city_id}, f.roster().religion);
    auto& city = f.cities.players[0].cities.at(city_id);
    city.city.ChangePopulation(1);
    city.citizens.plots.resize(2);
    std::array<WorkerPlot, 2> plots{};
    std::array<WorkerYield, 2> yields{{{0}, {1}}};
    plots[0].location = home;
    plots[1].location = next;
    Id workers = 0;
    f.cities.workers = [&](found_city::Record& record) {
        ++workers;
        WorkerInputs inputs{record.key, plots, yields};
        inputs.food_surplus_q8 = [] { return 0; };
        inputs.get_yield = py::WorkerQuery{f.yields, plots};
        return inputs;
    };
    f.grants.State(1);
    f.yields.players.slots[1] = {1, &f.viewer};
    auto& live = f.cities.plots.at(f.target.index);
    live.owner = f.adjacent.owner = 1;
    f.build.SetImprovementType(&f.target, 1, 1, -1, false);
    f.adjacent.pillaged = true;
    CultureBomb bomb{f.build, 3, &f.pillage};
    bool restored = false;
    f.pillage.improvement_changed = [&](const Plot& p, Id type, bool value) {
        restored = p.index == f.target.index && type == 1 && value && live.improvement_owner == 0;
    };
    check(bomb.AcquireCultureBombTile(city, next, home) && restored && f.adjacent.pillaged &&
          f.adjacent.improvement == 1 && workers == 2, "restore pillage damage after changing owner");
}

void adjacency() {
    Fixture f;
    BuildImprovementAdjacent handler(f.build, &f.routes);
    auto m = f.manager();
    auto& row = f.build.definitions[0];
    check(row.IsBuildOnAdjacentPlot() && !row.IsAllowImpassableMovement(), "adjacent definition flags");
    AdjacentPreview preview;
    handler.CollectAdjacent(f.unit(), f.source, f.target, -1, home, preview);
    check(preview.improvements.empty(), "target filter");
    handler.CollectAdjacent(f.unit(), f.source, f.target, -1, next, preview);
    handler.CollectAdjacent(f.unit(), f.source, f.target, 0, next, preview);
    check(preview.improvements == std::vector<Id>{0} && preview.plots == std::vector<Id>{f.target.index},
          "independent preview deduplication");
    f.build.definitions[1].adjacent_plot = true;
    check(!handler.CanStart(m, {}, home, false) && handler.CanStart(m, {}, home, false, &preview) &&
          preview.improvements == std::vector<Id>{0, 1} && preview.plots == std::vector<Id>{f.target.index},
          "unspecified request scans only ring one");
    f.build.definitions[1].adjacent_plot = false;
    ops::Request request;
    check(handler.MakeRequest(f.registry, 1, next, request) && !handler.CanStart(m, request, home, true) &&
          handler.CanStart(m, request, home, false), "explicit target bypasses adjacent-only flag");
    check(handler.MakeRequest(f.registry, 0, next, request), "target request");
    row.tech = row.civic = 0;
    f.defs.improvements[0].appeal_yield = py::food;
    f.defs.improvements[0].appeal_percent = 50;
    f.adjacent.appeal = 5;
    row.housing = {1, 2};
    row.defense_modifier = 4;
    row.fortification = 1;
    row.air_slots = 2;
    check(handler.CanStart(m, request, home, true) && !handler.CanStart(m, request, home, false, &preview) &&
          preview.missing_tech == 0 && preview.yields.size() == 2 && preview.yields[0].amount == 2 &&
          preview.yields[1].amount == 2 && preview.last_yield_from_appeal &&
          std::get<float>(preview.housing) == 0.5f && preview.defense == 4 &&
          preview.fortification == 4 && preview.air_slots == 2, "target description before tech");
    f.roster().techs.acquired[0] = true;
    check(!handler.CanStart(m, request, home, false, &preview) && preview.missing_civic == 0, "missing civic");
    f.roster().culture.acquired[0] = true;
    check(m.CanStart(request), "across wrapped seam");
    f.adjacent.terrain = 1;
    row.domain = Domain::any;
    row.terrains.push_back({1});
    check(!m.CanStart(request), "same water state required");
    f.adjacent.terrain = 0;
    f.build.tiles[f.source.index].fallout = true;
    f.build.can_work_fallout = [](Id, Id) { return false; };
    check(!m.CanStart(request, {}, true), "origin fallout even for visible query");
    f.build.tiles[f.source.index].fallout = false;
    request.parameters->target = {8, 6};
    check(!m.CanStart(request), "not adjacent to actor");
    request.parameters->target = next;
    row.units = {{1}};
    check(!m.CanStart(request), "unit type");
    row.units = {{0, false}};
    row.fortification = 2;
    row.allow_impassable_movement = true;
    f.build.tiles[f.target.index].mountain = true;
    const Hash other = actor + 1;
    f.roster().units.emplace(other, StartingUnit{0, 1, other});
    f.grants.occupants.AddUnit({0, other}, next, 0, f.map);
    f.adjacent.city_id = city_id;
    f.cities.players[0].cities.try_emplace(city_id, WorkerCityID{0, city_id}, f.roster().religion);
    auto& city = f.cities.players[0].cities.at(city_id);
    city.city.ChangePopulation(1);
    city.citizens.plots.resize(2);
    std::array<WorkerPlot, 2> plots{};
    std::array<WorkerYield, 2> yields{{{0}, {1}}};
    plots[0].location = home;
    plots[1].location = next;
    std::vector<Id> order;
    f.cities.workers = [&](found_city::Record& record) {
        check(&record == &city && f.roster().units.at(other).operations.fortify_turns == 2,
              "target workers after target fortification");
        order.push_back(4);
        WorkerInputs inputs{record.key, plots, yields};
        inputs.food_surplus_q8 = [] { return 0; };
        inputs.get_yield = py::WorkerQuery{f.yields, plots};
        return inputs;
    };
    f.build.constructed = [&](const Plot& p, const Parameters& params) {
        check(p.index == f.target.index && params.direction == f.map.GetDirectionToPlot(next, home),
              "direction faces actor");
        order.push_back(1);
    };
    f.routes.route_changed = [&](PlotCoord p, Id type, Id owner) {
        check(p == next && type == 0 && owner == -1, "free route under impassable improvement");
        order.push_back(2);
    };
    f.game.visibility = &f.sight;
    f.sight.effects.team_visibility = [](const TurnUnit&) { return false; };
    f.build.city_report = [&](Hash event, WorkerCityID key) {
        check(event == 0xe808a01e && key == city.key && f.unit().build_charges == 2,
              "target city report before charge");
        order.push_back(5);
    };
    const ops::Event observer{ops::EventType(0xb6b48d9c), 0, home.x, home.y};
    f.grants.State(0).culture.AddImprovementCultureBombTrigger(0, true);
    f.build.culture_bomb = [&](PlotCoord p, bool flag) {
        check(p == home && flag && f.events == std::vector<ops::Event>{observer}, "culture bomb uses builder location");
        order.push_back(3);
    };
    ops::StartData data;
    handler.Start(m, request, data);
    check(data.action && data.remove && f.unit().build_charges == 1 && !m.unit.CanMove() &&
          f.plot.improvement == -1 && f.adjacent.improvement == 0 && f.unit().operations.fortify_turns == 0 &&
          order == std::vector<Id>{1, 2, 3, 4, 5} && f.events.size() == 5 &&
          f.events[0] == observer && f.events[1] == ops::Event{ops::EventType::started, adjacent_hash, 0} &&
          f.events[2] == ops::Event{ops::EventType(0x981a9186), 0xe74dc69d} &&
          f.events.back().type == charges && f.gameplay.calls == 5, "adjacent effects and unconditional charge");
    data = {};
    handler.Start(m, {}, data);
    check(!data.action && data.remove && f.events.size() == 6 && f.events.back() == observer, "unknown improvement");
    for (Id kind = 0; kind < 3; ++kind) {
        Fixture g;
        auto other = g.manager();
        g.unit().build_charges = 1;
        other.unit.combat = kind ? 20 : 0;
        other.unit.embarked = kind == 2;
        BuildImprovementAdjacent h(g.build);
        ops::Request last;
        check(h.MakeRequest(g.registry, 0, next, last), "last charge request");
        h.Start(other, last, data);
        check(other.operations.delayed_death == (kind != 1) && (kind != 1 || other.unit.CanMove()),
              "only non-embarked combat units survive with remaining moves");
    }
}

} // namespace

int main() {
    try {
        requests();
        forest();
        removal();
        route_selection();
        route_connectivity();
        route_upgrades();
        grant_routes();
        radius_routes();
        route_placement();
        route_cities();
        route_visibility();
        route_build();
        adjacency();
        captured_improvement();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::Route
// XP2 test 0x226d110
void test_0x226d110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d110";
}
// XP2 test 0x227ffe0
void test_0x227ffe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x227ffe0";
}
// XP2 test 0x2280030
void test_0x2280030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280030";
}
// XP2 test 0x23205f0
void test_0x23205f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23205f0";
}
// XP2 test 0x226d1b0
void test_0x226d1b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d1b0";
}
// XP2 test 0x261fb00
void test_0x261fb00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x261fb00";
}
// XP2 test 0x2300a70
void test_0x2300a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2300a70";
}
// XP2 test 0x2300fa0
void test_0x2300fa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2300fa0";
}
// XP2 test 0x231e0d0
void test_0x231e0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e0d0";
}
// XP2 test 0x2216840
void test_0x2216840() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216840";
}
// XP2 test 0x2b98630
void test_0x2b98630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b98630";
}
// XP2 test 0x226d1c0
void test_0x226d1c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d1c0";
}
// XP2 test 0x295bdd0
void test_0x295bdd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295bdd0";
}
// XP2 test 0x2216860
void test_0x2216860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216860";
}
// XP2 test 0x226d1d0
void test_0x226d1d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d1d0";
}
// XP2 test 0x226d1e0
void test_0x226d1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d1e0";
}
// XP2 test 0x226d1f0
void test_0x226d1f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d1f0";
}
// XP2 test 0x2216880
void test_0x2216880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216880";
}
// XP2 test 0x2bcead0
void test_0x2bcead0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bcead0";
}
// XP2 test 0x22168e0
void test_0x22168e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22168e0";
}
// XP2 test 0x226d200
void test_0x226d200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d200";
}
// XP2 test 0x2b98620
void test_0x2b98620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b98620";
}
// XP2 test 0x2320610
void test_0x2320610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320610";
}
// XP2 test 0x2320900
void test_0x2320900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320900";
}
// XP2 test 0x231e0a0
void test_0x231e0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCost
// XP2 test 0x226d440
void test_0x226d440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d440";
}
// XP2 test 0x2280080
void test_0x2280080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280080";
}
// XP2 test 0x22800b0
void test_0x22800b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22800b0";
}
// XP2 test 0x23209b0
void test_0x23209b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23209b0";
}
// XP2 test 0x226d4a0
void test_0x226d4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d4a0";
}
// XP2 test 0x2301280
void test_0x2301280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2301280";
}
// XP2 test 0x226d4b0
void test_0x226d4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d4b0";
}
// XP2 test 0x2216ae0
void test_0x2216ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216ae0";
}
// XP2 test 0x2216b00
void test_0x2216b00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216b00";
}
// XP2 test 0x2dc5d80
void test_0x2dc5d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc5d80";
}
// XP2 test 0x23209d0
void test_0x23209d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23209d0";
}
// XP2 test 0x2dc5d70
void test_0x2dc5d70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc5d70";
}
// XP2 test 0x2320a50
void test_0x2320a50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320a50";
}
// XP2 test 0x231e100
void test_0x231e100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2
// XP2 test 0x226d930
void test_0x226d930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d930";
}
// XP2 test 0x2280120
void test_0x2280120() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280120";
}
// XP2 test 0x2280150
void test_0x2280150() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2280150";
}
// XP2 test 0x2320ad0
void test_0x2320ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320ad0";
}
// XP2 test 0x226d990
void test_0x226d990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d990";
}
// XP2 test 0x2189e60
void test_0x2189e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2189e60";
}
// XP2 test 0x23018a0
void test_0x23018a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23018a0";
}
// XP2 test 0x2301dd0
void test_0x2301dd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2301dd0";
}
// XP2 test 0x231e190
void test_0x231e190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e190";
}
// XP2 test 0x226d9a0
void test_0x226d9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d9a0";
}
// XP2 test 0x226d9b0
void test_0x226d9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x226d9b0";
}
// XP2 test 0x2216d00
void test_0x2216d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216d00";
}
// XP2 test 0x2216d60
void test_0x2216d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2216d60";
}
// XP2 test 0x2189e50
void test_0x2189e50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2189e50";
}
// XP2 test 0x2320af0
void test_0x2320af0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320af0";
}
// XP2 test 0x2320b20
void test_0x2320b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2320b20";
}
// XP2 test 0x231e160
void test_0x231e160() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231e160";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Route::Builder
// XP2 test 0x2bcd8d0
void test_0x2bcd8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bcd8d0";
}
// XP2 test 0x2bce230
void test_0x2bce230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2bce230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildRoute
// XP2 test 0x2d99380
void test_0x2d99380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d99380";
}
// XP2 test 0x2d98c90
void test_0x2d98c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98c90";
}
// XP2 test 0x2d98cc0
void test_0x2d98cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98cc0";
}
// XP2 test 0x2d99280
void test_0x2d99280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d99280";
}
// XP2 test 0x2d98d00
void test_0x2d98d00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98d00";
}
// XP2 test 0x2d98e40
void test_0x2d98e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98e40";
}
// XP2 test 0x2d98e70
void test_0x2d98e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98e70";
}
// XP2 test 0x2d98fc0
void test_0x2d98fc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildRoute::ClassParameters
// XP2 test 0x2d99360
void test_0x2d99360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d99360";
}
// XP2 test 0x2d98de0
void test_0x2d98de0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d98de0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::PlantForest
// XP2 test 0x2da6690
void test_0x2da6690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da6690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveImprovement
// XP2 test 0x2daa0a0
void test_0x2daa0a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2daa0a0";
}
// XP2 test 0x2da9d20
void test_0x2da9d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da9d20";
}
// XP2 test 0x2da9d50
void test_0x2da9d50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da9d50";
}
// XP2 test 0x2daa090
void test_0x2daa090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2daa090";
}
// XP2 test 0x2da9d90
void test_0x2da9d90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da9d90";
}
// XP2 test 0x2da9dc0
void test_0x2da9dc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da9dc0";
}
// XP2 test 0x2da9df0
void test_0x2da9df0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2da9df0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovementAdjacent
// XP2 test 0x2dc5260
void test_0x2dc5260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc5260";
}
// XP2 test 0x2dc5280
void test_0x2dc5280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc5280";
}
// XP2 test 0x2dc5290
void test_0x2dc5290() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc5290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::ClassParameters
// XP2 test 0x2dc5240
void test_0x2dc5240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc5240";
}
// XP2 test 0x2dc3c50
void test_0x2dc3c50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc3c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildRoute
// XP2 test 0x2dc5da0
void test_0x2dc5da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc5da0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::RemoveImprovement
// XP2 test 0x2dc7b40
void test_0x2dc7b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2dc7b40";
}
#endif // XP2 scaffold
