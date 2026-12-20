#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "Simulation/Religion/City.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Trade/MovementPathFinder.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/Effects/Trade.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <algorithm>
#include <deque>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Builder;
namespace init = Simulation::Initialization;
namespace ops = Simulation::SkipTurn;
namespace py = Simulation::PlotYield;
namespace uo = Simulation::UnitOperations;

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

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects, Combat::HealthEffects,
                 Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay{true}, map_rng;
    Simulation::Map::LiveCityMap map{12, 12, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    GameCore::Game::Techs techs;
    GameCore::Game::Culture culture;
    Policies::Rules policies;
    World::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    GameCore::Game::Religion religions{map, *this};
    GameCore::City::Placement cities{grants, religions};
    GameCore::AI::ValueManager defs{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    py::Player viewer;
    GameCore::Map::Improvement::Builder build{cities, yields};
    Wonders::World land{build};
    GameCore::Map::Instance mapInstance{map, land};
    GameCore::Map::Player::Visibility::Manager& sight = mapInstance.EditPlayerVisibility();
    GameCore::Map::Terrain::Builder& terrain = mapInstance.GetTerrainBuilder();
    Harvest::World& harvest = terrain.world;
    Planting planting{terrain};
    UnitPillage::World pillage{build, *this};
    ResourceClimate climate;
    GameCore::Definition::Route_XP2 rail_rules{};
    std::deque<GameCore::Definition::Route> route_rows;
    std::deque<GameCore::Definition::Route_ResourceCost> cost_rows;

    GameCore::Definition::Route& add_route(std::uint32_t hash, Id placement) {
        auto& row = route_rows.emplace_back();
        row.hash = hash;
        row.SetPlacementValue(placement);
        routes.definitions.push_back(&row);
        return row;
    }

    void add_cost(Id route, Id resource, Id amount) {
        auto& row = cost_rows.emplace_back();
        row.route = route;
        row.resource = resource;
        row.SetBuildWithUnitCost(amount);
        routes.costs.push_back(&row);
    }

    GameCore::Map::Route::Builder routes{pillage, climate};
    GameCore::Player::Resources stock{Economic{100}, {GameCore::Definition::Resource_Consumption{true, 0, 1, 50}, std::nullopt}};
    uo::Definitions operations{{{route_hash}, {forest_hash}, {adjacent_hash}, {remove_hash}}};
    uo::Registry registry{operations};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    std::vector<ops::Event> events;
    std::function<void(ops::Event)> on_report{};
    std::vector<Simulation::Movement::Event> moves;
    const Plot& source = *map.GetPlot(home);
    const Plot& target = *map.GetPlot(next);
    py::Plot& plot = yields.plots.at(source.index);
    py::Plot& adjacent = yields.plots.at(target.index);

    Fixture() {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        config.eras = {{111, 20}, {222, 10}, {333, 30}};
        game.players[0].era = 0;
        game.grants = &grants;
        game.allocation = {0};
        game.lists.alive = game.lists.ever_alive = {0};
        game.local_observer = 0;
        sight.Initialize(12, 12, true, false);
        processor.players[0].valid = true;
        techs.definitions = {{25}};
        Simulation::Test::SetResearchNodes(techs, {{0}});
        culture.definitions.resize(2);
        Simulation::Test::SetResearchNodes(culture, {{0}, {1}});
        grants.types.resize(2);
        auto& type = grants.types[0];
        type.hash = GameCore::Utilities::MakeHash("UNIT_BUILDER");
        type.formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
        type.base_moves = 2;
        type.build_charges = 2;
        grants.types[1].hash = 0x1234;
        auto& state = grants.State(0);
        state.units.emplace(actor, GameCore::Unit::Instance{0, 0, actor});
        state.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = home;
        grants.occupants.AddUnit({GameCore::PlayerTypes(0), actor, GameCore::Player::ComponentID::UNIT}, home, 0, map);
        grants.layer_zero_counts[source.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        defs.terrains = PlotRows::terrains({{0x3000}, {0x3001, true}});
        defs.features = PlotRows::features({{0x1000}, {GameCore::Utilities::MakeHash("FEATURE_FOREST")}});
        terrain.features.resize(2);
        terrain.features[1].valid_terrains = {0};
        defs.districts = {{py::city_center}, {0x7000}};
        defs.yields = {{py::food}, {py::production}};
        defs.improvements = {{0x2010, {{1, 2}}}, {0x2011}};
        defs.resources = PlotRows::resources({{0x4400, 0x5500, "strategic", 0}, {0x4401, 0x5501, "bonus"}});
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
        rail_rules.SetIsBuildOnlyWithUnit(true);
        rail_rules.SetBuildWithUnitChargeCost(1);
        add_route(0x3333, 1);
        auto& rail = add_route(0x4444, 3);
        rail.era = rail.tech = 0;
        rail.expansion = &rail_rules;
        rail.SetIsPlacementRequiresRoutePresent(true);
        rail.SetIsPlacementRequiresOwnedTile(true);
        rail.SetIsSupportsBridges(true);
        rail.SetMovementCost(0.25f);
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
    GameCore::Unit::Instance& unit() { return roster().units.at(actor); }
    GameCore::Unit::Operations::Manager manager() {
        return {roster().movement.units.at(actor), unit().operations, &cache, context, *this};
    }
    void Kill(Combat::MeleeUnit&, bool, Id) override { throw std::runtime_error("unexpected death"); }
    void DamageChanged(const Combat::MeleeUnit&, Id, Id, Id) override {}
    bool HealOperationAtFront(const Combat::MeleeUnit&) override { return false; }
    void ClearOperations(Combat::MeleeUnit&) override {}
    void UnitHealed(const Combat::MeleeUnit&, Id, Id) override {}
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
    void Send(Simulation::Movement::Event event) override { moves.push_back(event); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, Simulation::Religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, Simulation::Religion::FaithItem, Id) override {}
    void Notify(Id, Simulation::Religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, Simulation::Religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Id, Id) override {}
    void CityChangedReligion(GameCore::City::Religion&, Id, Id) override {}
    void ReportReligion(const GameCore::City::Religion&, Id) override {}
    void PlayerSignal(Id, Id, Id) override {}
    void SetHasCityConvertedBy(Id, Id, const GameCore::City::Religion&) override {}
    void ReportFollowers(const GameCore::City::Religion&) override {}
    bool ReligiousAlliance(Id, Id) const override { return false; }
    Id TradePressure(const GameCore::City::Religion&, const GameCore::City::Religion&, Id, bool) const override {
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
    check(!GameCore::Unit::Operations::XP2::BuildRoute::MakeRequest(missing, out) && !GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::MakeRequest(missing, 0, next, out)
          && out.runtime_id == 12, "missing registrations preserve the output request");
    check(GameCore::Unit::Operations::PlantForest::GetOperationHash() == forest_hash && GameCore::Unit::Operations::XP2::RemoveImprovement::GetOperationHash() == remove_hash &&
          GameCore::Unit::Operations::XP2::BuildRoute::GetOperationHash() == route_hash && GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::GetOperationHash() == adjacent_hash,
          "native operation hashes");
    check(GameCore::Unit::Operations::PlantForest::Create(f.planting)->hash == forest_hash && GameCore::Unit::Operations::XP2::RemoveImprovement::Create(f.build)->hash == remove_hash &&
          GameCore::Unit::Operations::XP2::BuildRoute::Create(f.routes)->hash == route_hash &&
          GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::Create(f.build, &f.routes)->hash == adjacent_hash, "handler factories");
    check(GameCore::Unit::Operations::XP2::BuildRoute::GetOperationType(f.context) == 0 && GameCore::Unit::Operations::PlantForest::GetOperationType(f.context) == 1 &&
          GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::GetOperationType(f.context) == 2 &&
          Simulation::Builder::Base::RemoveImprovement::GetOperationType(f.context) == 3 &&
          GameCore::Unit::Operations::XP2::RemoveImprovement::GetOperationType(f.context) == 3, "bound operation IDs");
    check(GameCore::Unit::Operations::PlantForest::MakeRequest(f.context).runtime_id == 1 &&
          GameCore::Unit::Operations::XP2::RemoveImprovement::MakeRequest(f.context).runtime_id == 3, "parameterless requests");
    check(GameCore::Unit::Operations::PlantForest::Register(f.registry, f.planting) && GameCore::Unit::Operations::XP2::RemoveImprovement::Register(f.registry, f.build) &&
          GameCore::Unit::Operations::XP2::BuildRoute::Register(f.registry, f.routes) && GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::Register(f.registry, f.build, &f.routes),
          "re-register active handlers");
    f.registry.Bind(f.context);
    GameCore::Unit::Operations::XP2::BuildRoute route(f.routes);
    check(route.GetRequestRouteType({}) == -1, "null route parameters");
    route.SetAsRequestRouteType({}, 3);
    auto parameters = route.MakeParameters();
    route.SetAsRequestRouteType(parameters, 1);
    check(parameters->Read({}) && route.GetRequestRouteType(parameters) == 1, "absent key preserves route");
    RouteParameters direct(f.routes);
    check(direct.Read({{0x27394309, 0x3333}}) && direct.route == 0, "route type from hash");
    check(f.registry.MakeRequest(route_hash, {{0x27394309, 0x4444}, {uo::Key::modifiers, 17}}, out) &&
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
    GameCore::Unit::Operations::XP2::BuildImprovementAdjacent adjacent(f.build);
    check(adjacent.GetImprovementReference(0x2011) == 1 && adjacent.GetImprovementReference(0) == 0 &&
          adjacent.GetImprovementReference(-1) == -1, "adjacent reference");
    auto fresh = adjacent.MakeParameters();
    std::weak_ptr<ops::Parameters> lifetime = fresh;
    fresh.reset();
    check(lifetime.expired(), "adjacent payload released by base pointer");
    fresh = adjacent.MakeParameters();
    check(!fresh->target.IsValid() && fresh->improvement == 0, "default location and zeroed improvement");
    AdjacentParameters supplied(f.build);
    check(supplied.Read({{uo::Key::improvement, 0x2011}, {uo::Key::x, 5}}) &&
          !supplied.target.IsValid() && supplied.improvement == 1 && supplied.Read({}) &&
          supplied.improvement == -1, "incomplete coordinates and absent improvement");
    check(f.registry.MakeRequest(adjacent_hash,
          {{uo::Key::improvement, 0x2010}, {uo::Key::x, 11}, {uo::Key::y, 6}}, out) &&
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
    GameCore::Unit::Operations::PlantForest handler(f.planting);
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
    unit.EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(0), 0);
    check(!handler.CanStart(m, {}, home, false), "great person");
    unit.EditGreatPerson().Set(unit.GetGreatPerson().GetIndividual(), GameCore::GreatPersonClassTypes(-1), 0);
    f.grants.types[0].formation_class = 0;
    check(!handler.CanStart(m, {}, home, false), "formation");
    f.grants.types[0].formation_class = GameCore::Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
    b.SetFeatureHasBeenAdded(f.source, true);
    b.SetFeatureHasBeenAdded(f.source, false);
    check(!f.harvest.feature_plots.at(f.source.index).added, "reset added flag");
    f.game.visibility = &f.sight;
    f.sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, f.source.index, 1);
    f.on_report = [&](ops::Event event) {
        if (event.type == ops::EventType::started)
            f.sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, f.source.index, 0);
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
    auto request = GameCore::Unit::Operations::PlantForest::MakeRequest(g.context);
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
    GameCore::Unit::Operations::XP2::RemoveImprovement handler(f.build);
    auto m = f.manager();
    auto legal = [&] { return handler.CanStart(m, {}, home, true); };
    using Base = GameCore::Unit::Operations::RemoveImprovement;
    uo::Registry base(f.operations);
    check(Base::Register(base, f.build), "register base removal");
    const auto* removal = base.GetHandlerFromHash(remove_hash);
    check(removal && removal->GetType() == 3 && !removal->CanStart(m, {}, {}, false), "base removal slot");
    auto base_legal = [&] { return removal->CanStart(m, {}, home, false); };
    check(!legal() && !handler.CanStart(m, {}, {}, false), "no improvement or plot");
    f.build.SetImprovementType(&f.source, 0, 0, -1, false);
    auto& row = f.build.definitions[0];
    check(!row.IsRemovable() && !legal() && !base_legal(), "removal definition");
    row.removable = true;
    f.unit().build_charges = 0;
    check(!legal() && !base_legal(), "requires at least one charge");
    f.unit().build_charges = 1;
    auto& tile = f.build.tiles[f.source.index];
    tile.fallout = true;
    check(!legal() && !base_legal(), "fallout");
    tile.fallout = false;
    tile.flooded = true;
    check(!legal() && base_legal(), "only XP2 checks flooding");
    tile.flooded = false;
    f.plot.owner = -1;
    check(legal(), "improvement owner on unowned tile");
    f.build.SetImprovementOwner(f.source, -1);
    check(!legal() && !base_legal(), "unowned tile");
    py::Player other;
    f.yields.players.slots[1] = {1, &other};
    f.plot.owner = 1;
    check(!legal(), "foreign plot");
    other.suzerain = 0;
    check(legal() && base_legal(), "suzerain");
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
    const auto& rail = *routes.definitions[1];
    f.add_cost(1, 0, 5);
    check(rail.GetPlacementValue() == 3 && rail.expansion->IsBuildOnlyWithUnit() && rail.IsSupportsBridges() &&
          rail.IsPlacementRequiresRoutePresent() && rail.IsPlacementRequiresOwnedTile() &&
          rail.expansion->GetBuildWithUnitChargeCost() == 1 && routes.costs.back()->GetBuildWithUnitCost() == 5,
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
    for (auto hash : {0x5555u, 0x6666u}) {
        auto& row = f.add_route(hash, 3);
        row.era = 0;
        row.SetIsPlacementRequiresOwnedTile(true);
    }
    auto& owner = f.grants.State(1);
    GameCore::Player::Influence influence;
    PlayerUpkeep upkeep{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, f.stock};
    GameCore::Trade::Manager manager{f.map};
    upkeep.trade.emplace(manager, 1);
    f.processor.players[1].valid = true;
    f.game.players[1].upkeep = &upkeep;
    manager.players[1].ChangeImprovedRouteLevel(2);
    check(manager.players[1].GetImprovedRouteLevel() == 2 &&
          routes.GetBestRouteToBuild(home, 0, 0) == 3, "owner trade upgrade takes last exact match");
    manager.players[1].ChangeImprovedRouteLevel(-1);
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
    f.add_route(0x5500, 3);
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
    r.definitions.clear();
    f.add_route(1, -1);
    f.add_route(2, -2);
    check(r.GetBestRoutePossibleInGame() == -1, "unavailable placements");
    r.definitions.clear();
    check(r.GetBestRoutePossibleInGame() == -1 && f.gameplay.GetCallCount() == 5,
          "no cached result or random call");
}

void grant_routes() {
    Fixture f;
    auto& roads = f.routes;
    GameCore::Trade::Manager game{f.map};
    auto& roster = f.cities.players[0].cities;
    auto& source = roster.try_emplace(7, WorkerCityID{0,7}, f.roster().religion).first->second;
    auto& capital = roster.try_emplace(9, WorkerCityID{0,9}, f.roster().religion).first->second;
    source.EditTrade().plot = f.source.index;
    capital.EditTrade().plot = f.target.index;
    f.game.players[0].city_order = {7, 9};
    game.Bind(f.cities);
    Test::DefinitionContext catalog{f.game};
    f.game.map_instance = &f.mapInstance;
    f.harvest.routes = &roads;
    Test::GrantAmountFixture live{f};
    GameCore::Player::Influence influence;
    auto& owner = f.roster();
    PlayerUpkeep upkeep{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, f.stock};
    live.roster.manager.upkeep = &upkeep;
    upkeep.trade.emplace(game, 0);
    auto city = live.objects.MakeObject(&source);
    auto road = Test::CreateAmount<GameEffects::Effects::GrantCityRoadToCapital>(live, nullptr);
    game.players[0].Initialize(0, true, {});
    game.base_range = 8;
    f.sight.EditVisibility(0).SetGroupRevealed(Visibility::own, f.source.index, true);
    f.sight.EditVisibility(0).SetGroupRevealed(Visibility::own, f.target.index, true);
    check(!road->Apply(city, 0) && game.graph.edges.empty(), "missing capital");
    capital.identity.capital = true;
    f.game.map_instance = nullptr;
    check(!road->Apply(city, 0) && game.graph.edges.empty(), "missing map");
    f.game.map_instance = &f.mapInstance;
    check(!road->Apply(city, 0) && game.HasExistingPath(source.key, capital.key) &&
          !road->Remove(city, 0) && !road->SupportsRemove() && f.pillage.routes.at(f.source.index).type == 0 &&
          f.pillage.routes.at(f.target.index).type == 0, "capital road persists");

    auto post = Test::CreateAmount<GameEffects::Effects::GrantCityTradingPost>(live, nullptr);
    Id changes = 0;
    game.effects.post_changed = [&](auto key, Id player, bool value) {
        check(key == source.key && !player && value && source.EditTrade().m_vbConstructedTradingPosts[0] &&
              game.FindCityTrade(source.key)->HasActiveTradingPost(0, game), "post before report");
        ++changes;
    };
    check(!post->Apply(city, 0) && !post->Apply(city, 0) && !post->Remove(city, 0) &&
          !post->SupportsRemove() && source.EditTrade().m_vbConstructedTradingPosts[0] && !source.EditTrade().m_vbConstructedTradingPosts[1] &&
          changes == 1 && f.gameplay.GetCallCount() == 5, "post grant is permanent and idempotent");
}

void radius_routes() {
    Fixture f;
    Test::DefinitionContext catalog{f.game};
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& definitions = const_cast<GameCore::Definition::RouteCollection&>(GameCore::Definitions::GetRouteDefinitions());
    f.game.map_instance = &f.mapInstance;
    f.harvest.routes = &f.routes;
    Test::GrantAmountFixture live{f};
    GameEffects::ImprovementReference reference;
    reference.plot = f.source.index;
    auto subject = Modifiers::Events::MakeObject(live.objects, reference);
    GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRouteInRadius> factory;
    auto effect = factory.Create(live.params);
    auto& roads = f.routes;
    auto& states = f.pillage.routes;
    std::vector<Id> order;
    roads.route_changed = [&](PlotCoord at, Id type, Id player) {
        check(type == 1 && player == (order.empty() ? 0 : 2), "read center owner before each write");
        order.push_back(f.map.GetPlotIndex(at));
        f.plot.owner = 2;
    };
    check(effect && effect->Apply(subject, 0) && order.empty(), "invalid route leaves plots unchanged");
    for (auto [name, value] : {std::pair{"ROAD", 1}, std::pair{"RAIL", 3}, std::pair{"FAST", 4}}) {
        auto row = std::make_unique<GameCore::Definition::Route>();
        row->SetRouteType(name);
        row->SetCollectionIndex(definitions.GetCount());
        row->SetPlacementValue(value);
        definitions.push_back(std::move(row));
    }
    live.definition->arguments = {{"Radius", "-0.25"}, {"RouteType", "RAIL"}};
    check(effect->Initialize(live.params) && effect->Apply(subject, 0) && order.empty(), "negative radius");
    const auto index = [&](Id dx, Id dy) { return f.map.GetPlotFromDelta(home, dx, dy)->index; };
    const auto water = index(0, -1), pass = index(1, -1), blocked = index(-1, 0);
    const auto equal = index(1, 0), high = index(-1, 1), low = index(0, 1);
    f.yields.plots.at(water).terrain = f.yields.plots.at(pass).terrain = 1;
    f.cities.plots.at(water).valid_domains = 4;
    f.cities.plots.at(pass).attributes = 1;
    f.cities.plots.at(pass).valid_domains = 5;
    f.yields.plots.at(blocked).impassable = true;
    f.add_route(0x7777, 4);
    states.at(equal).type = 1;
    states.at(equal).movement.pillaged = true;
    states.at(high).type = 2;
    states.at(low).type = 0;
    live.definition->arguments.front().value = "1.99609375";
    check(effect->Initialize(live.params) && effect->Apply(live.owner, 0) &&
          effect->Apply({}, 0) && order.empty() && effect->Apply(subject, 0) &&
          order == std::vector<Id>{pass, f.source.index, low} && !effect->Remove(subject, 0),
          "land-valid water, center then lower road in row order, ignoring ordinary build restrictions");
    check(states.at(water).type == -1 && states.at(blocked).type == -1 &&
          states.at(equal).IsRoutePillaged() && states.at(high).type == 2 &&
          states.at(low).type == 1 && states.at(index(-1, -1)).type == -1, "range and placement filters");
    f.cities.plots.at(water).attributes = 1;
    f.cities.plots.at(water).valid_domains = 1;
    check(effect->Apply(subject, 0) && order.size() == 3 && f.gameplay.GetCallCount() == 5,
          "sea-only city attributes do not admit a road");
}

void trade_movement() {
    Fixture f;
    auto& world = f.mapInstance;
    f.game.map_instance = &world;
    f.harvest.routes = &f.routes;
    f.game.visibility = &f.sight;
    f.grants.types[1].hash = GameCore::Utilities::MakeHash("UNIT_TRADER");
    GameCore::Trade::Manager trade{f.map};
    trade.Bind(f.cities);
    auto& player = trade.players[0];
    player.revealed.insert(f.target.index);
    player.embarkable_units.insert(1);
    player.forbid_domestic_land = 1;
    check(trade.GetTraderUnitType() == 1 && trade.IsWaterRouteAllowed(0) &&
          !trade.IsLandRouteAllowed(0, next), "live trader type and domestic destination");
    f.adjacent.owner = 1;
    check(trade.IsLandRouteAllowed(0, next), "new plot owner affects land eligibility");

    const GameCore::Game::GlobalParameters rules;
    trade.Bind(rules);
    check(trade.base_range == rules.TRADE_ROUTE_BASE_RANGE() &&
          trade.GetLandTileRange(0) == rules.TRADE_ROUTE_LAND_RANGE_REFUEL() &&
          trade.GetWaterTileRange(0) == rules.TRADE_ROUTE_WATER_RANGE_REFUEL() &&
          trade.place_roads && trade.base_duration == rules.TRADE_ROUTE_TURN_DURATION_BASE(),
          "bound range, duration and road parameters");
    auto& movement = trade.PathFinders();
    Trade::Nodes nodes;
    check(!movement.TestPath(trade, 0, home, next, 0, &nodes), "live visibility hides destination");
    f.sight.EditVisibility(0).SetGroupRevealed(Visibility::own, f.target.index, true);
    f.adjacent.impassable = true;
    check(!movement.TestPath(trade, 0, home, next, 0, &nodes), "impassable revealed destination");
    f.adjacent.impassable = false;
    f.defs.terrains[0].movement_cost = 2;
    f.adjacent.feature = 1;
    f.defs.features[1].movement_change = 1;
    check(movement.TestPath(trade, 0, home, next, 0, &nodes) && nodes == Trade::Nodes{next, home},
          "live revealed path across seam");
    auto& finder = *movement.finders.front();
    Trade::Node a{home.x, home.y}, b{next.x, next.y};
    a.remaining_q8 = 4 * 256;
    check(&finder.cache.GetPlayerVisibility() == &f.sight.GetVisibility(0) &&
          finder.cache.GetBestRoute() == 1 && finder.PathCost(a, b) == 400 * 256,
          "live terrain and feature movement cost");
    auto& road = f.pillage.routes.at(f.target.index);
    GameCore::Unit::Trade trader{{0, actor}, f.source.index};
    std::vector<PlotCoord> reports;
    f.routes.connection_update = [&](PlotCoord where, Id, Id) {
        check(!trader.can_move && road.IsRoute(), "finish and placement precede connectivity");
        reports.push_back(where);
    };
    trade.MoveTo(trader, f.target.index);
    check(trader.plot == f.target.index && road.GetRouteType() == 0 && trade.plots.empty() &&
          reports == std::vector{next} && finder.PathCost(a, b) == 150 * 256 &&
          trade.CheckRoadAlongPath({f.target.index}) == 1, "live placement and ordinary route cost");
    f.routes.SetRouteType(&f.target, 1, 0);
    check(finder.PathCost(a, b) == 110 * 256 && trade.CheckRoadAlongPath({f.target.index}) == 3,
          "upgraded road changes cost and placement value");
    GameCore::Trade::PathTransportationFeatures counts;
    trade.CountTransportationFeaturesAlongPath({f.target.index}, 0, counts, true);
    road.movement.pillaged = true;
    trade.CountTransportationFeaturesAlongPath({f.target.index}, 0, counts, true);
    check(counts.best_route == 1 && finder.PathCost(a, b) == 110 * 256,
          "pillage suppresses transportation score but preserves route type cost");
    trader.can_move = true;
    trade.MoveTo(trader, f.target.index);
    check(reports == std::vector{next, next} && road.GetRouteType() == 1 && road.IsRoutePillaged(),
          "existing unbuildable road still reports connectivity");
    f.adjacent.terrain = 1;
    auto& attributes = f.cities.plots.at(f.target.index);
    attributes.attributes = 1;
    attributes.valid_domains = 5;
    trade.CountTransportationFeaturesAlongPath({f.target.index}, 0, counts, true);
    check(counts.water == 1 && counts.domains == 1 && finder.PathCost(a, b) == 100 * 256 &&
          f.gameplay.GetCallCount() == 5, "water and both domains use current plot state without RNG");
    py::DistrictState state{1};
    DistrictWork district{state, f.target.index};
    district.SetCityID(45);
    state.instance = &district;
    f.adjacent.district = &state;
    attributes.purchased = WorkerCityID{1, 44};
    check(trade.PathPlot(next).district_city == WorkerCityID{1, 45}, "refuel uses the district city");
    state.instance = nullptr;
    check(trade.PathPlot(next).district_city == Trade::no_city, "missing district cannot refuel from purchase");
}

void route_placement() {
    Fixture f;
    auto& r = f.routes;
    GameCore::Trade::Manager trade{f.map};
    trade.cities = {{{0, 123}, f.source.index}, {{1, 456}, f.target.index}};
    auto* a = &trade.cities[0];
    auto* b = &trade.cities[1];
    trade.players[0].Initialize(0, true, {});
    trade.players[1].Initialize(1, true, {});
    trade.players[0].met.insert(1);
    trade.base_range = 8;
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
    check(changed.empty() && trade.graph.edges.empty(), "invalid requests and unrevealed destination");
    trade.players[0].revealed = {a->plot, b->plot};
    r.PlaceRouteForPlayer(trade, a, b, 0);
    check(changed == std::vector{home, next} &&
          *trade.GetExistingPath(a->key, b->key) == Trade::Path{a->plot, b->plot}, "cold route placement");
    trade.players[0].revealed.clear();
    check(!trade.HasNewPath(a->key, b->key), "cold search no longer succeeds");
    auto& roads = f.pillage.routes;
    roads[a->plot].movement.pillaged = true;
    roads[b->plot].type = -1;
    r.PlaceRouteForPlayer(trade, a, b, 0);
    check(changed == std::vector{home, next, next} && roads[a->plot].IsRoutePillaged(),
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
    GameCore::Map::Route::Builder::CityPair cities;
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
    view.SetGroupRevealed(Visibility::combined, plot, true);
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
    view.SetGroupVisibilityCount(Visibility::combined, plot, 1);
    road.movement.pillaged = true;
    f.pillage.connectivity = [&](const Plot&, Hash) { order += 'F'; };
    routes.SetRouteType(&f.source, 1, 0);
    check(order == "FRCBVS" && f.sight.GetRevealedRouteType(0, plot) == 1 &&
          f.sight.GetRevealedRouteType(1000, plot) == 1, "repair, removal, connections, reveal, signal");
    order.clear();
    view.SetGroupVisibilityCount(Visibility::combined, plot, 0);
    check(routes.RestoreVisualState(f.source, false) && order == "PBV",
          "matching remembered route still reports in fog");
    order.clear();
    f.game.visibility_disabled = true;
    view.SetGroupVisibilityCount(Visibility::combined, plot, 1);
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

void base_route() {
    Fixture f;
    auto m = f.manager();
    using Base = GameCore::Unit::Operations::BuildRoute;
    static_assert(std::is_base_of_v<Base, GameCore::Unit::Operations::XP2::BuildRoute>);
    check(dynamic_cast<GameCore::Unit::Operations::XP2::BuildRoute*>(f.registry.GetHandler(0)) && Base::GetOperationType(f.context) == 0,
          "startup selects XP2 route");
    uo::Registry registry(f.operations);
    registry.Initialize();
    check(Base::Register(registry, f.routes), "register base route");
    auto& handler = dynamic_cast<Base&>(*registry.GetHandler(0));
    check(handler.GetType() == 0 && !dynamic_cast<GameCore::Unit::Operations::XP2::BuildRoute*>(&handler), "manager owns base route");
    auto params = handler.MakeParameters();
    f.route_rows.front().SetRouteType("ROUTE_ANCIENT_ROAD");
    params->modifiers = -1;
    check(dynamic_cast<RouteParameters&>(*params).toString() ==
          "route type: 0 (ROUTE_ANCIENT_ROAD), uiModifiers: 4294967295", "route parameter name");
    std::weak_ptr<ops::Parameters> lifetime = params;
    params.reset();
    check(lifetime.expired(), "route parameters released");
    f.roster().techs.acquired[0] = true;
    f.add_cost(0, 0, 100);
    f.routes.builders = {{0, -1}, {-1, 0}, {0, 1}};
    check(!handler.CanStart(m, {}, home, false) && handler.CanStart(m, {}, std::nullopt, true),
          "exclusion allows another route for this unit");
    f.routes.builders.emplace_back(0, 0);
    check(handler.CanStart(m, {}, home, false) && !handler.CanStart(m, {}, std::nullopt, false),
          "base selects non-unit road and ignores XP2 costs");
    f.routes.route_changed = [&](PlotCoord where, Id type, Id owner) {
        check(where == home && type == 0 && owner == -1 && f.events == std::vector{observer_event},
              "base places anonymous road before starting");
    };
    ops::StartData data;
    handler.Start(m, {}, data);
    auto& road = f.pillage.routes[f.source.index];
    check(data.remove && data.action && road.type == 0 && f.unit().build_charges == 1 &&
          !m.unit.CanMove() && !m.operations.delayed_death && f.gameplay.calls == 5 &&
          f.events == std::vector<ops::Event>{observer_event, {ops::EventType::started, route_hash, 0},
                                              {charges, 0, 1, 2}}, "base road spends one charge");
    check(!handler.CanStart(m, {}, home, false) && handler.CanStart(m, {}, next, false),
          "base duplicate gate uses supplied plot");
    Id changes = 0;
    f.pillage.connectivity = [&](const Plot& plot, Hash mask) {
        check(&plot == &f.source && mask == 0x3f, "coordinate route connectivity");
        ++changes;
    };
    f.routes.SetRoutePillaged(home.x, home.y, true);
    f.routes.SetRoutePillaged(home.x, home.y, true);
    check(road.IsRoutePillaged() && changes == 1, "coordinate setter updates live movement once");
    f.routes.SetRoutePillaged(home.x, home.y, false);
    check(!road.IsRoutePillaged() && changes == 2, "coordinate route repaired");
    f.plot.terrain = 1;
    data = {};
    handler.Start(m, {}, data);
    check(data.remove && !data.action && f.unit().build_charges == 1 && f.events.back() == observer_event,
          "no base route only reports observer and removes order");
    f.unit().operations.location = {-9999, -9999};
    check(!handler.CanStart(m, {}, home, true), "invalid location precedes exclusion");
}

void route_build() {
    Fixture f;
    GameCore::Unit::Operations::XP2::BuildRoute handler(f.routes);
    auto m = f.manager();
    ops::Request request;
    check(handler.MakeRequest(f.registry, request), "build request");
    handler.SetAsRequestRouteType(request.parameters, 0);
    const auto legal = [&] { return handler.CanStart(m, request, home, false); };
    f.unit().type = 1;
    f.grants.types[1].hash = GameCore::Utilities::MakeHash("UNIT_WARRIOR");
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
    f.add_cost(0, 0, 100);
    f.add_cost(1, -1, 20);
    f.add_cost(1, 0, 2);
    f.add_cost(1, 0, 2);
    f.add_cost(1, 1, 1);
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
    f.sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, f.source.index, 1);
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
    g.sight.EditVisibility(0).SetGroupVisibilityCount(Visibility::combined, g.source.index, 1);
    g.sight.effects.team_visibility = [](const TurnUnit&) { return std::nullopt; };
    GameCore::Unit::Operations::XP2::BuildRoute road(g.routes);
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
    f.cities.workers = [&](GameCore::City::Instance& record) {
        ++workers;
        WorkerInputs inputs{record.key, plots, yields};
        inputs.food_surplus_q8 = [] { return 0; };
        inputs.yield_rules = &f.yields;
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
    GameCore::Unit::Operations::XP2::BuildImprovementAdjacent handler(f.build, &f.routes);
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
    f.roster().units.emplace(other, GameCore::Unit::Instance{0, 1, other});
    f.grants.occupants.AddUnit({GameCore::PlayerTypes(0), other, GameCore::Player::ComponentID::UNIT}, next, 0, f.map);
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
    f.cities.workers = [&](GameCore::City::Instance& record) {
        check(&record == &city && f.roster().units.at(other).operations.fortify_turns == 2,
              "target workers after target fortification");
        order.push_back(4);
        WorkerInputs inputs{record.key, plots, yields};
        inputs.food_surplus_q8 = [] { return 0; };
        inputs.yield_rules = &f.yields;
        return inputs;
    };
    f.build.constructed = [&](const Plot& p, const GameCore::ImprovementInitializationParameters& params) {
        check(p.index == f.target.index && int(params.m_eDirection) == f.map.GetDirectionToPlot(next, home),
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
        GameCore::Unit::Operations::XP2::BuildImprovementAdjacent h(g.build);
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
        trade_movement();
        route_placement();
        route_cities();
        route_visibility();
        base_route();
        route_build();
        adjacency();
        captured_improvement();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2bce230 Builder::RestoreVisualState

// XP2 test 0x2dc3c50 ClassParameters::toString
