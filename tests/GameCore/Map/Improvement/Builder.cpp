#include "Simulation/Religion/City.hpp"
#include "PlotRows.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GrowthProductFixture.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Unit/Operations/BuildDistrict.hpp"
#include "GameCore/Unit/Operations/BuildImprovement.hpp"
#include "GameCore/Unit/Operations/Functions.hpp"
#include "GameEffects/Effects/Culture.hpp"

#include <sstream>
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "Simulation/Builder/Placement.hpp"
#include "GameCore/Player/Resources/Luxury.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/City/Districts.hpp"

#include <algorithm>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Builder;
namespace init = Simulation::Initialization;
namespace ops = Simulation::SkipTurn;
namespace py = Simulation::PlotYield;

constexpr Id mine = 0, plantation = 1, farm = 2, tobacco = 30, iron = 43;
constexpr Id mining = 0, irrigation = 1, bronze = 2, wheel = 3, iron_working = 4;
constexpr Hash actor = 262146, capital = 65536, second = 131073;
constexpr Economic standard{100};
constexpr PlotCoord tobacco_site{17, 8}, hills{19, 7};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, Simulation::Religion::FaithEffects, Simulation::Religion::Effects,
                 Simulation::Movement::Reporter, ops::Effects {
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    GameCore::Random gameplay, map_rng;
    GameCore::Map::IInstance map{44, 26, true, false};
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
    GameCore::Map::Improvement::Builder w{cities, yields};
    GameCore::Unit::Operations::XP2::BuildImprovement handler{w};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    GameCore::Pathfinder::ResultNodeArray cache;
    std::vector<ops::Event> events;
    std::vector<Simulation::Movement::Event> moves;
    std::array<WorkerPlot, 2> worker_plots{};
    std::array<WorkerYield, 3> worker_yields{{{0}, {1}, {2}}};
    Id reallocations = 0;
    const Plot& p;
    py::Plot& plot;
    Tile& tile;

    explicit Fixture(PlotCoord location = tobacco_site)
        : p(*map.GetPlot(location)), plot(yields.plots.at(p.index)), tile(w.tiles.at(p.index)) {
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 1, 2, init::major};
        game.grants = &grants;
        techs.definitions = {{25}, {50}, {80}, {80, 0}, {120, 1}};
        techs.eras = {{0}, {1}};
        techs.current_era = 0;
        Simulation::Test::SetResearchNodes(techs, {{0}, {1}, {2}, {3}, {4}});
        techs.boosts = {{wheel, 40}, {iron_working, 40}};
        culture.definitions.resize(1);
        Simulation::Test::SetResearchNodes(culture, {{0}});
        grants.types.resize(2);
        grants.types[0].hash = GameCore::Utilities::MakeHash("UNIT_BUILDER");
        grants.types[0].base_moves = 2;
        grants.types[0].build_charges = 3;
        grants.types[1].hash = 0x10002;
        auto& state = grants.State(0);
        state.units.emplace(actor, GameCore::Unit::Instance{0, 0, actor});
        state.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = location;
        grants.occupants.AddUnit({GameCore::PlayerTypes(0), actor, GameCore::Player::ComponentID::UNIT}, location, 0, map);
        grants.layer_zero_counts[p.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        cities.players[0].cities.try_emplace(capital, WorkerCityID{0, capital}, state.religion);
        auto& city = cities.players[0].cities.at(capital);
        city.city.ChangePopulation(1);
        city.citizens.plots.resize(2);
        worker_plots[0].location = {18, 8};
        worker_plots[1].location = location;
        cities.workers = [&](GameCore::City::Instance& record) {
            ++reallocations;
            worker_plots[1].improvement = plot.improvement;
            worker_plots[1].improvement_owner = cities.plots[p.index].improvement_owner;
            WorkerInputs inputs{record.key, worker_plots, worker_yields};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.yield_rules = &yields;
            return inputs;
        };
        context.handlers[9] = &handler;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        defs.terrains = PlotRows::terrains({{100}, {101}, {102, true}});
        defs.features = PlotRows::features({{200}, {201, true}});
        defs.districts = {{py::city_center}, {301}};
        defs.yields = {{py::food}, {py::production}, {py::gold}};
        defs.improvements = {{GameCore::Utilities::MakeHash("IMPROVEMENT_MINE"), {{1, 1}}},
            {GameCore::Utilities::MakeHash("IMPROVEMENT_PLANTATION"), {{0, 0}, {2, 2}}},
            {GameCore::Utilities::MakeHash("IMPROVEMENT_FARM"), {{0, 1}}}};
        defs.resources.resize(52);
        defs.resources[iron] = PlotRows::resource({0x4001, 0x5001, "strategic", bronze});
        defs.resources[tobacco] = PlotRows::resource({0x4002, 0xa9f06a65, "luxury"});
        viewer.techs = &state.techs;
        viewer.culture = &state.culture;
        viewer.unlocked.resize(52);
        viewer.revealed.emplace(map.GetPlotCount(), 0xffff);
        yields.techs = &techs;
        yields.culture = &culture;
        yields.players.slots[0] = {0, &viewer};
        yields.cities.push_back({city.key, map.GetPlotIndex(worker_plots[0].location), &city.buildings});
        plot.owner = 0;
        plot.city_id = capital;
        plot.terrain = location == hills ? 1 : 0;
        plot.resource = location == hills ? iron : tobacco;
        (*viewer.revealed)[p.index] = plot.resource;
        tile.resource_count = 1;
        tile.area = 0;
        w.areas[0].counts.resize(3);
        w.definitions.resize(3);
        for (auto& row : w.definitions) row.units.push_back({0});
        w.definitions[mine].tech = mining;
        w.definitions[mine].terrains = {{1}};
        w.definitions[mine].resources = {{iron}};
        w.definitions[plantation].tech = irrigation;
        w.definitions[plantation].resources = {{tobacco}};
        w.definitions[farm].terrains = {{0}};
        w.consumption.resize(52);
        w.consumption[iron] = GameCore::Definition::Resource_Consumption{true, 0, 2, 50};
        w.players.try_emplace(0);
        gameplay.Initialize(3017048674u);
        gameplay.calls = 601;
        map_rng.Initialize(222);
        events.clear();
        moves.clear();
    }

    init::GrantPlayer& roster() { return grants.players.at(0); }
    GameCore::Unit::Instance& unit() { return roster().units.at(actor); }
    GameCore::Unit::Operations::Manager manager() {
        return {roster().movement.units.at(actor), unit().operations, &cache, context, *this};
    }
    ops::Request request(Id type) {
        ops::Request result;
        check(handler.MakeRequest(context, type, result), "registered request");
        return result;
    }
    py::Plot& adjacent(Id dir) {
        return yields.plots.at(map.GetAdjacentPlot(p.location, dir)->index);
    }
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
    void Send(Id, Hash, ops::Event event) override { events.push_back(event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void base_improvement() {
    using Base = GameCore::Unit::Operations::BuildImprovement;
    namespace uo = UnitOperations;
    Fixture f;
    auto manager = f.manager();
    const Hash hash = f.handler.hash;
    const Hash key = f.defs.improvements[plantation].hash;
    f.w.definitions[plantation].SetImprovementType("IMPROVEMENT_PLANTATION");
    uo::Definitions rows{{{ops::skip_hash}, {hash}}};
    uo::Registry registry(rows);
    registry.Bind(f.context);
    ops::Request req;
    req.flags = 27;
    check(!Base::MakeRequest(f.context, farm, req) && req.flags == 27 &&
          Base::GetOperationType(f.context) == -1 && Base::GetRequestImprovementType(req) == -1,
          "base request requires a registered improvement handler");
    check(Base::Register(registry, f.w), "register base improvement");
    registry.Bind(f.context);
    const auto* base = dynamic_cast<const Base*>(registry.GetHandlerFromHash(hash));
    check(base && Base::GetOperationType(f.context) == 1 &&
          GameCore::Unit::Operations::GetImprovementReference(f.w, Id(key)) == plantation &&
          GameCore::Unit::Operations::GetImprovementReference(f.w, -1) == -1,
          "base improvement hash lookup");
    base->SetAsRequestImprovementType(nullptr, mine);
    base->SetAsRequestImprovementType(&req, farm);
    const auto shared = req;
    base->SetAsRequestImprovementType(&req, mine);
    check(Base::GetRequestImprovementType(shared) == mine && Base::MakeRequest(f.context, Id(key), req) &&
          req.parameters != shared.parameters && req.flags == 27 && req.runtime_id == 1 &&
          Base::GetRequestImprovementType(req) == Id(key), "base setter shares and factory replaces");
    check(registry.MakeRequest(hash, {{uo::Key::modifiers, UINT32_MAX}, {uo::Key::improvement, key}}, req),
          "base improvement typed request");
    auto* params = Base::EditParameters(req.parameters.get());
    ::Data::TypedVariantMap args;
    check(params == Base::GetParameters(req.parameters.get()) && params->improvement == plantation &&
          params->Write(args) && args.at(uo::Key::improvement).AsUnsigned() == plantation &&
          params->toString() == "improvement type: 1 (IMPROVEMENT_PLANTATION), uiModifiers: 4294967295",
          "improvement arguments and raw views");
    std::stringstream buffer;
    uo::Codec::WriteRequest(buffer, req);
    check(params->Read({}) && params->improvement == -1, "absent improvement clears prior value");
    uo::Codec{registry}.ReadRequest(buffer, req);
    check(req.parameters->improvement == plantation && req.parameters->modifiers == -1,
          "base improvement request stream restores modifiers and index");
    auto& row = f.w.definitions[plantation];
    row.adjacent_plot = true;
    Preview preview;
    check(!base->CanStart(manager, req, f.p.location, false, &preview) && preview.missing_tech == irrigation &&
          !preview.yields.empty() && manager.CanStart(req, {}, true) &&
          !f.handler.CanStart(manager, req, f.p.location, true), "base exclusion skips adjacent filter");
    f.roster().techs.acquired[irrigation] = true;
    f.w.drought_improvements[3] = {plantation};
    f.yields.climate.droughts.push_back(py::Drought{3, true, {f.p.index}});
    uo::Results results;
    check(manager.CanStart(ops::Operation{1}, {}, false, &results) &&
          results.arrays.at(0x85339de1) == std::vector<Hash>{plantation, farm} &&
          results.scalars.at(0xab9bf27c) == plantation && base->GetBestValidImprovement(nullptr, f.unit(), 0) == -1 &&
          base->GetBestValidImprovement(&f.p, f.unit(), 0) == plantation, "base candidates and best");
    uo::Results xp_results;
    check(f.handler.CanStart(manager, {}, f.p.location, false, &xp_results) &&
          xp_results.arrays.at(0x85339de1) == std::vector<Hash>{farm},
          "XP2 enumeration excludes adjacent builds");
    row.adjacent_plot = false;
    check(manager.CanStart(req) && !f.handler.CanStart(manager, req, f.p.location, false),
          "drought is checked by XP2 only");
    f.game.local_observer = 1000;
    ops::StartData invalid;
    ops::Request bad;
    base->SetAsRequestImprovementType(&bad, 88);
    base->Start(manager, GameCore::Unit::Operations::Node{bad}, invalid);
    check(invalid.remove && !invalid.action && f.events.size() == 1 &&
          Hash(f.events.front().type) == 0xb6b48d9c && GetBuildCharges(f.unit()) == 3,
          "invalid improvement still reports observer before removal");
    ops::StartData data;
    base->Start(manager, GameCore::Unit::Operations::Node{req}, data);
    check(data.action && data.remove && f.plot.improvement == plantation && GetBuildCharges(f.unit()) == 2 &&
          !manager.unit.CanMove() && f.reallocations == 1 && f.gameplay.calls == 601,
          "base placement, citizen reallocation and movement without gameplay draws");

    registry.RegisterXP2({.build = &f.w});
    registry.Bind(f.context);
    check(GameCore::Unit::Operations::XP2::BuildImprovement::GetOperationType(f.context) == 1 && Base::MakeRequest(f.context, plantation, req) &&
          dynamic_cast<UnitOperations::BuildParameters*>(req.parameters.get()) &&
          GameCore::Unit::Operations::XP2::BuildImprovement::GetParameters(req.parameters.get())->toString() ==
              "improvement type: 1 (IMPROVEMENT_PLANTATION), uiModifiers: 0",
          "base AI request dispatches the XP2 parameter factory and setter");
}

void district_operation() {
    using Handler = GameCore::Unit::Operations::BuildDistrict;
    namespace uo = UnitOperations;
    Fixture f;
    f.plot.resource = -1;
    (*f.viewer.revealed)[f.p.index] = 0xffff;
    auto& city = f.cities.players[0].cities.at(capital);
    city.identity.location = {18, 8};
    std::array<ZoningDefinition, 2> rows{};
    rows[0].internal = true;
    rows[1] = {.type = "CAMPUS", .hash = 0x71d9cd60, .technology = irrigation, .civic = 0};
    GameCore::Player::Districts player{rows, {1, 1}};
    GameCore::City::Districts districts{player, f.yields, {}, f.yields.cities.front().center};
    Wonders::World terrain{f.w};
    DistrictConstruction::World sites{terrain, rows};
    DistrictConstruction::Construction{sites, city}.Bind(districts);
    city.queue.zoning_plots.assign(2, -1);
    city.queue.districts_q8.assign(2, 0);
    city.queue.district_multipliers_q8.assign(2, 256);
    // The district operation has hash INVALID and is absent from XP2 startup.
    uo::Definitions definitions{{{0}}};
    uo::Registry registry(definitions);
    registry.RegisterXP2();
    registry.Bind(f.context);
    check(Handler::GetOperationType(f.context) == -1 && Handler::Register(registry, sites),
          "district handler requires an explicit slot");
    registry.Bind(f.context);
    const auto* h = dynamic_cast<const Handler*>(registry.GetHandler(0));
    ops::Request req;
    check(h && Handler::GetOperationType(f.context) == 0 &&
          registry.MakeRequest(0, {{0x72206d37, rows[1].hash}, {uo::Key::modifiers, 17}}, req) &&
          Handler::GetRequestDistrictType(req.parameters) == 1, "district hash resolves on input");
    auto* params = Handler::EditParameters(req.parameters.get());
    check(params == Handler::GetParameters(req.parameters.get()) && params->Read({}) &&
          params->toString() == "district type: 1 (CAMPUS), uiModifiers: 17",
          "absent district keeps the previous value");
    std::stringstream buffer;
    params->WriteStream(buffer);
    Handler::SetAsRequestDistrictType(req.parameters, -1);
    auto manager = f.manager();
    ops::StartData data;
    h->Start(manager, GameCore::Unit::Operations::Node{req}, data);
    check(!manager.CanStart(req) && !data.action && !data.remove && f.events.empty(),
          "invalid district leaves caller and unit untouched");
    params->ReadStream(buffer);
    check(Handler::GetRequestDistrictType(req.parameters) == 1 && params->modifiers == 17 &&
          !manager.CanStart(req, {}, true), "district exclusion still checks technology");
    f.roster().techs.acquired[irrigation] = true;
    check(!manager.CanStart(req), "district civic prerequisite");
    rows[1].civic = -1;
    f.plot.owner = 1;
    check(!manager.CanStart(req, {}, true), "district placement requires ownership");
    f.plot.owner = 0;
    SetBuildCharges(f.unit(), 0);
    check(!manager.CanStart(req, {}, true), "district needs build charges");
    SetBuildCharges(f.unit(), 3);
    f.unit().EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(0), 0);
    check(!manager.CanStart(req), "district rejects great people");
    f.unit().EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(-1), GameCore::GreatPersonClassTypes(-1), 0);
    f.w.SetImprovementType(&f.p, farm, 0, -1, false);
    check(!manager.CanStart(req), "district cannot displace a permanent improvement");
    terrain.removable_improvements.insert(farm);
    check(manager.CanStart(req), "district placement admitted");
    std::vector<Hash> plot_events;
    f.w.plot_report = [&](Hash event, PlotCoord plot, Id) {
        check(plot == f.p.location, "displaced improvement location");
        plot_events.push_back(event);
    };
    f.game.local_observer = 1000;
    f.game.processor.local_player = 0;
    f.game.allocation = f.game.lists.ever_alive = f.game.lists.alive = {0};
    GameCore::Map::Player::Visibility::Manager sight{f.game};
    f.game.visibility = &sight;
    sight.Initialize(44, 26, true, false);
    sight.ChangeVisibilityCount(0, f.p.index, 2); // Improvement and independent sight.
    h->Start(manager, GameCore::Unit::Operations::Node{req}, data);
    const auto* district = sites.EditDistrictAt(f.p.location);
    check(data.action && !data.remove && district && district->IsComplete() && district->GetType() == 1 &&
          !manager.unit.CanMove() && GetBuildCharges(f.unit()) == 2 && f.gameplay.calls == 601,
          "placed district completed immediately with one charge and no gameplay draws");
    check(f.events.size() == 6 && Hash(f.events[0].type) == 0xb6b48d9c &&
          f.events[1] == ops::Event{ops::EventType::started, 0, 1} && f.events[2].subtype == 0xb164c04c &&
          f.events[3] == ops::Event{ops::EventType(0xc3183902), 0, 100, 0, f.p.location} &&
          Hash(f.events[4].type) == 0x28d6ebbe && Hash(f.events[5].type) == 0xb2176dc4,
          "district completion and visibility events precede charge change");
    check(f.plot.improvement == -1 && plot_events.size() >= 2 &&
          plot_events[plot_events.size()-2] == 0xf391d7b3 && plot_events.back() == 0xb1a27578,
          "visible displaced improvement reports use the original type");
    Fixture lost;
    lost.plot.owner = 1;
    SetBuildCharges(lost.unit(), 1);
    Wonders::World other_terrain{lost.w};
    DistrictConstruction::World other_sites{other_terrain, rows};
    auto other = Handler::Create(other_sites);
    auto other_manager = lost.manager();
    GameCore::Unit::Operations::Node order;
    order.parameters = other->MakeParameters();
    Handler::SetAsRequestDistrictType(order.parameters, 1);
    ops::StartData failed;
    other->Start(other_manager, order, failed);
    check(failed.action && !failed.remove && other_manager.operations.delayed_death &&
          !other_sites.EditDistrictAt(lost.p.location) && Hash(lost.events.back().type) == 0xc1300ee7 &&
          lost.gameplay.calls == 601,
          "lost ownership does not cancel charge consumption or delayed death at start");
}

void requests() {
    Fixture f;
    auto& h = f.handler;
    check(h.hash == 0x1d60e778 && h.GetOperationHash() == h.hash, "XP2 handler");
    ops::Request request;
    auto missing = f.context;
    missing.handlers.clear();
    check(!h.MakeRequest(missing, mine, request) && h.GetRequestImprovementType(request) == -1,
          "missing registration and parameters");
    h.SetAsRequestImprovementType(nullptr, mine);
    h.SetAsRequestImprovementType(&request, mine);
    auto copy = request;
    h.SetAsRequestImprovementType(&copy, farm);
    check(h.GetRequestImprovementType(request) == farm, "shared parameters");
    check(h.MakeRequest(f.context, plantation, request) && request.runtime_id == 9 &&
          h.GetRequestImprovementType(request) == plantation && h.GetRequestImprovementType(copy) == farm,
          "MakeRequest replaces shared parameters");
    const auto hash = static_cast<Id>(f.defs.improvements[plantation].hash);
    check(f.w.GetImprovementReference(hash) == plantation && f.w.GetImprovementReference(mine) == mine &&
          f.w.GetImprovementReference(-1) == -1 && f.w.GetImprovementReference(42) == -1,
          "valid index or type hash");
    auto m = f.manager();
    check(!h.CanStart(m, request, {}, false) && !h.CanStart(m, request, f.p.location, false) &&
          h.CanStart(m, request, f.p.location, true), "visibility bypasses tech");
    Preview preview;
    check(!h.CanStart(m, request, f.p.location, false, &preview) &&
        preview.yields.size() == 1 && preview.yields[0].amount == 2, "preview before prerequisites");
    check(!m.CanStart(ops::Operation{9}) &&
          h.CanStart(m, {}, f.p.location, false, &preview) && preview.candidates == std::vector<Id>{farm} &&
          preview.best == plantation, "unit list and best plot choice use different filters");
    check(h.GetBestValidImprovement(f.p, f.unit(), 0) == plantation, "first buildable placement");
    f.plot.improvement = farm;
    check(h.GetBestValidImprovement(f.p, f.unit(), 0) == -1, "occupied before AI");
    f.plot.improvement = -1;
    f.plot.city_id = second;
    check(h.GetBestValidImprovement(f.p, f.unit(), 0) == -1, "missing owning city");
    f.plot.city_id = capital;
    f.roster().techs.acquired[irrigation] = true;
    check(m.CanStart(f.request(hash)), "hash resolves to a canonical index");
    auto& row = f.w.definitions[plantation];
    row.adjacent_plot = true;
    check(!m.CanStart(request, {}, true), "adjacent operation excluded even for visibility");
    row.adjacent_plot = false;
    f.tile.fallout = true;
    check(!m.CanStart(request, {}, true), "fallout before preview");
    f.tile.fallout = false;
    f.w.drought_improvements[3] = {plantation};
    ResourceClimate fuel{};
    GameCore::Game::Climate::Manager climate{fuel, &f.yields};
    Simulation::RandomEvents::Manager events{climate};
    Simulation::Weather::Context weather{events};
    climate.Initialize(&weather);
    weather.droughts = {{3, 0, f.p.index, 4, f.p.index, 1, {f.p.index}}};
    climate.InitializeLists(0);
    check(climate.GetDroughtModel().GetActiveDroughtTypeAtPlot(f.p.index) == 3 &&
          f.yields.climate.GetActiveDroughtTypeAtPlot(f.p.index) == 3, "builder and climate share active plots");
    check(f.w.IsDroughtRelatedImprovement(3, plantation) && !f.w.IsDroughtRelatedImprovement(9, plantation)
          && !m.CanStart(request) && m.CanStart(request, {}, true) && m.CanStart(f.request(hash)),
          "drought compares original request value");
    f.yields.climate.droughts.clear();
    row.civic = 0;
    check(!m.CanStart(request), "missing civic");
    f.roster().culture.acquired[0] = true;
    check(m.CanStart(request), "acquired civic");
    row.units = {{1}};
    check(!m.CanStart(request), "wrong builder");
    row.units.push_back({0});
    f.w.used_great_person_charges = [](const GameCore::Unit::Instance&) { return true; };
    check(m.CanStart(request), "ordinary builder skips Great Person action check");
    f.w.used_great_person_charges = {};
    m.unit.remaining_q8 = 0;
    check(!m.CanStart(request, {}, true), "exhausted unit");
    m.unit.remaining_q8 = 512;
    SetBuildCharges(f.unit(), 0);
    check(!m.CanStart(request, {}, true), "zero charges");
}

void previews() {
    Fixture f;
    auto m = f.manager();
    auto& row = f.w.definitions[plantation];
    row.civic = 0;
    row.housing = {2, 3};
    row.defense_modifier = 7;
    row.fortification = 2;
    row.air_slots = 3;
    auto& def = f.defs.improvements[plantation];
    def.appeal_yield = py::food;
    def.appeal_percent = 50;
    f.plot.appeal = 5;
    Preview out;
    const auto preview = [&] {
        out = {};
        return f.handler.CanStart(m, f.request(plantation), f.p.location, false, &out);
    };
    f.w.drought_improvements[3] = {plantation};
    f.yields.climate.droughts.push_back(py::Drought{3, true, {f.p.index}});
    check(!preview() && out.drought && out.yields.empty(), "drought blocks preview before yields");
    f.yields.climate.droughts.clear();
    check(!preview() && out.missing_tech == irrigation && out.missing_civic == -1 &&
          out.yields.size() == 2 && out.last_yield_from_appeal && out.yields.back().yield == 0 &&
          out.yields.back().amount == 2 && std::get<float>(out.housing) == 2.0f / 3.0f &&
          out.defense == 7 && out.fortification == 7 && out.air_slots == 3,
          "positive appeal and descriptive values before tech rejection");
    f.roster().techs.acquired[irrigation] = true;
    row.housing = {3, 0};
    f.plot.appeal = -3;
    row.defense_modifier = -1;
    row.air_slots = 0;
    check(!preview() && out.missing_civic == 0 && !out.last_yield_from_appeal &&
          std::get<Id>(out.housing) == 3 && !out.defense && out.fortification == -1 && !out.air_slots,
          "whole housing and nonpositive defense in fortification description");
    f.roster().culture.acquired[0] = true;
    GameCore::Game::GreatPeople people;
    people.individuals = {{0, 0, 2}};
    Score::Eras scores;
    GameCore::Game::Eras eras{f.game, people, f.techs, f.culture, scores};
    GreatPeople::GreatGrants grants{f.grants, eras, f.defs};
    f.w.used_great_person_charges = [&](const GameCore::Unit::Instance& u) { return grants.HasUsedActionCharges(u); };
    f.unit().EditGreatPerson().Set(GameCore::GreatPersonIndividualTypes(0), GameCore::GreatPersonClassTypes(0), 2);
    check(preview() && out.will_retire && !out.used_action, "fresh Great Person warning");
    f.unit().EditGreatPerson().ChangeActionCharges(-1);
    check(!preview() && out.used_action && !out.will_retire && !m.CanStart(f.request(plantation)) &&
          f.plot.improvement == -1 && f.unit().build_charges == 3 && f.gameplay.calls == 601,
          "spent action rejection without placement or charge loss");
}

void business() {
    Fixture f;
    auto& w = f.w;
    auto m = f.manager();
    auto& industry = w.definitions[plantation];
    industry.mode = Mode::industry;
    industry.tech = -1;
    auto& corporation = w.definitions[farm];
    corporation.mode = Mode::corporation;
    corporation.resources = {{tobacco}};
    w.resource_effects[{Mode::industry, tobacco}] = "industry effect";
    w.resource_effects[{Mode::corporation, tobacco}] = "corporation effect";
    CityTransfer::World cities{f.cities};
    GameCore::Game::Economic::Manager manager;
    manager.world = &w;
    manager.cities = &cities;
    manager.capability = [](Hash) { return true; };
    manager.allowance = [](Id, Hash) { return 1; };
    manager.Reset();
    manager.map_resources[tobacco] = 3;
    check(!w.CanCreateIndustryAt(0, plantation, &f.p, nullptr), "economic mode disabled");
    w.economy.emplace(BusinessRules{manager, mining, irrigation, 2, 3});
    f.game.lists.majors = {0};
    f.game.players[0].city_order = {Id(capital)};
    f.cities.plots[f.p.index].purchased = WorkerCityID{0, capital};
    Preview out;
    const auto preview = [&](Id id) {
        out = {};
        return f.handler.CanStart(m, f.request(id), f.p.location, false, &out);
    };
    check(!w.CanHaveIndustry(0, tobacco, &out) && out.business == BusinessFailure::none,
          "Currency prerequisite");
    f.roster().techs.acquired[mining] = true;
    check(!w.CanHaveIndustry(0, iron, &out) && out.business == BusinessFailure::not_luxury,
          "industry requires luxury");
    manager.corporations = {{1, tobacco, true}};
    check(!w.CanHaveCorporation(0, tobacco, &out) && out.business == BusinessFailure::rival_corporation &&
          out.required == 0 && out.controlled == 0, "tied rival beats missing industry");
    w.definitions[mine].resources = {{tobacco}};
    for (Id index : {0, 1}) {
        f.cities.plots[index].purchased = WorkerCityID{0, capital};
        auto& deposit = f.yields.plots[index];
        deposit.owner = 0;
        deposit.city_id = capital;
        deposit.resource = tobacco;
        deposit.improvement = mine;
        w.tiles[index].resource_count = 1;
        manager.CalculatePlayerControlledResources();
        if (!index) check(!w.CanHaveIndustry(0, tobacco, &out) && out.required == 2 &&
                          out.controlled == 1, "industry needs full quantity");
    }
    check(w.CanHaveIndustry(0, tobacco, nullptr), "foreign corporation does not block industry");
    check(w.CanCreateIndustryAt(0, plantation, &f.p, nullptr) && preview(plantation) &&
          out.resource_effect == "industry effect", "owned site with matching resource");
    check(!w.CanFoundCorporationAt(0, farm, &f.p, nullptr) && !preview(farm) && out.needs_industry &&
          out.resource_effect == "corporation effect", "corporation requires industry");
    check(out.business == BusinessFailure::missing_industry, "missing player industry");
    const auto index = f.map.GetAdjacentPlot(f.p.location, 0)->index;
    f.cities.plots[index].purchased = WorkerCityID{0, capital};
    auto& other = f.adjacent(0);
    other.owner = 0;
    other.city_id = capital;
    other.improvement = farm;
    check(!preview(plantation) && out.city_has_business, "same-city corporation blocks industry");
    other.improvement = plantation;
    check(!preview(plantation) && out.city_has_business, "same-city industry blocks industry");
    other.city_id = second;
    check(preview(plantation) && !out.city_has_business, "different owning city");
    manager.industries = {{0, tobacco, true}};
    check(!w.CanHaveIndustry(0, tobacco, &out) && out.business == BusinessFailure::industry_present,
          "existing industry even if deactivated");
    check(!w.CanHaveCorporation(0, tobacco, nullptr), "Economics prerequisite");
    f.roster().techs.acquired[irrigation] = true;
    check(!w.CanHaveCorporation(0, tobacco, &out) && out.required == 3 && out.controlled == 2,
          "corporation quantity after defeating rival");
    manager.map_resources[tobacco] = 2;
    check(w.CanHaveCorporation(0, tobacco, nullptr), "map supply caps required quantity");
    f.plot.improvement = plantation;
    check(w.CanFoundCorporationAt(0, farm, &f.p, nullptr) && preview(farm), "upgrade active industry");
    f.plot.pillaged = true;
    check(!preview(farm) && out.needs_industry, "corporation failure rechecks requested mode");
    f.plot.pillaged = false;
    manager.corporations.push_back({0, tobacco});
    check(!preview(farm) && out.needs_industry && out.business == BusinessFailure::corporation_present,
          "resource eligibility checked before upgrade");
    manager.corporations.clear();
    corporation.resources.clear();
    check(!w.CanFoundCorporationAt(0, farm, &f.p, nullptr), "corporation resource row required");
    f.plot.improvement = -1;
    w.SetImprovementType(&f.p, plantation, 0, -1, false);
    check(manager.GetResourceMonopolyPlayer(tobacco) == 0, "placement recalculates monopolies");
    f.plot.owner = 1;
    check(!w.CanCreateIndustryAt(0, plantation, &f.p, nullptr), "foreign industry site");
}

void eligibility() {
    Fixture f;
    auto& w = f.w;
    auto& row = w.definitions[plantation];
    const auto legal = [&](bool potential = false) {
        return w.CanHaveImprovement(f.p, plantation, 0, potential);
    };
    check(!w.CanEverHave(plantation, -1) && !w.CanEverHave(9, 0) && w.CanEverHave(plantation, 0),
          "basic trait eligibility");
    row.trait = 7;
    f.viewer.civilization_traits = {{7}};
    check(!w.CanEverHave(plantation, 0), "both trait definitions needed");
    f.viewer.leader_traits.emplace();
    check(w.CanEverHave(plantation, 0), "civilization trait");
    f.viewer.civilization_traits->clear();
    check(!legal() && !w.CanBuildImprovement(plantation, 0, 0, false), "trait denial");
    auto* player = f.game.AllocateInstance(0);
    player->AddSpecialAllowedImprovement(GameCore::ImprovementTypes(plantation));
    check(legal() && w.CanBuildImprovement(plantation, 0, 0, false), "live grant overrides trait");
    player->RemoveSpecialAllowedImprovement(GameCore::ImprovementTypes(plantation));
    check(!legal() && !w.CanBuildImprovement(plantation, 0, 0, false), "live grant removed");
    w.players[0].city_allowed[second].insert(plantation);
    check(!legal() && w.CanBuildImprovement(plantation, 0, 0, false), "different city allows candidate");
    w.players[0].city_allowed[capital].insert(plantation);
    row.units = {{1}, {0}};
    check(legal() && !w.CanBuildImprovement(plantation, 0, 0, true) &&
          w.CanBuildImprovement(plantation, 0, -1, true), "first reference vs owned unit search");
    row.trait = -1;
    row.enforce_terrain = true;
    check(!legal(), "enforced terrain");
    row.terrains = {{0, mining}};
    check(legal(), "resource branch checks terrain membership only");
    f.plot.resource = -1;
    check(!legal(), "enforced terrain with required resource");
    row.enforce_terrain = false;
    check(!legal(), "terrain tech locked");
    f.roster().techs.acquired[mining] = true;
    check(legal(), "terrain tech unlocked");
    f.plot.feature = 0;
    row.features = {{0, mining, 0}};
    check(!w.ValidFeature(0, plantation, 0) && !w.ValidFeature(0, 9, 0) && !legal(),
          "feature needs both prerequisites");
    f.roster().culture.acquired[0] = true;
    check(w.ValidFeature(0, plantation, 0) && legal(), "valid feature");
    row.features.clear();
    f.cities.features[0].removable = true;
    check(!legal() && legal(true), "potential after feature removal");
    f.plot.resource = tobacco;
    check(legal(), "resource permits retained feature");
    row.resources.front().must_remove_feature = true;
    check(!legal(), "resource requires clearing");
    f.plot.feature = 1;
    check(!legal(true), "natural wonder");
    f.plot.feature = -1;
    f.plot.owner = -1;
    check(!legal() && legal(true), "outside territory");
    row.outside = true;
    check(legal(), "unowned construction");
    f.plot.owner = 1;
    py::Player vassal;
    vassal.suzerain = 0;
    f.yields.players.slots[1] = {1, &vassal};
    check(!legal(), "outside permission does not extend to vassal");
    row.outside = false;
    check(legal(), "suzerain");
    row.only_open_borders = true;
    check(!legal(), "open borders required");
    w.players[0].open_borders_from.insert(1);
    check(legal(), "open borders granted");
    row.only_open_borders = false;
    f.plot.owner = 0;
    row.mode = Mode::industry;
    check(!legal(), "economic mode unavailable");
    w.players[0].economic_mode = true;
    w.economic_allowed = [](Id, Id, const Plot&, Mode mode) { return mode == Mode::industry; };
    check(legal(), "industry query");
    row.mode = Mode::ordinary;
    f.tile.national_park = true;
    check(!legal(), "national park");
    f.tile.national_park = false;
    f.tile.flooded = true;
    check(!legal(), "flooded");
    f.tile.flooded = false;
    f.tile.mountain = true;
    check(!legal(), "mountain");
    f.tile.mountain = false;
    row.river = true;
    row.minimum_appeal = 3;
    check(!legal(), "river");
    f.plot.river = true;
    check(!legal(), "appeal");
    f.plot.appeal = 3;
    check(legal(), "minimum appeal inclusive");
    f.plot.terrain = 2;
    check(!legal(), "land improvement on water");
    f.plot.terrain = 0;
    py::DistrictState district{1, false};
    f.plot.district = &district;
    check(!legal(), "incomplete district blocks construction");
}

void placement_rows() {
    Fixture f;
    auto& w = f.w;
    auto& defs = f.defs;
    const Hash civic = GameCore::Utilities::MakeHash("CIVIC_CODE_OF_LAWS");
    f.culture.definitions.front().hash = civic;
    const Hash technology = GameCore::Utilities::MakeHash("TECH_IRRIGATION");
    const Hash techs[]{101, technology, 103, 104, 105};
    const Hash key = defs.improvements[farm].hash;
    const auto& culture = f.culture.definitions.front();
    check(ValidTerrain::MatchesTerrain(defs.terrains[1], 101) &&
          !ValidTerrain::MatchesTerrain(defs.terrains[0], 101), "terrain hash");
    check(ValidTerrain::MatchesImprovement(defs.improvements[farm], key) &&
          !ValidTerrain::MatchesImprovement(defs.improvements[mine], key), "terrain improvement hash");
    check(ValidTerrain::MatchesCivic(culture, civic) && !ValidTerrain::MatchesCivic(culture, 0),
          "terrain prerequisite civic hash");
    check(ValidTerrain::MatchesTechnology(technology, technology) &&
          !ValidTerrain::MatchesTechnology(technology, 0), "terrain prerequisite technology hash");
    check(ValidFeature::MatchesFeature(defs.features[0], 200) &&
          !ValidFeature::MatchesFeature(defs.features[1], 200), "feature hash");
    check(ValidFeature::MatchesImprovement(defs.improvements[farm], key) &&
          !ValidFeature::MatchesImprovement(defs.improvements[mine], key), "feature improvement hash");
    check(ValidFeature::MatchesCivic(culture, civic) && !ValidFeature::MatchesCivic(culture, 0),
          "feature prerequisite civic hash");
    check(ValidFeature::MatchesTechnology(technology, technology) &&
          !ValidFeature::MatchesTechnology(technology, 0), "feature prerequisite technology hash");

    defs.terrains.emplace_back().hash = 100;
    const PlacementRow terrains[]{{key, 999}, {key, 100, civic, technology}, {key, 100}};
    const PlacementRow features[]{{0, 200}, {key, 200, civic, technology}, {key, 200}};
    LoadPlacementRows(w, terrains, features, techs);
    const auto& row = w.definitions.at(farm);
    check(row.terrains.size() == 2 && row.terrains[0].type == 0 && row.features.size() == 2 &&
          row.features[0].tech == irrigation && row.features[0].civic == 0,
          "first collection index and ordered prerequisite rows");
    f.plot.resource = -1;
    const auto legal = [&] { return w.CanHaveImprovement(f.p, farm, 0, false); };
    check(!legal() && !w.ValidFeature(0, farm, 0), "failed civic stops before second matching row");
    check(w.ValidFeature(-1, farm, 0) && w.CanHaveImprovement(f.p, farm, -1, false),
          "no player skips gated row");
    f.roster().culture.acquired[0] = true;
    check(!legal() && !w.ValidFeature(0, farm, 0), "technology still required");
    f.roster().techs.acquired[irrigation] = true;
    check(legal() && w.ValidFeature(0, farm, 0), "placement uses the bound grants");
    f.plot.terrain = 3;
    check(!legal(), "duplicate terrain hash resolves to first index");
    f.plot.feature = 0;
    check(legal(), "feature before terrain");
}

void placement_visitors() {
    Fixture f;
    auto& w = f.w;
    bool found = false;
    const AdjacentImprovement improvement{f.yields, farm, found};
    improvement(nullptr);
    improvement(&f.p);
    check(!found, "empty improvement");
    f.plot.improvement = farm;
    improvement(&f.p);
    f.plot.improvement = -1;
    improvement(&f.p);
    check(found, "improvement result retained");
    found = false;
    const AdjacentSpecialty specialty{w, 0, found};
    w.specialty_districts.insert(1);
    py::DistrictState district{1, false};
    f.plot.district = &district;
    specialty(nullptr);
    specialty(&f.p);
    check(!found, "incomplete specialty ignored");
    district.complete = true;
    f.plot.owner = 1;
    specialty(&f.p);
    check(!found, "foreign specialty ignored");
    f.plot.owner = 0;
    specialty(&f.p);
    check(found, "owned completed specialty");
    found = false;
    const AdjacentResource resource{f.yields, tobacco, found};
    resource(nullptr);
    f.plot.resource = iron;
    resource(&f.p);
    check(!found, "explicit resource reads raw type");
    f.plot.resource = tobacco;
    resource(&f.p);
    check(found, "explicit resource row matches");
    const RevealedResource revealed{f.yields, 0, found};
    found = false;
    revealed.Sea(&f.p);
    check(!found, "land rejects revealed sea resource");
    f.plot.terrain = 2;
    f.defs.resources[tobacco].class_hash = py::artifact_class;
    revealed.Sea(&f.p);
    check(!found, "artifacts excluded");
    f.defs.resources[tobacco].class_hash = 0xa3fcd07b;
    revealed.Sea(&f.p);
    check(found, "sea bonus");
    found = false;
    revealed.Luxury(&f.p);
    check(!found, "bonus is not luxury");
    revealed.BonusOrLuxury(&f.p);
    check(found, "bonus qualifies");
    found = false;
    (*f.viewer.revealed)[f.p.index] = iron;
    revealed.BonusOrLuxury(&f.p);
    check(!found, "strategic excluded");
    (*f.viewer.revealed)[f.p.index] = tobacco;
    f.defs.resources[tobacco].class_hash = 0xa9f06a65;
    revealed.Luxury(&f.p);
    check(found, "revealed luxury qualifies");
}

void visibility_changes() {
    Fixture f;
    auto& game = f.game;
    game.allocation = game.lists.ever_alive = {0, 1};
    GameCore::Map::Player::Visibility::Manager sight{game};
    game.visibility = &sight;
    sight.Initialize(44, 26, true, false);
    game.local_observer = 1;
    const Id i = f.p.index;
    f.plot.improvement = farm;
    auto& w = f.w;
    using Reports = std::vector<std::pair<Id, Id>>;
    Reports reports;
    w.plot_report = [&](Hash event, PlotCoord location, Id state) {
        check(event == 0xf391d7b3, "visibility report kind");
        reports.emplace_back(f.map.GetPlotIndex(location), state);
    };
    sight.SetRevealedImprovementType(1, i, mine);
    check(w.RestoreVisibility(f.p) && reports.empty(), "stale observer memory");
    sight.SetRevealedImprovementType(1, i, farm);
    sight.SetGroupRevealed(Visibility::combined, 1, i, true);
    sight.SetRevealedImprovementType(0, i, farm);
    game.visibility_disabled = true;
    check(w.RestoreVisibility(f.p) && reports.empty(), "disabled observer messages");
    game.visibility_disabled = false;
    check(w.RestoreVisibility(f.p) && reports == Reports{{i, 1}}, "revealed match");
    reports.clear();
    f.yields.plots[i - 1].improvement = mine;
    sight.SetRevealedImprovementType(1, i - 1, mine);
    sight.SetRevealedImprovementType(0, i - 1, plantation);
    sight.SetRevealedImprovementType(0, i + 1, farm);
    sight.SetGroupRevealed(Visibility::combined, 1, i + 2, true);
    sight.SetRevealedImprovementType(0, i + 3, mine);
    sight.SetRevealedImprovementType(1, i + 3, mine);
    check(w.RestoreVisibility() && reports == Reports{{i - 1, 0}, {i, 1}}, "dense restore order");
    reports.clear();
    check(w.SwapVisibility(-1) && reports == Reports{{i - 1, 0}, {i, 1}}, "no old observer");
    reports.clear();
    check(w.SwapVisibility(1) && reports.empty(), "same observer");
    game.visibility_disabled = true;
    check(w.SwapVisibility(0) && reports == Reports{{i - 1, 0}, {i, 1}, {i + 1, 0}},
          "swap reports type and sight differences with at least one remembered improvement");
    check(sight.GetRevealedImprovementType(0, i + 1) == farm &&
          sight.GetRevealedImprovementType(1, i + 1) == -1, "restoration leaves memory intact");
}

void adjacency() {
    Fixture f;
    auto& w = f.w;
    auto& row = w.definitions[farm];
    f.plot.resource = -1;
    const auto legal = [&] { return w.CanHaveImprovement(f.p, farm, 0, false); };
    check(!w.ValidAdjacentTerrain(f.p, farm) && !w.InvalidAdjacentFeature(f.p, farm) &&
          !w.ValidAdjacentResource(f.p, farm, 0) && w.IsAdjacentNotOwnedByPlayer(f.p, 0), "empty rows");
    row.frontier = true;
    for (Id d = 0; d < 6; ++d) f.adjacent(d).owner = 0;
    check(!w.IsAdjacentNotOwnedByPlayer(f.p, 0) && !legal(), "enclosed");
    row.frontier = false;
    row.adjacent_terrains = {1, 1};
    row.terrain_amount = 2;
    check(!legal(), "terrain minimum");
    f.adjacent(0).terrain = 1;
    check(w.ValidAdjacentTerrain(f.p, farm) && legal(), "duplicate adjacent terrain rows");
    row.invalid_adjacent_features = {0};
    f.adjacent(1).feature = 0;
    check(w.InvalidAdjacentFeature(f.p, farm) && !legal(), "excluded adjacent feature");
    f.adjacent(1).feature = -1;
    row.adjacent_resource_rows = {tobacco};
    check(!legal(), "required resource");
    f.adjacent(0).resource = tobacco;
    check(w.ValidAdjacentResource(f.p, farm, 0) && legal(), "raw resource for row index");
    row.adjacent_resource_rows.clear();
    row.luxury = true;
    (*f.viewer.revealed)[f.p.index] = 0xffff;
    check(!legal(), "luxury must be revealed");
    (*f.viewer.revealed)[f.map.GetAdjacentPlot(f.p.location, 0)->index] = tobacco;
    check(legal(), "revealed luxury");
    row.sea_resource = true;
    check(!legal(), "sea resource has priority");
    row.sea_resource = row.luxury = false;
    row.same_adjacent = false;
    f.adjacent(0).improvement = farm;
    check(!legal() && w.GetCountImprovementsAdjacent(f.p, farm) == 1, "same adjacent");
    f.adjacent(0).improvement = -1;
    f.plot.improvement = farm;
    check(!w.CanHaveImprovement(f.p, farm, 0, true), "radius query includes center");
    f.plot.improvement = -1;
    f.adjacent(0).improvement = farm;
    row.same_adjacent = true;
    row.in_line = true;
    f.adjacent(1).improvement = farm;
    check(!legal(), "would form triangle");
    f.adjacent(1).improvement = -1;
    f.adjacent(3).improvement = farm;
    check(legal(), "continue line");
    row.one_per_city = true;
    f.adjacent(3).city_id = capital;
    w.players[0].EditPlots().push_back(f.map.GetAdjacentPlot(f.p.location, 3)->index);
    check(!legal(), "one per city");
    row.one_per_city = false;
    row.no_specialty = true;
    py::DistrictState district{1, true};
    w.specialty_districts.insert(1);
    f.adjacent(4).district = &district;
    check(!legal(), "complete specialty district");
}

void placement() {
    Fixture f;
    auto& w = f.w;
    auto& state = w.players[0];
    GameCore::Player::Instance parent;
    parent.id = 7;
    struct Observer final : ArchiveSync {
        unsigned releases = 0;
        bool detached = false;
        void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
            if (releases == 0 && field.name == "m_uiImprovementArraySize" &&
                *static_cast<const unsigned*>(field.value) == 43) ++releases;
            else if (releases == 1 && field.name == "m_aiImprovements" &&
                     static_cast<const GameCore::Player::Improvements::PlotList*>(field.value)->back() == 42)
                ++releases;
        }
        void Detach(FAutoArchive& archive) noexcept override {
            detached = archive.variables.empty() && releases == 2 && archive.GetID() == 0x2a0007;
        }
    } observer;
    {
        GameCore::Player::Improvements owned(&parent, &observer);
        owned.Initialize(&parent);
        owned.AddImprovement(42);
        owned.EditArraySize() = 43;
    }
    check(observer.detached && parent.id == 7, "size and live plots released before archive, owner retained");
    GameCore::Player::Improvements fresh(&parent);
    check(fresh.m_pPlayer.IsNULL() && !fresh.ArraySize() && fresh.Plots().empty() &&
          fresh.m_syncArchive.GetID() == init::none, "improvement owner binding waits for initialization");
    state.EditArraySize() = 20;
    state.AddImprovement(33);
    state.Initialize(&parent);
    const auto key = GameCore::Player::ComponentID{GameCore::PlayerTypes(7), 0, GameCore::Player::ComponentID::PLAYER_IMPROVEMENTS}.GetBits();
    check(&state.GetPlayer() == &parent && state.Plots().empty() && state.m_syncArchive.GetID() == key &&
          !state.ArraySize(), "initialize resets plots and binds even an inactive player");
    state.EditArraySize() = 10;
    state.AddImprovement(17);
    state.Reset();
    check(&state.GetPlayer() == &parent && state.Plots().empty() && state.m_syncArchive.GetID() == key &&
          !state.ArraySize(), "reset retains parent and archive identity");
    state.AddImprovement(-1);
    state.AddImprovement(9);
    state.AddImprovement(9);
    state.AddImprovement(42);
    check(std::ranges::equal(state.Plots(), std::vector<Id>{9, 42}), "distinct ordered improvement plots");
    std::array<Id, 3> output{-1, -2, -3};
    state.GetImprovementPlots(nullptr, 2);
    state.GetImprovementPlots(output.data(), 0);
    check(output[0] == -1, "zero capacity does not write");
    state.GetImprovementPlots(output.data(), 1);
    check(output == std::array<Id, 3>{9, -2, -3}, "bounded plot prefix");
    state.GetImprovementPlots(output.data(), output.size());
    check(output == std::array<Id, 3>{9, 42, -3} && !state.ArraySize(),
          "stop at improvement count, leaving tail and archived size untouched");
    state.EditPlots().push_back(9);
    state.EditArraySize() = 1;
    state.GetImprovementPlots(output.data(), output.size());
    check(output == std::array<Id, 3>{9, 42, 9}, "copy preserves duplicates regardless of size word");
    state.RemoveImprovement(9);
    check(std::ranges::equal(state.Plots(), std::vector<Id>{42}), "erase every match");
    state.RemoveImprovement(42);
    auto& area = w.areas.at(0);
    area.ChangeImprovementCount(-1, 1);
    area.ChangeImprovementCount(1, INT32_MAX);
    area.ChangeImprovementCount(1, 1);
    check(area.counts[1] == INT32_MIN, "area count wraps");
    area.counts[1] = 0;
    const auto directions = [&] {
        return f.plot.GetDynamicProperties(py::improvement_properties).FindVariant(py::directions);
    };
    std::vector<Id> changes;
    w.visibility = [&](Id owner, Id index, Id delta) {
        check(owner == 0 && f.cities.plots[f.p.index].improvement_owner == 0, "visibility owner");
        changes.push_back(index * delta);
    };
    w.SetImprovementOwner(f.p, 0);
    w.SetImprovementOwner(f.p, 0);
    check(changes.size() == 7 && changes.front() == f.p.index &&
          changes[1] == f.map.GetAdjacentPlot(f.p.location, 0)->index, "center then directions");
    w.SetImprovementOwner(f.p, 63);
    check(changes.size() == 14 && changes[7] == -f.p.index && state.Plots().empty() &&
          f.cities.plots[f.p.index].improvement_owner == -1, "invalid replacement clears sight and owner");
    std::vector<Id> order;
    w.constructed = [&](const Plot& p, const GameCore::ImprovementInitializationParameters& params) {
        check(f.plot.improvement == params.type && std::ranges::equal(state.Plots(), std::vector<Id>{p.index}) &&
              area.counts[params.type] == 1, "constructed state visible");
        order.push_back(params.type);
    };
    w.destroyed = [&](const Plot&, Id owner, Id type, bool pillaged) {
        check(owner == 0 && f.plot.improvement == -1 && !f.plot.pillaged &&
              pillaged == (type == farm) && state.Plots().empty() && area.counts[type] == 0,
              "removed state before replacement");
        order.push_back(-1);
    };
    w.calculate_monopolies = [&] { order.push_back(8); };
    GameCore::ImprovementInitializationParameters params{farm, 0, 3, true};
    check(params.flag && params.type == farm && params.owner == 0 && params.direction == 3, "params");
    w.SetImprovementType(nullptr, params);
    w.SetImprovementType(&f.p, params);
    f.plot.pillaged = true;
    w.SetImprovementType(&f.p, farm, -1, -1, false);
    check(f.plot.pillaged && directions() && directions()->AsUnsigned() == 8, "same type is a no-op");
    w.SetImprovementType(f.p.location.x, f.p.location.y, plantation, 0, -1, false);
    check(!directions() && f.cities.plots[f.p.index].improvement == plantation, "replacement");
    w.SetImprovementType(&f.p, -1, -1, -1, false);
    check(order == std::vector<Id>{farm, 8, -1, plantation, 8, -1}, "signal and monopoly order");
}

void improvement_counts() {
    Fixture f(hills);
    const auto count = [&](int type, int player, int resource) {
        return f.w.GetNumImprovements(GameCore::ImprovementTypes{type}, GameCore::PlayerTypes{player},
                                      GameCore::ResourceTypes{resource});
    };
    const auto* other = f.map.GetPlot(0);
    auto& tile = f.yields.plots.at(other->index);
    tile.resource = iron;
    f.w.SetImprovementType(&f.p, mine, -1, -1, false);
    f.w.SetImprovementType(other, mine, 0, -1, false);
    f.plot.pillaged = true;
    check(count(mine, -1, -1) == 2 && count(mine, 0, -1) == 1 &&
          count(mine, 1, iron) == 0 && count(mine, -1, iron) == 2 &&
          count(-1, -1, -1) == int(f.map.GetPlotCount()) - 2,
          "plot ownership precedes resource visibility and improvement -1 matches only empty plots");
    check(count(mine, 0, iron) == 0 && count(mine, 0, tobacco) == 0,
          "local reveal does not unlock a hidden strategic resource");
    f.viewer.unlocked[iron] = true;
    check(count(mine, 0, iron) == 1 && f.w.GetNumImprovementsOfType(0, mine) == 0,
          "builder includes pillaged improvements after unlock");
    f.w.SetImprovementType(&f.p, farm, -1, -1, false);
    check(count(mine, 0, iron) == 0 && count(farm, 0, iron) == 1, "replacement immediately visible");
    f.w.SetImprovementType(&f.p, -1, -1, -1, false);
    check(count(-1, 0, iron) == 1 && count(farm, -1, -1) == 0 && f.gameplay.calls == 601,
          "removal and filtered queries consume no gameplay draws");
}

void revealed_improvements() {
    Fixture f;
    auto& w = f.w;
    auto& game = f.game;
    game.allocation = game.lists.ever_alive = {0, 1, 2, 3};
    game.lists.alive = {2, 0, 1};
    GameCore::Map::Player::Visibility::Manager sight{game};
    game.visibility = &sight;
    sight.Initialize(44, 26, true, false);
    const Id index = f.p.index;
    game.local_observer = 1;
    for (Id player : {1, 3}) sight.SetGroupRevealed(Visibility::combined, player, index, true);
    std::vector<std::pair<Hash, Id>> reports;
    w.plot_report = [&](Hash event, PlotCoord location, Id value) {
        check(location == f.p.location, "report location");
        reports.emplace_back(event, value);
    };
    check(w.RestoreVisualState(f.p) && reports.empty(), "bare tile skips updates");
    w.constructed = [&](const Plot&, const GameCore::ImprovementInitializationParameters& params) {
        reports.emplace_back(1, params.type);
    };
    w.destroyed = [&](const Plot&, Id, Id type, bool) { reports.emplace_back(2, type); };
    w.calculate_monopolies = [&] { reports.emplace_back(3, sight.GetRevealedImprovementType(1000, index)); };
    w.SetImprovementType(&f.p, farm, 0, -1, false);
    check(sight.GetRevealedImprovementType(0, index) == farm &&
          sight.GetRevealedImprovementType(1, index) == farm &&
          sight.GetRevealedImprovementType(2, index) == -1 &&
          sight.GetRevealedImprovementType(3, index) == -1, "revealed living players only");
    using Reports = decltype(reports);
    check(reports == Reports{{0xa625c726, 0}, {1, farm}, {0xe5b20b82, 0},
          {0xf391d7b3, 1}, {3, farm}}, "observer sees revealed state after cache write");
    reports.clear();
    game.visibility_disabled = true;
    w.SetImprovementType(&f.p, plantation, 0, -1, false);
    check(sight.GetRevealedImprovementType(1, index) == plantation &&
          reports == Reports{{0xa625c726, 0}, {0xa625c726, -1}, {2, farm},
          {0xa625c726, 0}, {1, plantation}, {3, plantation}}, "muted replacement still updates caches");
    reports.clear();
    game.visibility_disabled = false;
    game.local_observer = 2;
    check(w.RestoreVisualState(f.p) && reports == Reports{{0xe5b20b82, 0}},
          "unrevealed observer skips state message");
    game.local_observer = 1000;
    check(w.RestoreVisualState(f.p) && reports.back() == Reports::value_type{0xf391d7b3, 2},
          "all-seeing observer");
    reports.clear();
    w.SetImprovementType(&f.p, -1, -1, -1, false);
    check(reports == Reports{{0xa625c726, 0}, {0xa625c726, -1}, {2, plantation}, {0xb1a27578, 0}} &&
          sight.GetRevealedImprovementType(1, index) == plantation,
          "destruction reports previous owner after signal without restoring cache");
}

void resources() {
    Fixture f;
    auto& w = f.w;
    auto* p = &f.p;
    GameCore::Player::Resources stock{standard, w.consumption};
    w.players[0].stock = &stock;
    check(w.GetResourceExtractableAt(0, nullptr) == -1 && w.GetResourceExtractableAt(0, p) == -1 &&
          w.GetResourceExtractableAt(1, p, plantation) == -1 &&
          w.GetResourceExtractableAt(0, p, mine, -1) == -1 &&
          w.GetResourceExtractableAt(0, p, mine, 0) == tobacco, "owner, district and compatibility");
    f.plot.improvement = plantation;
    check(w.GetResourceExtractableAt(0, p) == tobacco, "active plantation");
    f.plot.pillaged = true;
    check(w.GetResourceExtractableAt(0, p) == -1 && w.GetResourceExtractableAt(0, p, plantation) == tobacco,
          "hypothetical improvement ignores pillage");
    py::DistrictState district{1, true};
    f.plot.district = &district;
    check(w.GetResourceExtractableAt(0, p, -1) == tobacco, "complete district");
    district.pillaged = true;
    check(w.GetResourceExtractableAt(0, p) == -1, "pillaged district");
    f.tile.resource_count = 0;
    check(w.GetResourceExtractableAt(0, p, plantation) == -1, "empty deposit");
    f.tile.resource_count = 3;
    w.HandleResourceChangeOnTile(0, p, -1, iron);
    w.HandleResourceChangeOnTile(0, p, tobacco, iron);
    w.HandleResourceChangeOnTile(0, p, -1, -1);
    check(!stock.HasResource(iron, ResourceOwnership::Owned) &&
          stock.GetResourceAmount(tobacco, ResourceOwnership::Owned) == 0, "only non-accumulating edges");
    w.OnImprovementConstructed(0, p, GameCore::ImprovementInitializationParameters{plantation, 0, -1, false});
    w.OnImprovementDestroyed(0, p, 1, plantation, true);
    check(stock.GetResourceAmount(tobacco, ResourceOwnership::Owned) == 3, "deposit count, pillaged skip");
    w.OnImprovementDestroyed(0, p, 1, plantation, false);
    check(stock.GetResourceAmount(tobacco, ResourceOwnership::Owned) == 0, "land owner loses deposit");
}

void charges() {
    Fixture f;
    auto& u = f.unit();
    SetBuildCharges(u, -7);
    check(GetBuildCharges(u) == -7, "unclamped setter");
    ChangeBuildCharges(u, 0, f);
    check(GetBuildCharges(u) == 0 && f.events.empty(), "zero delta clamps silently");
    ChangeBuildCharges(u, -1, f);
    check(f.events.size() == 1 && f.events.back().first == 0 && f.events.back().second == 0,
          "nonzero delta reported even at zero");
    SetBuildCharges(u, INT32_MAX);
    ChangeBuildCharges(u, 1, f);
    check(GetBuildCharges(u) == 0 && f.events.back().second == INT32_MAX, "overflow before clamp");
    auto m = f.manager();
    ops::StartData invalid;
    f.handler.Start(m, GameCore::Unit::Operations::Node{f.request(99)}, invalid);
    check(invalid.remove && !invalid.action && f.plot.improvement == -1, "unresolved start");
    for (Id kind = 0; kind < 4; ++kind) {
        Fixture g;
        auto manager = g.manager();
        manager.unit.combat = kind > 0 ? 10 : 0;
        manager.unit.embarked = kind == 2;
        SetBuildCharges(g.unit(), 1);
        g.w.definitions[plantation].units = {{0, kind != 3}, {0, true}};
        ops::StartData data;
        g.handler.Start(manager, GameCore::Unit::Operations::Node{g.request(plantation)}, data);
        const bool consumed = kind == 0 || kind == 2;
        check(data.action && data.remove && (GetBuildCharges(g.unit()) == (kind == 3 ? 1 : 0)) &&
              manager.operations.delayed_death == consumed && manager.operations.location.IsValid() != consumed &&
              manager.unit.CanMove() == consumed, "civilian death, combat exception, embark or free action");
    }
}

void build_reports() {
    Fixture f;
    auto m = f.manager();
    auto& game = f.game;
    game.allocation = game.lists.ever_alive = game.lists.alive = {0, 1};
    GameCore::Map::Player::Visibility::Manager sight{game};
    check(!f.w.GetLocalPlayerVisibility(), "unbound sight");
    game.visibility = &sight;
    sight.Initialize(44, 26, true, false);
    game.local_observer = 1000;
    check(f.w.GetLocalPlayerVisibility() == &sight.GetVisibility(1000), "observer fallback");
    game.processor.local_player = 0;
    check(f.w.GetLocalPlayerVisibility() == &sight.GetVisibility(0), "local player takes precedence");
    sight.effects.team_visibility = [&](const TurnUnit& unit) {
        check(unit.location == f.p.location && unit.type == 0 && &unit.movement == &m.unit,
              "visible report uses live unit");
        return false;
    };
    ops::StartData data;
    const ops::Event observer{ops::EventType(0xb6b48d9c), 0, f.p.location.x, f.p.location.y};
    f.handler.Start(m, GameCore::Unit::Operations::Node{f.request(99)}, data);
    check(data.remove && !data.action && f.events == std::vector<ops::Event>{observer},
          "report before resolution");
    f.events.clear();
    data = {};
    f.w.city_report = [&](Hash event, WorkerCityID key) {
        check(event == 0xe808a01e && key == WorkerCityID{0, capital} && f.reallocations == 1 &&
              f.unit().build_charges == 3, "city report after workers before charges");
        f.events.push_back({ops::EventType(event)});
    };
    f.handler.Start(m, GameCore::Unit::Operations::Node{f.request(plantation)}, data);
    check(f.events == std::vector<ops::Event>{observer,
          {ops::EventType::started, f.handler.hash, plantation},
          {ops::EventType(0x981a9186), 0xe74dc69d}, {ops::EventType(0xe808a01e)},
          {ops::EventType(0xb2176dc4), 0, 2, 3}}, "construction reports in native order");
    game.processor.local_player = 1;
    f.events.clear();
    f.w.ReportBuild(m, f.unit());
    check(f.events.empty(), "unseen builder despite omniscient observer");
}

void plantation_capture() {
    Fixture f;
    std::array<GameCore::Definition::Resource, 52> defs{};
    for (int index : {int(tobacco), 50})
        defs[index] = PlotRows::resource({.class_name = "RESOURCECLASS_LUXURY", .happiness = 4});
    GameCore::Player::Resources stock{standard, f.w.consumption, defs};
    const GameCore::Definition::Building_XP2 palace[]{{.entertainment = 2, .present = true}};
    LuxuryCity cities[]{{capital, 1, {palace}}, {second, 1}};
    stock.Stock()[50].amounts[0] = 1;
    auto& state = f.w.players[0];
    state.stock = &stock;
    state.effects.allocate_luxuries = [&] { stock.AllocateLuxuries(cities, standard); };
    state.effects.allocate_luxuries();
    auto compare = [&](Id amount) {
        check(stock.GetResourceAmount(tobacco, ResourceOwnership::Owned) == amount, "Tobacco amount");
        for (auto& city : cities) {
            const auto n = stock.GetLuxuries(city.id);
            city.sources.amenities.assigned_luxuries = n;
            check(n == 1 + amount && GameCore::City::Growth::GetAmenities(city.sources, standard) ==
                  n + (city.id == capital ? 2 : 0), "Plantation city amenities");
        }
    };
    compare(0);
    auto m = f.manager();
    const auto request = f.request(plantation);
    check(m.Execute(request) == ops::Result::rejected_removed && m.operations.queue.empty() &&
          f.plot.improvement == -1 && f.unit().build_charges == 3 && m.unit.remaining_q8 == 512 &&
          f.reallocations == 0, "missing Irrigation rejection");
    compare(0);
    f.roster().techs.acquired[irrigation] = true;
    check(m.Execute(request) == ops::Result::started && m.operations.queue.empty(), "plantation message");
    check(f.plot.improvement == plantation && f.unit().build_charges == 2 && !m.unit.CanMove() &&
          !m.operations.delayed_death && f.reallocations == 1 && !f.moves.empty(), "Builder after placement");
    check(f.yields.GetPlotYield(f.p, 2, 0, false) == 2 &&
          f.cities.players[0].cities.at(capital).citizens.GetPlotIndexWorkers(1) == 1, "worked gold");
    compare(1);
    stock.DoTurnActivate({}, state.effects);
    compare(1);
    check(f.gameplay.calls == 601 && f.gameplay.seed == 3017048674u &&
          f.map_rng.calls == 0 && f.map_rng.seed == 222, "no random draws on rejection or construction");
}

void mine_capture() {
    Fixture f{hills};
    auto& w = f.w;
    GameCore::Player::Resources stock{standard, w.consumption};
    w.players[0].stock = &stock;
    auto& player = f.roster().techs;
    auto m = f.manager();
    auto request = f.request(mine);
    check(!m.CanStart(request), "Mining required");
    player.acquired[mining] = true;
    check(m.CanStart(request) && w.StockpilePlot(0, f.p).visible_resource == -1,
          "unrevealed Iron still permits terrain Mine");
    player.acquired[bronze] = true;
    Preview preview;
    check(f.handler.CanStart(m, request, f.p.location, false, &preview) && preview.extraction == 2,
          "improved extraction preview");
    check(preview.resource == iron, "extraction preview identifies resource");
    Preview hashed;
    check(f.handler.CanStart(m, f.request(Id(f.defs.improvements[mine].hash)), f.p.location, false, &hashed) &&
          !hashed.extraction && hashed.yields.empty(), "preview uses raw key while placement resolves hash");
    w.boosts = {{0x15, mine, 1, -1, true, wheel}, {0xb, mine, 0, iron, false, iron_working},
                {0x15, mine, 3}, {0xb, mine, 0, tobacco}};
    std::vector<Id> awards;
    w.trigger_boost = [&](Id owner, const Boost& boost) {
        check(owner == 0 && f.plot.improvement == mine, "signal after placement");
        awards.push_back(boost.technology);
        player.TriggerBoost(f.techs, boost.technology);
    };
    w.OnImprovementConstructed(f.p, mine, w.boosts[0]);
    check(awards.empty() && !player.boost_triggered[wheel] && !player.boost_triggered[iron_working],
          "no pre-construction count");
    check(m.Execute(request) == ops::Result::started && f.unit().build_charges == 2, "build Mine");
    check(awards == std::vector<Id>{wheel, iron_working} && player.progress_q8[wheel] == 7936 &&
          player.progress_q8[iron_working] == 14336 && player.boost_triggered[wheel] &&
          player.boost_triggered[iron_working], "Iron Mine boost checkpoints");
    check(stock.GetResourceAmount(iron, ResourceOwnership::Owned) == 0 &&
          stock.GetResourceAccumulationPerTurn(iron) == 0, "no immediate accumulation");
    const ResourcePlot purchased[]{w.StockpilePlot(0, f.p)};
    const ResourceCity cities[]{{purchased}};
    stock.DoTurnActivate(cities);
    check(stock.GetResourceAmount(iron, ResourceOwnership::Owned) == 2 &&
          stock.GetResourceAccumulationPerTurn(iron) == 512, "following activation");
    check(w.GetNumImprovementsOfType(0, mine) == 1 && f.yields.GetPlotYield(f.p, 1, 0, false) == 1,
          "Mine production and count");
    f.plot.pillaged = true;
    check(w.GetNumImprovementsOfType(0, mine) == 0, "pillaged improvement excluded");
    f.plot.pillaged = false;
    (*f.viewer.revealed)[f.p.index] = 0xffff;
    w.OnImprovementConstructed(f.p, mine, w.boosts[0]);
    w.OnImprovementConstructed(f.p, mine, w.boosts[1]);
    check(awards.size() == 2 && f.gameplay.calls == 601, "boost uses revealed layer without RNG");
}

void bomb_records() {
    CultureBombRecord a;
    check(a.center == PlotCoord::Default(), "default invalid center");
    a.center = {13, 9};
    a.previous = 17;
    CultureBombRecord b(a);
    CultureBombRecord c(std::move(a));
    check(b.center == c.center && c.center == a.center && c.previous == 17 && a.SamePlayer(b),
          "copy and move retain recipient and position");
    b.center = {1, 2};
    check(c.SamePlayer(b), "recipient predicate ignores center");
    b.previous = -1;
    check(!c.SamePlayer(b), "unowned recipient is a separate group");
}

void bomb_moves() {
    using Row = CultureBombRecord;
    Row rows[3];
    for (auto move : {Row::MoveBackward, Row::MoveBackwardGeneric,
                      Row::MoveBackwardChooser, Row::MoveBackwardImpl}) {
        rows[0].previous = 7;
        rows[0].center = {1, 2};
        rows[1].previous = -1;
        rows[1].center = {3, 4};
        check(move(rows, rows, rows + 3) == rows + 3 &&
              move(rows, rows + 2, rows + 3) == rows + 1 &&
              rows[1].previous == 7 && rows[1].center == PlotCoord{1, 2} &&
              rows[2].previous == -1 && rows[2].center == PlotCoord{3, 4},
              "move backward retains overlapping records and returns first destination");
    }
    std::allocator<Row> storage;
    auto* out = storage.allocate(2);
    const bool moved = Row::UninitializedMove(rows, rows, out) == out &&
                       Row::UninitializedMove(rows + 1, rows + 3, out) == out + 2 &&
                       out[0].previous == 7 && out[1].previous == -1 &&
                       out[1].center == rows[2].center && rows[2].center == PlotCoord{3, 4};
    std::destroy_n(out, 2);
    storage.deallocate(out, 2);
    check(moved, "uninitialized move constructs in order and returns destination end");
}

void culture_bombs() {
    Fixture f;
    auto& city = f.cities.players[0].cities.at(capital);
    city.identity.location = city.view.location = f.p.location;
    city.faith.Initialize(city.view);
    city.faith.majority = 1;
    f.grants.State(1);
    f.yields.players.slots[1] = {1, &f.viewer};
    auto& prior = f.cities.players[1].cities.try_emplace(
        second, WorkerCityID{1, second}, f.grants.players.at(1).religion).first->second;
    prior.city.ChangePopulation(1);
    prior.citizens.plots.resize(2);
    prior.view.location = {21, 8};
    prior.faith.Initialize(prior.view);
    prior.faith.entries = {{GameCore::ReligionTypes(-1), 1, GameCore::FixedPoint::FromRaw(256), false}};
    f.religions.religions.Edit().push_back({1, 0, f.p.location});
    GameCore::City::Religion* cities[] = {&city.faith, &prior.faith};
    f.religions.ever_alive_cities = cities;
    const auto target = [&](Id d) { return f.map.GetAdjacentPlot(f.p.location, d); };
    for (Id d : {1, 2, 3, 4, 5}) {
        auto& tile = f.cities.plots[target(d)->index];
        tile.purchased = prior.key;
        tile.owner = f.adjacent(d).owner = 1;
        f.adjacent(d).city_id = second;
        f.adjacent(d).terrain = 0;
    }
    f.w.SetImprovementType(target(2), farm, 1, -1, false);
    f.w.tiles[target(3)->index].national_park = true;
    py::DistrictState district{1, true};
    f.adjacent(4).district = &district;
    f.adjacent(5).district = &district;
    f.adjacent(5).wonder = 3;
    CultureBomb bomb{f.w, 0};
    f.roster().culture.SetCultureBombConvertsCity(true);
    std::vector<Id> acquired, notified;
    Id count = 0;
    bomb.change_tiles_bombed = [&](Id owner, Id previous, Id change) {
        check(owner == 0 && previous == 1 && change == 1, "culture bomb diplomacy");
        ++count;
    };
    bomb.acquired = [&](Id owner, PlotCoord location, PlotCoord center, Id wonder, Id improvement,
                        Id previous) {
        const Id index = f.map.GetPlotIndex(location);
        check(owner == 0 && previous == 1 && center == f.p.location &&
              f.yields.plots[index].owner == owner && count == Id(acquired.size()) + 1 &&
              wonder == (index == target(5)->index ? 3 : -1) &&
              improvement == (index == target(2)->index ? farm : -1) &&
              prior.faith.GetMajorityReligion() == 1, "annexation and conversion precede signal");
        acquired.push_back(index);
    };
    bomb.notify = [&](Hash event, Id previous, PlotCoord center, Id owner) {
        check(event == 0x67fc6cfc && center == f.p.location && owner == 0,
              "culture bomb notification");
        notified.push_back(previous);
    };
    bomb.remove_wonder = [&](GameCore::City::Instance& old, Id building) {
        check(&old == &prior && building == 3 && f.adjacent(5).owner == 1, "cancel unfinished wonder");
        f.adjacent(5).wonder = -1;
        f.adjacent(5).district = nullptr;
    };
    bomb.DoCultureBombAt(PlotCoord::Default(), true);
    bomb.DoCultureBombAt(target(0)->location, true);
    check(!bomb.AcquireCultureBombTile(city, PlotCoord::Default(), f.p.location) && !f.reallocations,
          "missing target and cityless center");
    bomb.DoCultureBombAt(f.p.location, true);
    check(notified.empty() && !f.reallocations, "buy distance from city center");
    bomb.max_buy_range = 1;
    bomb.DoCultureBombAt(f.p.location, false);
    check(notified == std::vector<Id>{-1} && acquired.empty() && f.adjacent(0).owner == 0,
          "unowned annexation skips diplomacy but requests notification");
    bomb.BindImprovements();
    Test::GrantAmountFixture live{f};
    Test::DefinitionContext catalog{f.game};
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    Test::AddGrowthDefinition(GameCore::Definitions::GetImprovementDefinitions(), plantation,
                              &GameCore::Definition::Improvement::SetImprovementType, "PLANTATION");
    auto trigger = Test::CreateAmount<GameEffects::Effects::AddCultureBombTrigger>(live, "PLANTATION", "ImprovementType");
    check(trigger->Apply(live.recipient, 0), "builder effect");
    auto m = f.manager();
    ops::StartData data;
    f.handler.Start(m, GameCore::Unit::Operations::Node{f.request(plantation)}, data);
    check(data.action && acquired == std::vector<Id>{target(1)->index, target(2)->index, target(5)->index} &&
          notified == std::vector<Id>{-1, 1} && f.adjacent(2).improvement == farm &&
          f.cities.plots[target(2)->index].improvement_owner == 0 && f.adjacent(3).owner == 1 &&
          f.adjacent(4).owner == 1, "ordered acquisition, improvement restoration and grouped notices");
    check(!bomb.AcquireCultureBombTile(city, target(4)->location, f.p.location), "complete district");
    district.complete = false;
    bool removed = false;
    bomb.remove_district = [&](GameCore::City::Instance& old, Id type) {
        check(&old == &prior && type == 1, "unfinished district");
        f.adjacent(4).district = nullptr;
        removed = true;
    };
    bomb.dequeue_district = [&](GameCore::City::Instance& old, Id type) {
        check(removed && &old == &prior && type == 1, "district removed before dequeue");
    };
    check(bomb.AcquireCultureBombTile(city, target(4)->location, f.p.location) && count == 4 &&
          f.adjacent(4).owner == 0 && f.gameplay.calls == 601, "direct district acquisition");
}

void construction_bombs() {
    Fixture f;
    auto& city = f.cities.players[0].cities.at(capital);
    city.identity.location = f.p.location;
    auto& prior = f.cities.players[1].cities.try_emplace(
        second, WorkerCityID{1, second}, f.grants.State(1).religion).first->second;
    prior.city.ChangePopulation(1);
    prior.identity.location = {20, 8};
    prior.citizens.plots.resize(2);
    prior.buildings.entries.resize(1);
    f.yields.players.slots[1] = {1, &f.viewer};
    f.yields.cities.push_back({prior.key, f.map.GetPlotIndex(prior.identity.location), &prior.buildings});
    const auto target = [&](Id d) { return f.map.GetAdjacentPlot(f.p.location, d); };
    for (Id d : {0, 1, 3, 4, 5}) {
        const auto key = d < 2 ? prior.key : city.key;
        auto& tile = f.cities.plots[target(d)->index];
        tile.purchased = key;
        tile.owner = f.adjacent(d).owner = key.owner;
        f.adjacent(d).city_id = key.id;
        f.adjacent(d).terrain = 0;
    }
    // The rival has a district under construction and a completed wonder
    // district with an unfinished building on it.
    f.defs.districts.push_back({0x62f1b509});
    std::array<ZoningDefinition,3> rows{};
    rows[0].city_center = true;
    rows[2].internal = true;
    GameCore::Player::Districts attacker{rows, {1,1,1}}, rival{rows, {1,1,1}};
    GameCore::City::Districts fresh{attacker, f.yields, {}}, old{rival, f.yields, {}};
    Wonders::World terrain{f.w};
    DistrictConstruction::World sites{terrain, rows};
    DistrictConstruction::Construction first{sites, city}, other{sites, prior};
    first.Bind(fresh);
    other.Bind(old);
    for (auto* q : {&prior.queue, &city.queue}) {
        q->zoning_plots.assign(3, -1);
        q->districts_q8.assign(3, 0);
    }
    check(other.Create(target(0)->location, 1, false, false) &&
          other.Create(target(1)->location, 2, true, false), "rival construction");
    f.adjacent(1).wonder = 0;
    auto& q = prior.queue;
    q.entries = {{{ProductionKind::district,1}}, {{ProductionKind::building,0}}};
    q.districts_q8[1] = 7;
    q.SetZoningPlot(1, target(0)->index);
    q.buildings_q8 = {29};
    q.construction_plots.resize(1);
    q.SetConstructionPlot(0, target(1)->index);
    BuildingWork work;
    BuildingCompletion complete{.buildings = prior.buildings, .game_era = 1, .work = &work};
    BuildingDefinition wonder{.completion = &complete};
    Wonders::Construction wonders{terrain, prior};
    BuildingProduction previous{{&wonder, 1}};
    previous.wonders = &wonders;
    q.effects.buildings = &previous;

    GameCore::Game::DiplomaticRelations table{2};
    GameCore::Player::Diplomacy state;
    state.player = 0;
    table.players[0] = &state;
    Id turn = 9;
    Requirements::RelationQueries relations{table, turn, {}, {}};
    f.game.players[0].id = 0;
    f.game.players[1].id = 1;
    Requirements::PlayerView views[]{{f.game.players[0]}, {f.game.players[1]}};
    Requirements::PlayerSignals signals;
    GameEffects::Requirements::CultureBombed requirement({signals,
        [](const Requirements::Object& object) { return object->GetInstanceId(); },
        [&](Id player) { return &views[player]; }}, relations);
    check(requirement.Initialize({std::make_shared<GameEffects::SimpleRequirementDefinition>(),
          std::make_shared<Requirements::ModifierObject>(1), std::make_shared<Requirements::ModifierObject>(0)}) &&
          !requirement.IsMet(), "live requirement starts false");
    CultureBomb bomb{f.w, 1, nullptr, &relations};
    std::vector<Id> history;
    const auto release = relations.culture_bombed.Subscribe(
        [&](Id owner, PlotCoord tile, PlotCoord center, Id building, Id improvement, Id victim) {
            const auto n = static_cast<Id>(history.size());
            check(owner == 0 && victim == 1 && building == n - 1 && improvement == -1 &&
                  tile == target(n)->location && center == f.p.location &&
                  state.GetNumTilesCultureBombed(1) == n + 1 && requirement.IsMet() && !f.adjacent(n).district &&
                  f.cities.plots.at(target(n)->index).purchased == city.key &&
                  q.GetSize() == static_cast<Hash>(1 - n), "destruction, queue removal, annexation and counter precede signal");
            history.push_back(building);
        });
    std::vector<Id> notified;
    bomb.notify = [&](Hash, Id recipient, PlotCoord, Id) { notified.push_back(recipient); };
    BuildingDefinition ordinary;
    BuildingProduction buildings{{&ordinary, 1}};
    bomb.BindConstruction(city, buildings);
    bomb.BindConstruction(city, fresh);
    auto& culture = f.roster().culture;
    buildings.OnConstructionComplete(city.queue, 0, f.p.index, false);
    check(!f.reallocations, "no building trigger");
    culture.AddBuildingCultureBombTrigger(0, false);
    buildings.OnConstructionComplete(city.queue, 0, f.p.index, false);
    check(notified == std::vector<Id>{-1} && history.empty() && f.adjacent(2).owner == 0 &&
          !state.GetNumTilesCultureBombed(1), "building acquires unowned plot without rival events");
    Test::GrantAmountFixture live{f};
    Test::DefinitionContext catalog{f.game};
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    Test::AddGrowthDefinition(GameCore::Definitions::GetDistrictDefinitions(), 1,
                              &GameCore::Definition::District::SetDistrictType, "SPECIALTY");
    auto effect = Test::CreateAmount<GameEffects::Effects::AllDistrictsCultureBomb>(live, nullptr);
    prior.buildings.SetBuildingLocation(0, target(1)->index);
    check(!bomb.AcquireCultureBombTile(city, target(1)->location, f.p.location) &&
          f.adjacent(1).owner == 1 && history.empty() && q.GetSize() == 2, "completed wonder is protected");
    prior.buildings.SetBuildingLocation(0, -1);
    check(effect->Apply(live.recipient, 0) && city.queue.PostCreateDistrict(1, f.p.index, true),
          "district completion uses the live trigger list");
    check(history == std::vector<Id>{-1, 0} && notified == std::vector<Id>{-1, 1} &&
          !q.Front() && !q.districts_q8[1] && !q.buildings_q8[0] && !rival.GetCount() &&
          prior.districts.GetList().empty() && f.adjacent(1).wonder == -1 &&
          city.turn.culture.plots_acquired == 3 && prior.turn.culture.plots_acquired == -2 &&
          f.gameplay.calls == 601, "two construction sites captured, one grouped notice and no draw");
    release();
}

void effects() {
    Fixture f;
    auto m = f.manager();
    auto& player = f.roster().culture;
    bool capture = true;
    player.AddImprovementCultureBombTrigger(mine, true);
    player.AddImprovementCultureBombTrigger(plantation, false);
    check(!player.IsImprovementCultureBombTrigger(farm, &capture) && capture &&
          player.IsImprovementCultureBombTrigger(plantation, nullptr) &&
          player.IsImprovementCultureBombTrigger(plantation, &capture) && !capture, "trigger presence and output");
    player.AddImprovementCultureBombTrigger(plantation, true);
    player.AddImprovementCultureBombTrigger(plantation, false);
    check(player.IsImprovementCultureBombTrigger(plantation, &capture) && capture, "any capture trigger wins");
    std::vector<Id> trace;
    f.w.constructed = [&](const Plot&, const GameCore::ImprovementInitializationParameters&) { trace.push_back(1); };
    f.w.calculate_monopolies = [&] { trace.push_back(2); };
    f.w.culture_bomb = [&](PlotCoord p, bool flag) {
        check(flag && p == f.p.location && f.events.empty(), "bomb before started");
        trace.push_back(3);
    };
    f.w.definitions[plantation].fortification = 2;
    ops::StartData data;
    f.handler.Start(m, GameCore::Unit::Operations::Node{f.request(plantation)}, data);
    check(trace == std::vector<Id>{1, 2, 3} && m.operations.fortify_turns == 2 &&
          f.events.size() == 3 && f.events[0] == ops::Event{ops::EventType::started, f.handler.hash, plantation}
          && static_cast<Hash>(f.events[1].type) == 0xf90fc0eb &&
          static_cast<Hash>(f.events[2].type) == 0xb2176dc4 &&
          f.events[2].first == 2 && f.events[2].second == 3, "fortification and charge order");
}

} // namespace

int main() {
    try {
        base_improvement();
        district_operation();
        requests();
        previews();
        business();
        eligibility();
        placement_rows();
        placement_visitors();
        visibility_changes();
        adjacency();
        placement();
        improvement_counts();
        revealed_improvements();
        resources();
        charges();
        build_reports();
        plantation_capture();
        mine_capture();
        construction_bombs();
        bomb_moves();
        bomb_records();
        culture_bombs();
        effects();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x223d5a0 Improvement_XP2::Improvement_XP2
// XP2 test 0x227d9d0 Improvement_XP2::~Improvement_XP2
// XP2 test 0x227da00 Improvement_XP2::~Improvement_XP2

// XP2 test 0x28bcf70 ImprovementInitializationParameters::ImprovementInitializationParameters

// XP2 test 0x2a3d100 Builder::RestoreVisualState
