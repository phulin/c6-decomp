#include "c6/builder.hpp"
#include "c6/luxury.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {

using namespace c6;
using namespace c6::builder;
namespace init = c6::initialization;
namespace ops = c6::skip_turn;
namespace py = c6::plot_yield;

constexpr Id mine = 0, plantation = 1, farm = 2, tobacco = 30, iron = 43;
constexpr Id mining = 0, irrigation = 1, bronze = 2, wheel = 3, iron_working = 4;
constexpr Hash actor = 262146, capital = 65536, second = 131073;
constexpr Economic standard{100};
constexpr PlotCoord tobacco_site{17, 8}, hills{19, 7};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects,
                 movement::Reporter, ops::Effects {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_rng;
    Map map{44, 26, true, false};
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
    World w{cities, yields};
    BuildImprovement handler{w};
    ops::Context context{0, actor, 0, -1, 5, 17, 8, true, true, true, false, false, true, true, 1, 1};
    ops::PathCache cache;
    std::vector<ops::Event> events;
    std::vector<movement::Event> moves;
    std::array<WorkerPlot, 2> worker_plots{};
    std::array<WorkerYield, 3> worker_yields{{{0}, {1}, {2}}};
    Id reallocations = 0;
    const Plot& p;
    py::Plot& plot;
    Tile& tile;

    explicit Fixture(PlotCoord location = tobacco_site)
        : p(*map.GetPlot(location)), plot(yields.plots.at(p.index)), tile(w.tiles.at(p.index)) {
        config.slots[0] = init::Slot{3, 1, 2, init::major};
        game.grants = &grants;
        techs.definitions = {{25}, {50}, {80}, {80, 0}, {120, 1}};
        techs.eras = {{0}, {1}};
        techs.current_era = 0;
        techs.nodes = {{0}, {1}, {2}, {3}, {4}};
        techs.boosts = {{wheel, 40}, {iron_working, 40}};
        culture.definitions.resize(1);
        culture.nodes = {{0}};
        grants.types.resize(2);
        grants.types[0].hash = init::MakeHash("UNIT_BUILDER");
        grants.types[0].base_moves = 2;
        grants.types[0].build_charges = 3;
        grants.types[1].hash = 0x10002;
        auto& state = grants.State(0);
        state.units.emplace(actor, StartingUnit{0, 0, actor});
        state.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = location;
        grants.occupants.AddUnit({0, actor}, location, 0, map);
        grants.layer_zero_counts[p.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        cities.players[0].cities.try_emplace(capital, WorkerCityID{0, capital}, state.religion);
        auto& city = cities.players[0].cities.at(capital);
        city.city.ChangePopulation(1);
        city.citizens.plots.resize(2);
        worker_plots[0].location = {18, 8};
        worker_plots[1].location = location;
        cities.workers = [&](found_city::Record& record) {
            ++reallocations;
            worker_plots[1].improvement = plot.improvement;
            worker_plots[1].improvement_owner = cities.plots[p.index].improvement_owner;
            WorkerInputs inputs{record.key, worker_plots, worker_yields};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.get_yield = py::WorkerQuery{yields, worker_plots};
            return inputs;
        };
        context.handlers[9] = &handler;
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return false; };
        defs.terrains = {{100}, {101}, {102, true}};
        defs.features = {{200}, {201, true}};
        defs.districts = {{py::city_center}, {301}};
        defs.yields = {{py::food}, {py::production}, {py::gold}};
        defs.improvements = {{init::MakeHash("IMPROVEMENT_MINE"), {{1, 1}}},
            {init::MakeHash("IMPROVEMENT_PLANTATION"), {{0, 0}, {2, 2}}},
            {init::MakeHash("IMPROVEMENT_FARM"), {{0, 1}}}};
        defs.resources.resize(52);
        defs.resources[iron] = {0x4001, 0x5001, "strategic", bronze};
        defs.resources[tobacco] = {0x4002, 0xa9f06a65, "luxury"};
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
        w.consumption[iron] = ResourceConsumption{true, 0, 2, 50};
        w.players[0] = {};
        gameplay.Initialize(3017048674u);
        gameplay.calls = 601;
        map_rng.Initialize(222);
        events.clear();
        moves.clear();
    }

    init::GrantPlayer& roster() { return grants.players.at(0); }
    StartingUnit& unit() { return roster().units.at(actor); }
    ops::Manager manager() {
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
    void Send(Id, Hash, ops::Event event) override { events.push_back(event); }
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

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
    f.w.city_build_ai = [](const Plot&, const StartingUnit&, bool test) { return test ? farm : -1; };
    check(h.GetBestValidImprovement(f.p, f.unit(), 0) == farm, "AI preference");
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
    f.w.can_work_fallout = [&](Id owner, Id plot) { return owner != 0 || plot != f.p.index; };
    check(!m.CanStart(request, {}, true), "fallout before preview");
    f.tile.fallout = false;
    f.w.drought_improvements[3] = {plantation};
    f.yields.climate.droughts.push_back(py::Drought{3, true, {f.p.index}});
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
    f.w.used_great_person_charges = [](const StartingUnit&) { return true; };
    check(!m.CanStart(request), "spent Great Person actions");
    f.w.used_great_person_charges = {};
    m.unit.remaining_q8 = 0;
    check(!m.CanStart(request, {}, true), "exhausted unit");
    m.unit.remaining_q8 = 512;
    SetBuildCharges(f.unit(), 0);
    check(!m.CanStart(request, {}, true), "zero charges");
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
    w.players[0].improved.push_back(f.map.GetAdjacentPlot(f.p.location, 3)->index);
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
    state.AddImprovement(-1);
    state.AddImprovement(9);
    state.AddImprovement(9);
    state.AddImprovement(42);
    check(state.improved == std::vector<Id>{9, 42}, "distinct ordered improvement plots");
    state.improved.push_back(9);
    state.RemoveImprovement(9);
    check(state.improved == std::vector<Id>{42}, "erase every match");
    state.RemoveImprovement(42);
    auto& area = w.areas.at(0);
    area.ChangeImprovementCount(-1, 1);
    area.ChangeImprovementCount(1, INT32_MAX);
    area.ChangeImprovementCount(1, 1);
    check(area.counts[1] == INT32_MIN, "area count wraps");
    area.counts[1] = 0;
    f.tile.SetDirection(0, true);
    f.tile.SetDirection(2, false);
    f.tile.SetDirection(-1, false);
    check(f.tile.directions == 5, "direction union");
    f.tile.SetDirection(-1, true);
    check(!f.tile.directions, "clear directions");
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
    check(changes.size() == 14 && changes[7] == -f.p.index && state.improved.empty() &&
          f.cities.plots[f.p.index].improvement_owner == -1, "invalid replacement clears sight and owner");
    std::vector<Id> order;
    w.constructed = [&](const Plot& p, const Parameters& params) {
        check(f.plot.improvement == params.type && state.improved == std::vector<Id>{p.index} &&
              area.counts[params.type] == 1, "constructed state visible");
        order.push_back(params.type);
    };
    w.destroyed = [&](const Plot&, Id owner, Id type, bool pillaged) {
        check(owner == 0 && f.plot.improvement == -1 && !f.plot.pillaged &&
              pillaged == (type == farm) && state.improved.empty() && area.counts[type] == 0,
              "removed state before replacement");
        order.push_back(-1);
    };
    w.calculate_monopolies = [&] { order.push_back(8); };
    Parameters params{farm, 0, 3, true};
    check(params.flag && params.type == farm && params.owner == 0 && params.direction == 3, "params");
    w.SetImprovementType(nullptr, params);
    w.SetImprovementType(&f.p, params);
    f.plot.pillaged = true;
    w.SetImprovementType(&f.p, farm, -1, -1, false);
    check(f.plot.pillaged && f.tile.directions == 8, "same type is a no-op");
    w.SetImprovementType(f.p.location.x, f.p.location.y, plantation, 0, -1, false);
    check(!f.tile.directions && f.cities.plots[f.p.index].improvement == plantation, "replacement");
    w.SetImprovementType(&f.p, -1, -1, -1, false);
    check(order == std::vector<Id>{farm, 8, -1, plantation, 8, -1}, "signal and monopoly order");
}

void resources() {
    Fixture f;
    auto& w = f.w;
    auto* p = &f.p;
    PlayerResources stock{standard, w.consumption};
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
    w.OnImprovementConstructed(0, p, Parameters{plantation, 0, -1, false});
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
    f.handler.Start(m, ops::Node{f.request(99)}, invalid);
    check(invalid.remove && !invalid.action && f.plot.improvement == -1, "unresolved start");
    for (Id kind = 0; kind < 4; ++kind) {
        Fixture g;
        auto manager = g.manager();
        manager.unit.combat = kind > 0 ? 10 : 0;
        manager.unit.embarked = kind == 2;
        SetBuildCharges(g.unit(), 1);
        g.w.definitions[plantation].units = {{0, kind != 3}, {0, true}};
        ops::StartData data;
        g.handler.Start(manager, ops::Node{g.request(plantation)}, data);
        const bool consumed = kind == 0 || kind == 2;
        check(data.action && data.remove && (GetBuildCharges(g.unit()) == (kind == 3 ? 1 : 0)) &&
              manager.operations.delayed_death == consumed && manager.operations.location.IsValid() != consumed &&
              manager.unit.CanMove() == consumed, "civilian death, combat exception, embark or free action");
    }
}

void plantation_capture() {
    Fixture f;
    std::array<ResourceDefinition, 52> defs{};
    defs[tobacco] = defs[50] = {ResourceClass::Luxury, 4};
    PlayerResources stock{standard, f.w.consumption, defs};
    const GrowthBuilding palace[]{{.entertainment = 2, .present = true}};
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
            check(n == 1 + amount && CityGrowth::GetAmenities(city.sources, standard) ==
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
    PlayerResources stock{standard, w.consumption};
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

void effects() {
    Fixture f;
    auto m = f.manager();
    f.w.players[0].culture_bombs[plantation] = true;
    std::vector<Id> trace;
    f.w.constructed = [&](const Plot&, const Parameters&) { trace.push_back(1); };
    f.w.calculate_monopolies = [&] { trace.push_back(2); };
    f.w.culture_bomb = [&](PlotCoord p, bool flag) {
        check(flag && p == f.p.location && f.events.empty(), "bomb before started");
        trace.push_back(3);
    };
    f.w.definitions[plantation].fortification = 2;
    ops::StartData data;
    f.handler.Start(m, ops::Node{f.request(plantation)}, data);
    check(trace == std::vector<Id>{1, 2, 3} && m.operations.fortify_turns == 2 &&
          f.events.size() == 3 && f.events[0] == ops::Event{ops::EventType::started, f.handler.hash, plantation}
          && static_cast<Hash>(f.events[1].type) == 0xf90fc0eb &&
          static_cast<Hash>(f.events[2].type) == 0xb2176dc4 &&
          f.events[2].first == 2 && f.events[2].second == 3, "fortification and charge order");
}

} // namespace

int main() {
    try {
        requests();
        eligibility();
        adjacency();
        placement();
        resources();
        charges();
        plantation_capture();
        mine_capture();
        effects();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
