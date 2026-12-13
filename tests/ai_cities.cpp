#include "c6/ai_cities.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::ai_cities;
namespace init = c6::initialization;
namespace py = c6::plot_yield;
using Hash = init::Hash;
using Kind = ProductionKind;
constexpr PlotCoord center{12, 8};
constexpr Id first = 65536;
constexpr Int gold = 256;
constexpr ProductionItem unit{Kind::unit, 0}, building{Kind::building, 0}, project{Kind::project, 0};

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects, movement::Reporter {
    init::Configuration config;
    Processor turns;
    Random gameplay, map_random;
    Map map{44, 26, true, false};
    init::Initializer game{config, turns, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    city_transfer::World world{cities};
    city_transfer::Player player{world, 0};
    city_transfer::Roster roster{player};
    AIControl control;
    CityManager manager{roster};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules rules{map, defs};
    py::Player plot_player{};
    WorkerYield focus[2]{{0}, {1}};
    WorkerPlot workers[3]{{center}, {{13, 8}}, {{11, 8}}};
    Record& record = add(first, center);
    CityBuildQueue& queue = record.queue;
    py::CityState local{record.key, map.GetPlotIndex(center), &record.buildings};
    CityYields rates{record.city, record.citizens, queue, rules, local};
    TrainingDefinition unit_defs[5]{};
    PlayerUnitProduction costs{};
    UnitTraining training{unit_defs, costs, &record.city};
    BuildingWork work{};
    BuildingCompletion completion{record.buildings, 0};
    BuildingDefinition building_defs[3]{};
    BuildingProduction buildings{building_defs};
    ProjectDefinition project_defs[2]{};
    ProjectStats stats{};
    ProjectProduction projects{project_defs, stats};
    ZoningDefinition zones[2]{};
    PlayerDistrictProduction zone_player{zones, {30, 40}};
    DistrictProduction zoning{zone_player, rules, {}};
    religion::FaithInputs faith_inputs{faith};
    CityPurchase purchase{queue, first, roster.grants.treasury, roster.grants.religion, faith_inputs, *this};
    CityEvaluationJob::Evaluators evaluations{};
    std::vector<Step> steps{};
    std::vector<Int> purchased{};

    Record& add(Id id, PlotCoord location) {
        game.players[0].city_order.push_back(id);
        auto& city = cities.players[0].cities.try_emplace(id, WorkerCityID{0, id}, roster.grants.religion).first->second;
        city.identity.location = location;
        city.city.population = 1;
        city.founded = 3;
        return city;
    }

    Fixture() {
        config.slots[0].level = init::major;
        turns.players[0].active = turns.players[0].major = true;
        cities.plots.resize(map.GetPlotCount());
        cities.workers = [&](Record& city) {
            WorkerInputs inputs{city.key, workers, focus};
            inputs.food_surplus_q8 = [] { return 0; };
            inputs.get_yield = [](Int i, Int y, Int) { return i == 1 ? (y ? 0 : 2) : (y ? 4 : 0); };
            return inputs;
        };
        record.citizens.plots.resize(3);
        record.growth.food.other_base_q8 = 768;
        defs.yields = {{py::food}, {py::production}, {py::gold}, {py::science}, {py::culture}, {py::faith}};
        rules.players.slots[0] = {0, &plot_player};
        defs.terrains = {{111}};
        defs.terrain_changes = {{111, {py::production, 2}}};
        for (auto& plot : rules.plots) plot.terrain = 0;
        rates.buildings.resize(3);
        rates.effects[0].change = 4;
        rates.effects[1].change = 4;
        rates.effects[1].modifier_percent = 25;
        costs.entries.resize(5);
        for (auto& cost : costs.entries) cost.cost = 30;
        for (auto& row : unit_defs) {
            row.domain = 1;
            row.combat = 2;
            row.stackable = true;
        }
        training.create_unit = [&](Int index, Int) { purchased.push_back(index); return 7u; };
        queue.effects.units = &training;
        queue.unit_modifiers.resize(5);
        queue.units_q8.resize(5);
        purchase.center = local.center;
        purchase.treasury.SetGoldBalance(600 * gold);
        record.buildings.entries.resize(3);
        work.center = local.center;
        completion.work = &work;
        for (auto& row : building_defs) row.completion = &completion;
        queue.buildings_q8.resize(3);
        queue.construction_plots.assign(3, -1);
        queue.effects.buildings = &buildings;
        queue.projects_q8.resize(2);
        stats.counts.resize(2);
        queue.effects.projects = &projects;
        queue.effects.districts = &zoning;
        manager.buildings.resize(3);
        manager.units.resize(5);
        for (auto& row : manager.units) row.promotion_class = true;
        manager.configure = [&](CityBuild& build) {
            build.focus = focus;
            build.yields = &rates;
            build.purchase = &purchase;
            build.evaluation.plots = &evaluations;
        };
        manager.calculate_threat = [](CityBuild&) { return -1; };
        manager.run = [&](Step step, CityBuild&) { steps.push_back(step); };
        manager.Initialize(control);
    }

    CityBuild& ai() { return manager.state(first); }

    void Run(init::Step, Int, Int) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Int EngineLocalPlayer() const override { return -1; }
    Int HistoricalAgenda(Int) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Int) override {}
    init::Script ResolveScriptPath() override { return init::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Int) override { return false; }
    bool CanConstruct(Hash, Int) override { return false; }
    Int PurchaseCost(Hash, religion::FaithItem, Int, Int) override { return 0; }
    void NotifyPurchase(Int, religion::FaithItem, Int) override {}
    void Notify(Int, religion::FaithNotice) override {}
    void PurchaseSignal(Int, Int, Int) override {}
    void BalanceSignal(Int, Int) override {}
    void Report(Int, religion::FaithReport) override {}
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(religion::CityReligion&, Int, Int) override {}
    void ReportReligion(const religion::CityReligion&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const religion::CityReligion&) override {}
    void ReportFollowers(const religion::CityReligion&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const religion::CityReligion&, const religion::CityReligion&, Int, bool) const override {
        return 0;
    }
};

void jobs() {
    Fixture f;
    auto& m = f.manager;
    auto& a = f.ai();
    auto& job = a.evaluation;
    job.MarkUpdated();
    check(job.IsUpdated() && !a.HasAnalyzedSurroundings(), "a finished job alone is insufficient");
    job.ResetTurn();
    job.plots = nullptr;
    job.Execute(1);
    check(!job.IsUpdated(), "unbound evaluation");
    job.plots = &f.evaluations;
    std::vector<Int> visits;
    f.evaluations = {[&] { visits.push_back(1); }, [&] { visits.push_back(2); }};
    job.Execute(0);
    check(job.IsUpdated() && visits == std::vector<Int>{1, 2}, "evaluate plots in order");
    a.done_off_turn = true;
    m.yields_calculated = true;
    check(a.HasAnalyzedSurroundings() && m.IsDoneOffTurn(), "submitted and updated");
    check(m.StartTurn(-1) && !m.IsDoneOffTurn() && !job.IsUpdated() && !a.done_off_turn &&
          !m.yields_calculated, "start resets every preparation flag");
    for (auto* flag : {&m.tech_ready, &m.policy_ready, &m.diplomacy_ready}) {
        check(a.DoOffTurn({}) == Status::more && !a.done_off_turn && f.steps.empty(), "readiness gate");
        *flag = true;
    }
    f.cities.plots[f.local.center].working = f.record.key;
    f.cities.plots[f.local.center + 1].working = WorkerCityID{1, first};
    a.units_q8 = {777};
    a.CalculateYields();
    check(a.current_q8.at(1) == 1280 && a.base_q8.at(1) == 1024 &&
          a.working_yields.at(1) == 2 && a.all_yields.at(1) == 74 && a.cached_units_q8.at(0) == 777,
          "live city rate, zero modifier, radius three, owner plus ID and unit snapshot");
    auto& other = f.add(131073, {22, 6});
    auto& b = m.state(other.key.id);
    std::vector<CityEvaluationJob*> submitted;
    m.submit = [&](CityEvaluationJob& pending) {
        check(m.yields_calculated && !b.current_q8.empty(), "all city yields precede job submission");
        submitted.push_back(&pending);
    };
    Int polls = 0;
    auto check_time = [&] { return ++polls == 1 ? Status::stop : Status::more; };
    check(m.DoOffTurn(check_time) == Status::stop && polls == 2 && submitted.size() == 2 &&
          submitted[0] == &job && submitted[1] == &b.evaluation && f.steps == std::vector{Step::trade, Step::trade},
          "strongest status wins without short circuit");
    a.units_q8[0] = 888;
    check(!m.IsDoneOffTurn() && a.DoOffTurn({}) == Status::idle && m.DoOffTurn({}) == Status::idle &&
          a.cached_units_q8[0] == 777, "pending jobs are not resubmitted or recalculated");
    for (auto* pending : submitted) pending->Execute(0);
    check(m.IsDoneOffTurn() && m.DoOffTurn({}) == Status::idle, "all jobs finished");
}

void focus() {
    Fixture f;
    auto& a = f.ai();
    a.yields = nullptr;
    auto& citizens = f.record.citizens;
    Int reports = 0;
    f.manager.report = [&](Id event, WorkerCityID key) {
        check(event == 0xe808a01e && key == f.record.key && citizens.assigned == 1, "focus report after allocation");
        ++reports;
    };
    CityCommandContext context{f.world, f.record, a.focus};
    context.report_focus = f.manager.report;
    context.SetFavoredYield(0, true);
    f.turns.players[0].active = false; // AI starts SetFocus without validation.
    check(context.IsYieldFavored(0) && citizens.GetPlotIndexWorkers(1) == 1, "favor food");
    a.CheckGrowth();
    check(!context.IsYieldFavored(0) && citizens.GetPlotIndexWorkers(2) == 1 && reports == 2, "one surplus drops food focus");
    f.record.growth.food.other_base_q8 = 767;
    a.CheckGrowth();
    a.CheckGrowth();
    check(context.IsYieldFavored(0) && reports == 3, "one Q8 tick below threshold, no duplicate command");
    f.record.growth.housing.water_adjustment = -1;
    a.CheckGrowth();
    check(!context.IsYieldFavored(0) && reports == 4, "no spare housing");
}

void scoring() {
    Fixture f;
    auto& a = f.ai();
    Int score = 42;
    check(a.GetBestProject(score) == -1 && a.GetBestBuilding(score, true, false) == -1 &&
          a.GetBestUnit(score, true, false) == -1 && score == 42, "missing evaluation leaves output unchanged");
    a.projects_q8 = {4, 4};
    check(a.GetBestProject(score) == 0 && score == 4, "first project wins a tie");
    f.queue.entries.push_back({project});
    check(a.GetBestProject(score) == 1, "front excluded");
    f.queue.entries.clear();
    a.buildings_q8 = {500, 250, 175};
    f.manager.buildings[1].wonder_preference = 1;
    f.manager.buildings[2].outer_defense = 1;
    check(a.GetBestBuilding(score, true, false) == 0 && score == 500, "equal doubled preference retains earlier building");
    f.manager.buildings[0].wonder_preference = -1;
    check(a.GetBestBuilding(score, true, false) == 1 && score == 500 &&
          a.GetBestBuilding(score, true, true) == 2 && score == 175, "defense and preference");
    f.manager.buildings[2].must_purchase = f.manager.buildings[2].purchase_with_faith = true;
    check(a.GetBestBuilding(score, false, false) == 2 && score == 875, "affordable faith building bonus");
    f.queue.entries.push_back({{Kind::building, 1}});
    check(a.GetBestBuilding(score, true, false) == 0 && score == 250, "queued and purchase-only excluded");
    f.queue.entries.clear();
    f.building_defs[2].rules.prerequisite_district = 0;
    check(a.GetBestBuilding(score, false, false) == 1, "missing district excludes even speculative candidate");
    a.units_q8 = {70, 80, 90, 100, 110};
    auto& units = f.manager.units;
    units[4].founder = units[3].must_purchase = units[1].recon = true;
    units[2].charges = 1;
    check(a.GetBestUnit(score, false, false) == 3 && score == 100 &&
          a.GetBestUnit(score, true, false) == 1 && score == 80 &&
          a.GetBestUnit(score, true, true) == 0 && score == 70, "founder, charge, recon and purchase gates");
    units[0].promotion_class = false;
    check(a.GetBestUnit(score, true, true) == -1 && score == invalid_value, "no valid combat candidate");
    f.unit_defs[1].domain = 0;
    f.training.sea_domain_valid = true;
    std::vector<Int> queries;
    f.training.requirements = [&](Int i, Int formation, bool queued) {
        check(!formation && !queued, "ordinary train check");
        queries.push_back(i);
        return true;
    };
    a.efficiencies = {{0, false, 0, 0}, {3, true, -1, -1}, {1, true, 4, 6}, {2, true, 5, 6},
                      {0, true, 4, 6}, {1, true, 8, 8}};
    check(a.GetBestUnitToBuild(-1) == 1 && queries == std::vector<Int>{3, 1, 2, 0}, "first qualifier and early stop");
    check(a.GetBestUnitToBuild(1) == 2 && a.GetBestUnitToBuild(9) == -1, "domain filter");
    a.efficiencies = {{1, true, 0, -1}, {0, true, 1, 1}};
    check(a.GetBestUnitToBuild(-1) == -1 && f.gameplay.calls == 0, "negative enemy threshold breaks before selection");
}

void orders() {
    Fixture f;
    auto& a = f.ai();
    auto& q = f.queue;
    check(GetBestFormationFor(q, 0) == 0, "aircraft cannot form an army");
    f.unit_defs[0].domain = 2;
    q.ChangeCorpsArmiesProductionDiscount(0, 10);
    check(GetBestFormationFor(q, 0) == 2, "army first");
    f.training.requirements = [](Int, Int formation, bool) { return formation < 2; };
    check(GetBestFormationFor(q, 0) == 1 && a.BuildUnit(0, 777) &&
          q.Front()->formation == 1 && a.default_value_q8 == 777, "corps and accepted order");
    q.Clear();
    f.training.requirements = [](Int, Int, bool) { return false; };
    check(GetBestFormationFor(q, 0) == 0 && !a.BuildUnit(0, 1) && a.default_value_q8 == 777, "failed training");
    f.training.requirements = {};
    f.record.buildings.entries[0].location = 9;
    check(!a.BuildBuilding(0, 25), "exclude owned building");
    f.record.buildings.entries[0].pillaged = true;
    check(a.BuildBuilding(0, 25, center) && q.Front()->item == building &&
          q.Front()->plot == f.local.center && a.default_value_q8 == 25, "repair at supplied site");
    q.Clear();
    check(!a.BuildProject(-1, 50) && a.BuildProject(0, 75) && q.Front()->item == project &&
          a.default_value_q8 == 75, "project admission and command");
    q.Clear();
    Int calls = 0;
    f.training.requirements = [&](Int, Int, bool) { return ++calls < 4; };
    check(a.BuildUnit(0, 90) && q.Front() == nullptr && a.default_value_q8 == 90 && calls == 4,
          "second manager admission failed after CanStart");
}


Handle contract(Int value) {
    auto c = std::make_shared<Contract>();
    c->progress = Progress::accepted;
    c->value_q8 = value;
    c->validate = c->update = [](const CityBuild&) { return true; };
    c->execute = [](CityBuild& build) { return build.BuildProject(1, 17); };
    return c;
}

void contracts() {
    Fixture f;
    auto& a = f.ai();
    auto& q = f.queue;
    auto bad = contract(100);
    bad->validate = [](const CityBuild&) { return false; };
    check(!a.ReceiveContract(bad) && a.contracts.empty(), "invalid contract rejected");
    bad->FailContract();
    check(bad->progress == Progress::failed, "failed contract flag");
    bad->CancelContract();
    check(bad->progress == Progress::cancelled, "cancelled contract flag");
    auto ok = contract(500);
    auto tie = contract(500);
    f.turns.turn = 5;
    q.entries.push_back({unit});
    check(a.ReceiveContract(ok) && q.Front(), "older city retains production");
    f.turns.turn = 4;
    check(a.ReceiveContract(tie) && !q.Front(), "new city clears inferior production");
    a.contracts.push_back(bad);
    a.contracts.push_back(nullptr);
    a.units_q8 = {756, 0, 0, 0, 0};
    a.buildings_q8 = {9999, 0, 0};
    a.projects_q8 = {500, 100};
    a.QueueNextBuild();
    check(a.working == ok && q.Front()->GetProjectType() == 1 && a.contracts.size() == 2,
          "first tied contract beats project tie and one-point unit gap regardless of building value");
    a.UpdateWorkingContract();
    check(a.working == ok, "valid running contract retained");
    ok->validate = bad->validate;
    a.UpdateWorkingContract();
    check(!a.working && !q.Front() && ok->progress == Progress::cancelled, "invalid contract pops order");
    q.entries.push_back({unit});
    a.working = tie;
    tie->update = [](const CityBuild&) { return false; };
    a.UpdateWorkingContract();
    check(!a.working && q.Front() && tie->progress == Progress::failed, "failed update releases without pop");
    a.working = tie;
    tie->progress = Progress::completed;
    a.UpdateWorkingContract();
    check(!a.working && q.Front() && tie->progress == Progress::completed, "completion preserved");
    tie->update = [](const CityBuild&) { return true; };
    tie->CancelContract();
    a.working = tie;
    a.UpdateWorkingContract();
    check(!a.working && !q.Front(), "cancelled after successful update");
    auto rejected = contract(1000);
    rejected->execute = [](CityBuild&) { return false; };
    a.contracts.push_back(rejected);
    a.QueueNextBuild();
    check(!a.working && q.Front()->item == building, "failed contract execution resumes default selection");
}

void decisions() {
    Fixture f;
    auto& a = f.ai();
    auto& q = f.queue;
    auto& m = f.manager;
    a.units_q8 = {500, 0, 0, 0, 0};
    a.buildings_q8 = {500, 0, 0};
    a.projects_q8 = {500, 0};
    f.turns.players[0].human = true;
    a.QueueNextBuild();
    check(!q.Front(), "human skips production");
    f.turns.players[0].human = false;
    a.QueueNextBuild();
    a.QueueNextBuild();
    check(q.GetSize() == 1 && q.Front()->item == building, "building beats both ties and no append");
    q.Clear();
    a.buildings_q8[0] = 499;
    a.QueueNextBuild();
    check(q.Front()->item == unit, "unit beats tied project");
    q.Clear();
    a.projects_q8[0] = 800;
    a.QueueNextBuild();
    check(q.Front()->item == project && a.default_value_q8 == 800, "higher project");
    q.Clear();
    f.projects.banned = [](ProductionItem) { return true; };
    a.efficiencies = {{1, true, 1, 1}};
    f.turns.players[0].major = false;
    a.QueueNextBuild();
    check(!q.Front(), "minor receives no fallback");
    f.turns.players[0].major = true;
    a.QueueNextBuild();
    check(q.Front()->item == ProductionItem{Kind::unit, 1} && a.default_value_q8 == 800,
          "failed project goes directly to major fallback without changing the recorded value");
    q.Clear();
    check(!a.IsUnderThreat() && !a.DefensiveBuildsOnly(), "peace");
    a.threat = 0;
    check(a.IsUnderThreat() && !a.DefensiveBuildsOnly(), "undamaged threat alone");
    f.world.state(f.record).garrison_damage = 3;
    m.buildings[1].defense = 1;
    a.buildings_q8[1] = 502;
    a.QueueNextBuild();
    check(a.DefensiveBuildsOnly() && q.Front()->GetBuildingType() == 1, "damaged garrison");
    a.threat = -1;
    m.war_footing = true;
    check(a.DefensiveBuildsOnly(), "war footing bypasses local threat");
}

void trees() {
    Fixture f;
    auto& a = f.ai();
    auto& m = f.manager;
    std::vector<Trigger> triggers;
    m.create_tree = [&](CityBuild& src, const std::string& name, Int priority) {
        check(&src == &a && priority == 2, "register tree at city priority");
        return name == "build" ? 10u : 11u;
    };
    m.assign_trigger = [&](Id tree, const Trigger& trigger) {
        check(a.trees[tree - 9] == tree, "store tree ID before trigger assignment");
        triggers.push_back(trigger);
    };
    a.production_event = "build";
    a.units_q8 = {7, 0, 0, 0, 0};
    a.buildings_q8 = {7, 0, 0};
    f.building_defs[0].technology = 3;
    a.CheckForUnitOrBuilding();
    a.CheckForUnitOrBuilding();
    check(triggers.size() == 1 && triggers[0].item == building && triggers[0].technology == 3,
          "speculative building wins tie and event deduplicates");
    a.trees[1] = none;
    a.units_q8[0] = 8;
    f.unit_defs[0].civic = 9;
    a.CheckForUnitOrBuilding();
    check(triggers.back().item == unit && triggers.back().civic == 9, "missing unit civic");
    f.control.controllers.push_back({5});
    check(a.IsValidReservation({5, 80}) && !a.IsValidReservation({6, 80}) &&
          !a.IsValidReservation({}), "only live control IDs hold reservations");
    a.plots = {{{13, 8}, true, true, false, {70, 70}, {5, 70}},
               {{11, 8}, true, false, false, {100, 100}},
               {{10, 8}, false, true, true, {90, 90}}};
    auto where = center;
    check(a.GetBestDistrict(where, f.gameplay) == -1 && where == center && !f.gameplay.calls,
          "reject reserved ties and inaccessible plots without a draw");
    f.control.controllers.clear();
    a.plots.push_back({{14, 8}, true, false, true, {69, 70}});
    check(a.GetBestDistrict(where, f.gameplay) == 1 && where == PlotCoord{14, 8} &&
          f.gameplay.calls == 2 && f.gameplay.seed == 3554416254u, "draw 0 retains then draw 1 replaces");
    f.zones[1].technology = 12;
    a.district_event = "zone";
    a.CheckForDistrict(f.gameplay);
    a.CheckForDistrict(f.gameplay);
    check(triggers.size() == 3 && triggers.back().item == ProductionItem{Kind::district, 1} &&
          triggers.back().plot == f.map.GetPlot(14, 8) && triggers.back().technology == 12 &&
          f.gameplay.calls == 4 && f.gameplay.seed == 3596950572u, "district trigger draws once per tie");
}

void purchases() {
    Fixture f;
    auto& a = f.ai();
    auto& m = f.manager;
    auto& e = m.economy;
    auto& treasury = f.purchase.treasury;
    e.balance_q8 = 600 * gold;
    e.savings_q8 = {60 * gold, 60 * gold, 180 * gold};
    check(!e.TryPurchaseUnit(m, nullptr, 0, 0), "strict savings threshold");
    e.savings_q8[0] = 240 * gold;
    check(!e.TryPurchaseUnit(m, &f.record, 0, 0) && treasury.GetGoldBalance() == 600 * gold,
          "both strict secondary thresholds equal");
    ++e.savings_q8[1];
    check(e.TryPurchaseUnit(m, nullptr, 0, 0) && e.savings_q8[0] == 180 * gold + 1 &&
          e.savings_q8[1] == 0 && e.balance_q8 == 480 * gold && treasury.GetGoldBalance() == 480 * gold,
          "normal purchase spends military first");
    a.threat = 1;
    e.savings_q8 = {40 * gold, 20 * gold, 100 * gold};
    e.balance_q8 = 120 * gold;
    f.turns.players[0].active = false;
    check(!e.TryPurchaseUnit(m, &f.record, 0, 0) && e.savings_q8[0] == 40 * gold, "paused by command gate");
    f.turns.players[0].active = true;
    check(e.TryPurchaseUnit(m, &f.record, 0, 0) && e.balance_q8 == 0 &&
          e.savings_q8 == std::vector<Int>{0, 0, 40 * gold}, "threat uses balance equality and savings in order");
    e.balance_q8 = 240 * gold;
    f.purchased.clear();
    a.efficiencies = {{0, true, 1, 1}, {1, true, 0, 0}};
    f.queue.entries.push_back({project});
    f.training.requirements = [&](Int i, Int, bool) { return i || f.purchased.empty(); };
    check(a.DoTurn(1) && f.purchased.empty(), "wrong priority does nothing");
    check(a.DoTurn(2) && f.purchased == std::vector<Int>{0, 1} && e.balance_q8 == 0 &&
          e.savings_q8[2] == 0 && treasury.GetGoldBalance() == 120 * gold && f.gameplay.calls == 0,
          "reselect after each purchase, uncovered cost deducted once");
    Int reads = 0;
    f.training.requirements = [&](Int, Int, bool) { ++reads; return true; };
    f.turns.players[0].human = true;
    e.balance_q8 = 120 * gold;
    check(a.DoTurn(2) && reads == 2 && f.purchased.size() == 2, "selection precedes human gate");
    a.DoTurnDeactivate(2);
    check(e.balance_q8 == 120 * gold && f.queue.Front()->item == project, "city deactivation has no effects");
}

void threats() {
    Fixture f;
    auto& a = f.ai();
    auto& m = f.manager;
    auto& q = f.queue;
    check(a.UnitValue(0) == invalid_value && a.ProjectValue(0) == invalid_value, "missing evaluations");
    a.units_q8 = {100, 355, 0, 0, 0};
    a.projects_q8 = {123, 0};
    a.buildings_q8 = {200, 0, 0};
    a.plots = {{center, true, true, false, {70, -1}, {}, {75, 150, 0}},
               {{11, 8}, true, false, false, {90, -10}}};
    auto* site = f.map.GetPlot(center);
    f.building_defs[1].rules.wonder = true;
    check(a.UnitValue(0) == 100 && a.UnitValue(-1) == 0 && a.ProjectValue(0) == 123 &&
          a.ProjectValue(-1) == 0, "present values from first plot");
    check(a.BuildingValue(0, nullptr) == 200 && !a.BuildingValue(0, site) &&
          !a.BuildingValue(1, nullptr) && a.BuildingValue(1, site) == 150, "wonders require explicit location");
    check(a.DistrictValue(0, nullptr) == 90 && a.DistrictValue(0, site) == 70 &&
          !a.DistrictValue(1, nullptr) && a.DistrictValue(1, site) == -1, "best district versus explicit site");
    a.threat = 3;
    a.under_attack = true;
    q.entries = {{unit}, {project}};
    a.UpdateBuildQueueForThreat();
    check(q.GetSize() == 2, "combat pseudo-yield shortcut");
    m.units[0].noncombat_pseudo_yield = true;
    m.task_bias = 1;
    a.units_q8[1] = 356;
    a.UpdateBuildQueueForThreat();
    check(q.GetSize() == 2, "unit replacement needs strictly more than biased current value");
    a.buildings_q8[0] = 356;
    a.UpdateBuildQueueForThreat();
    check(!q.Front(), "building tie at bias threshold clears entire queue");
    q.entries.push_back({project});
    m.war_footing = true;
    a.threat = -1;
    a.working = contract(8);
    a.working->request = building;
    a.UpdateBuildQueueForThreat();
    check(a.working->progress == Progress::cancelled && q.Front(), "war footing cancels but retains queue");
    a.threat = 3;
    a.threat_event = "defend";
    DefenseOperation operation{61};
    Int assignments = 0;
    m.start_defense = [&](Id hash, PlotCoord where, bool immediate) {
        check(hash == init::MakeHash("defend") && where == center && immediate, "defense request");
        return &operation;
    };
    m.tree_exists = [](Id tree) { return tree == 61; };
    m.city_value = [](const Record&) { return std::nullopt; };
    m.assign_defense = [&](Id tree, Int value, Int priority) {
        check(a.trees[5] == tree && !value && priority == 3, "unknown city uses zero value");
        ++assignments;
    };
    a.CheckForThreat();
    check(!q.Front() && a.working->progress == Progress::failed && operation.target == center &&
          operation.rally == center, "clear and assign defensive operation");
    a.CheckForThreat();
    check(assignments == 1, "reuse existing tree");
}

void sites() {
    Fixture f;
    auto& a = f.ai();
    auto& m = f.manager;
    std::vector<Trigger> triggers;
    m.create_tree = [](CityBuild&, const std::string& name, Int) { return name == "mine" ? 15u : 16u; };
    m.assign_trigger = [&](Id, const Trigger& trigger) { triggers.push_back(trigger); };
    f.control.controllers.push_back({8});
    a.plots = {{{13, 8}, false, true, false, {}, {8, 1}, {0, 3000, 3000}, {200}, true, true, 1},
               {{11, 8}, false, true, false, {}, {}, {0, 900, 900}, {-2}, true, true, 2},
               {{12, 9}, false, true, false, {}, {}, {0, 900, 800}, {50}, true, true, 3}};
    auto* second = f.map.GetPlot(11, 8);
    auto* third = f.map.GetPlot(12, 9);
    a.best_improvement = 0;
    a.improvement_event = "mine";
    check(a.GetBestImprovementToMake() == 0 && a.GetBestLocationFor(0, 2, false) == second &&
          a.GetBestLocationFor(0, -1, false) == third, "first legal negative and highest unreserved value");
    m.can_improve = [&](const Map::Plot* p, Int kind, Int owner, bool flag) {
        return p == second && !kind && !owner && !flag;
    };
    check(a.GetBestLocationFor(0, -1, true) == second && !a.GetBestLocationFor(-1, -1, true) &&
          a.ImprovementValue(0, nullptr) == 50 && a.ImprovementValue(0, second) == -2 &&
          a.ImprovementValue(0, f.map.GetPlot(13, 8)) == 200, "resource gate and explicit reserved value");
    a.CheckForImprovement();
    check(triggers.size() == 1 && triggers.back().plot == third && !triggers.back().item &&
          triggers.back().improvement == 0, "improvement trigger");
    a.wonder_event = "wonder";
    f.building_defs[1].rules.wonder = f.building_defs[2].rules.wonder = true;
    m.buildings[2].wonder_preference = 1;
    f.building_defs[2].technology = 6;
    m.anyone_building = [](Int kind, bool check) {
        if (kind != 1 || !check) throw std::runtime_error("preferred wonder queried rivals");
        return false;
    };
    a.CheckForWonder();
    a.CheckForWonder();
    check(triggers.size() == 2 && triggers.back().plot == second && triggers.back().technology == 6 &&
          triggers.back().item == ProductionItem{Kind::building, 2} && triggers.back().wonder_value == 3,
          "preferred wonder wins tie, skips reservations and reports whole value");
}

void registration() {
    Fixture f;
    auto& m = f.manager;
    auto& control = f.control;
    auto count = [](const AIControl& ai, std::size_t n) {
        return ai.listeners.size() == n && ai.update.size() == n && ai.finish.size() == n &&
               ai.begin.size() == n && ai.off_turn.size() == n;
    };
    bool initializing = false;
    f.ai().working = Handle(new Contract, [&](Contract* c) {
        initializing = m.init_state == CityManager::Initialization::initializing;
        delete c;
    });
    m.yields_calculated = true;
    f.turns.players[0].human = true;
    m.Initialize(control);
    check(initializing && m.init_state == CityManager::Initialization::initialized && m.builds.empty() &&
          !m.yields_calculated && control.player == 0 && control.human && count(control, 2),
          "initialization clears the pool and overwrites handles without unsubscribing");

    {
        AIControl other;
        std::string order;
        other.begin_signal = [&](Int p) { check(p == -1, "start priority"); order += 'b'; return true; };
        other.off_turn.emplace_back([&](CheckTime) { order += 'a'; return Status::more; });
        m.Initialize(other);
        check(count(control, 2) && f.roster.manager.ai_control == &other, "previous control keeps its listeners");
        other.off_turn.emplace_back([&](CheckTime) { order += 'z'; return Status::idle; });
        other.check_time = [&] { order += 't'; return Status::stop; };
        m.tech_ready = m.policy_ready = m.diplomacy_ready = true;
        m.yields_calculated = true;
        other.BeginTurn();
        check(order == "b" && !m.yields_calculated && other.HasOutOfTurnProcessing(),
              "start dispatch runs every listener even after true");
        other.DoTurn(false, f.gameplay);
        check(order == "bat" && other.HasOutOfTurnProcessing() && m.IsDoneOffTurn(),
              "forward the dispatch timer and stop before the last listener");
        check(other.DispatchOffTurn() && order == "bataz", "idle permits later listeners and preserves earlier work");
    }
    m.Initialize(control);
    {
        CityManager second{f.roster};
        second.Initialize(control);
        check(count(control, 4), "distinct managers coexist");
        second.Initialize(control);
        check(count(control, 5), "move assignment leaves the prior slots in place");
    }
    check(count(control, 4) && control.update.back()(0) && !control.begin.back()(-1) &&
          control.off_turn.back()({}) == Status::idle && !f.gameplay.calls,
          "destruction unsubscribes current handles and stale slots are inert");
}

void activation() {
    Fixture f;
    auto& m = f.manager;
    check(f.game.players[0].GetCityManager() == &m && !f.game.players[1].GetCityManager() &&
          f.game.players[0].GetCities() == &f.cities.players.at(0), "listener and city roster bindings");
    auto& a = f.ai();
    auto& ai = f.control;
    check(f.roster.manager.ai_control == &ai && ai.listeners.size() == 1 &&
          ai.update.size() == 1 && ai.finish.size() == 1 && ai.begin.size() == 1 && ai.off_turn.size() == 1,
          "five control registrations on the live roster");
    a.trees[0] = 12;
    a.trees[3] = 13;
    m.tree_exists = [](Id tree) { return tree == 13; };
    f.record.turn.power.free_q8 = 255;
    f.record.turn.power.required_q8 = 512;
    a.units_q8 = {100, 0, 0, 0, 0};
    m.DoTurnActivate(2, false, f.gameplay);
    m.DoTurnActivate(3, true, f.gameplay);
    check(f.steps.empty() && !f.queue.Front(), "manager suppresses reactivation and city gates priority");
    f.turns.players[0].human = true;
    a.DoTurnActivate(2, true, f.gameplay);
    check(a.power_surplus_q8 == -257 && a.trees[0] == none && a.trees[3] == 13 &&
          f.steps == std::vector{Step::district_values, Step::terrain, Step::city_plots, Step::food_curve,
                                  Step::defenders, Step::best_units} && !f.queue.Front(), "human analysis prefix");
    f.turns.players[0].human = false;
    f.steps.clear();
    f.config.slots[0].level = init::free_cities;
    m.calculate_threat = [](CityBuild&) { return 3; };
    a.DoTurnActivate(2, true, f.gameplay);
    check(a.threat == 3 && f.steps.empty() && !f.queue.Front(), "free cities only update threat");
    f.config.slots[0].level = init::major;
    m.calculate_threat = [](CityBuild&) { return -1; };
    m.tech_ready = m.policy_ready = m.diplomacy_ready = true;
    ai.BeginTurn();
    check(ai.HasOutOfTurnProcessing() && !m.yields_calculated, "begin listener");
    ai.DoTurn(false, f.gameplay);
    check(m.IsDoneOffTurn() && f.steps == std::vector{Step::trade}, "off-turn job");
    ai.DoTurnActivate(true, f.gameplay);
    check(f.queue.Front() && f.queue.Front()->item == unit && f.steps.back() == Step::best_units,
          "registered activation applies ordered checks and production");
    f.queue.Clear();
    check(m.DoTurn(2) && f.queue.Front()->item == unit, "turn retry fills empty queue");
    m.DoTurnDeactivate(-1);
    f.queue.Clear();
    ai.DoTurnDeactivate(true);
    check(ai.IsDoneTurn() && f.queue.Front()->item == unit && f.gameplay.calls == 0, "forced priority drain");
    f.game.players[0].city_order.clear();
    f.cities.players[0].cities.erase(first);
    check(m.DoTurn(2) && m.builds.empty() && m.IsDoneOffTurn(), "removed cities leave no stale AI entry");
}

} // namespace

int main() {
    registration();
    jobs();
    focus();
    scoring();
    orders();
    contracts();
    decisions();
    trees();
    purchases();
    threats();
    sites();
    activation();
    std::cout << "AI city checks passed\n";
}

#if 0 // XP2 scaffold
// GameCore::AI::CityBuild
// XP2 test 0x1fd5c70
void test_0x1fd5c70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd5c70";
}
// XP2 test 0x1fd6e80
void test_0x1fd6e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd6e80";
}
// XP2 test 0x1fd74c0
void test_0x1fd74c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd74c0";
}
// XP2 test 0x1fd80b0
void test_0x1fd80b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd80b0";
}
// XP2 test 0x1fd81c0
void test_0x1fd81c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd81c0";
}
// XP2 test 0x1fd8240
void test_0x1fd8240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd8240";
}
// XP2 test 0x1fd82b0
void test_0x1fd82b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd82b0";
}
// XP2 test 0x1fd82e0
void test_0x1fd82e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd82e0";
}
// XP2 test 0x1fd8a70
void test_0x1fd8a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd8a70";
}
// XP2 test 0x1fde5f0
void test_0x1fde5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fde5f0";
}
// XP2 test 0x1fde8c0
void test_0x1fde8c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fde8c0";
}
// XP2 test 0x1fdead0
void test_0x1fdead0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdead0";
}
// XP2 test 0x1fdebb0
void test_0x1fdebb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdebb0";
}
// XP2 test 0x1fded00
void test_0x1fded00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fded00";
}
// XP2 test 0x1fded80
void test_0x1fded80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fded80";
}
// XP2 test 0x1fdeda0
void test_0x1fdeda0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdeda0";
}
// XP2 test 0x1fdee30
void test_0x1fdee30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdee30";
}
// XP2 test 0x1fdee50
void test_0x1fdee50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdee50";
}
// XP2 test 0x1fdf060
void test_0x1fdf060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf060";
}
// XP2 test 0x1fdf0f0
void test_0x1fdf0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf0f0";
}
// XP2 test 0x1fdf190
void test_0x1fdf190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf190";
}
// XP2 test 0x21d52e0
void test_0x21d52e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d52e0";
}
// XP2 test 0x1fdf2d0
void test_0x1fdf2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf2d0";
}
// XP2 test 0x20a8e40
void test_0x20a8e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a8e40";
}
// XP2 test 0x20039b0
void test_0x20039b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20039b0";
}
// XP2 test 0x1fdf520
void test_0x1fdf520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf520";
}
// XP2 test 0x1fdf600
void test_0x1fdf600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf600";
}
// XP2 test 0x1fdf810
void test_0x1fdf810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf810";
}
// XP2 test 0x1fdf8b0
void test_0x1fdf8b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf8b0";
}
// XP2 test 0x1fdf910
void test_0x1fdf910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdf910";
}
// XP2 test 0x1fdfed0
void test_0x1fdfed0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdfed0";
}
// XP2 test 0x1fe0830
void test_0x1fe0830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe0830";
}
// XP2 test 0x214f1e0
void test_0x214f1e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x214f1e0";
}
// XP2 test 0x1fe08f0
void test_0x1fe08f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe08f0";
}
// XP2 test 0x20ddce0
void test_0x20ddce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20ddce0";
}
// XP2 test 0x2b146c0
void test_0x2b146c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b146c0";
}
// XP2 test 0x20ddd60
void test_0x20ddd60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20ddd60";
}
// XP2 test 0x21d68c0
void test_0x21d68c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d68c0";
}
// XP2 test 0x1fe0940
void test_0x1fe0940() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe0940";
}
// XP2 test 0x1fe09a0
void test_0x1fe09a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe09a0";
}
// XP2 test 0x200dce0
void test_0x200dce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dce0";
}
// XP2 test 0x200dc70
void test_0x200dc70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dc70";
}
// XP2 test 0x1fe23b0
void test_0x1fe23b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe23b0";
}
// XP2 test 0x1fd1090
void test_0x1fd1090() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd1090";
}
// XP2 test 0x1fda8f0
void test_0x1fda8f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fda8f0";
}
// XP2 test 0x1fd7b60
void test_0x1fd7b60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd7b60";
}
// XP2 test 0x1fd7bc0
void test_0x1fd7bc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd7bc0";
}
// XP2 test 0x1fe0a80
void test_0x1fe0a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe0a80";
}
// XP2 test 0x1fdb870
void test_0x1fdb870() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdb870";
}
// XP2 test 0x1fd8e00
void test_0x1fd8e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd8e00";
}
// XP2 test 0x1fdda00
void test_0x1fdda00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdda00";
}
// XP2 test 0x1fddef0
void test_0x1fddef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fddef0";
}
// XP2 test 0x1fde140
void test_0x1fde140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fde140";
}
// XP2 test 0x1fd7ec0
void test_0x1fd7ec0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd7ec0";
}
// XP2 test 0x1fd7f60
void test_0x1fd7f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd7f60";
}
// XP2 test 0x1fdd340
void test_0x1fdd340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fdd340";
}
// XP2 test 0x1fd3360
void test_0x1fd3360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd3360";
}
// XP2 test 0x1fd2fb0
void test_0x1fd2fb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd2fb0";
}
// XP2 test 0x1fd9060
void test_0x1fd9060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd9060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityEvaluationJob
// XP2 test 0x1fe6ae0
void test_0x1fe6ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe6ae0";
}
// XP2 test 0x1fd3bb0
void test_0x1fd3bb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd3bb0";
}
// XP2 test 0x1fd3be0
void test_0x1fd3be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd3be0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityManager
// XP2 test 0x1fcf640
void test_0x1fcf640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcf640";
}
// XP2 test 0x1fcf700
void test_0x1fcf700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcf700";
}
// XP2 test 0x1fcfe00
void test_0x1fcfe00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcfe00";
}
// XP2 test 0x1fcfe90
void test_0x1fcfe90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcfe90";
}
// XP2 test 0x1fd0700
void test_0x1fd0700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd0700";
}
// XP2 test 0x1fcff20
void test_0x1fcff20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcff20";
}
// XP2 test 0x1fcff70
void test_0x1fcff70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcff70";
}
// XP2 test 0x1fcff80
void test_0x1fcff80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcff80";
}
// XP2 test 0x1fcf5a0
void test_0x1fcf5a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcf5a0";
}
// XP2 test 0x1fcf530
void test_0x1fcf530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcf530";
}
// XP2 test 0x1fd0030
void test_0x1fd0030() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd0030";
}
// XP2 test 0x1fd00c0
void test_0x1fd00c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fd00c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Control::Contract
// XP2 test 0x2018960
void test_0x2018960() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018960";
}
// XP2 test 0x2018ac0
void test_0x2018ac0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018ac0";
}
// XP2 test 0x200dbd0
void test_0x200dbd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dbd0";
}
// XP2 test 0x200f460
void test_0x200f460() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f460";
}
// XP2 test 0x200e970
void test_0x200e970() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e970";
}
// XP2 test 0x200e980
void test_0x200e980() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e980";
}
// XP2 test 0x200f470
void test_0x200f470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f470";
}
// XP2 test 0x200f480
void test_0x200f480() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f480";
}
// XP2 test 0x200e990
void test_0x200e990() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e990";
}
// XP2 test 0x200e6c0
void test_0x200e6c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e6c0";
}
// XP2 test 0x200e5c0
void test_0x200e5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e5c0";
}
// XP2 test 0x200e5d0
void test_0x200e5d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e5d0";
}
// XP2 test 0x200e6d0
void test_0x200e6d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e6d0";
}
// XP2 test 0x200e6e0
void test_0x200e6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e6e0";
}
// XP2 test 0x200e5e0
void test_0x200e5e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e5e0";
}
// XP2 test 0x200f490
void test_0x200f490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f490";
}
// XP2 test 0x200e9a0
void test_0x200e9a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e9a0";
}
// XP2 test 0x200e9b0
void test_0x200e9b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e9b0";
}
// XP2 test 0x200f4a0
void test_0x200f4a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f4a0";
}
// XP2 test 0x200f4b0
void test_0x200f4b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f4b0";
}
// XP2 test 0x200e9c0
void test_0x200e9c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e9c0";
}
// XP2 test 0x200e6f0
void test_0x200e6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e6f0";
}
// XP2 test 0x200e5f0
void test_0x200e5f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e5f0";
}
// XP2 test 0x200e600
void test_0x200e600() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e600";
}
// XP2 test 0x200e700
void test_0x200e700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e700";
}
// XP2 test 0x200e710
void test_0x200e710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e710";
}
// XP2 test 0x200e610
void test_0x200e610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e610";
}
// XP2 test 0x200f4c0
void test_0x200f4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f4c0";
}
// XP2 test 0x200e9d0
void test_0x200e9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e9d0";
}
// XP2 test 0x200e9e0
void test_0x200e9e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e9e0";
}
// XP2 test 0x200f4d0
void test_0x200f4d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f4d0";
}
// XP2 test 0x200f4e0
void test_0x200f4e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f4e0";
}
// XP2 test 0x200e9f0
void test_0x200e9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e9f0";
}
// XP2 test 0x200e720
void test_0x200e720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e720";
}
// XP2 test 0x200e620
void test_0x200e620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e620";
}
// XP2 test 0x200e630
void test_0x200e630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e630";
}
// XP2 test 0x200e730
void test_0x200e730() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e730";
}
// XP2 test 0x200e740
void test_0x200e740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e740";
}
// XP2 test 0x200e640
void test_0x200e640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e640";
}
// XP2 test 0x200f4f0
void test_0x200f4f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200f4f0";
}
// XP2 test 0x200ea00
void test_0x200ea00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200ea00";
}
// XP2 test 0x20a8da0
void test_0x20a8da0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a8da0";
}
// XP2 test 0x217a5c0
void test_0x217a5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x217a5c0";
}
// XP2 test 0x200e750
void test_0x200e750() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e750";
}
// XP2 test 0x200e650
void test_0x200e650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200e650";
}
// XP2 test 0x200dca0
void test_0x200dca0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dca0";
}
// XP2 test 0x200dc60
void test_0x200dc60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dc60";
}
// XP2 test 0x1fe48c0
void test_0x1fe48c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe48c0";
}
// XP2 test 0x1fe5790
void test_0x1fe5790() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe5790";
}
// XP2 test 0x1fe48e0
void test_0x1fe48e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe48e0";
}
// XP2 test 0x200dcf0
void test_0x200dcf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dcf0";
}
// XP2 test 0x2702bf0
void test_0x2702bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2702bf0";
}
// XP2 test 0x2019140
void test_0x2019140() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2019140";
}
// XP2 test 0x2021200
void test_0x2021200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2021200";
}
// XP2 test 0x200df40
void test_0x200df40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200df40";
}
// XP2 test 0x2021310
void test_0x2021310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2021310";
}
// XP2 test 0x26db260
void test_0x26db260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26db260";
}
// XP2 test 0x201cd30
void test_0x201cd30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x201cd30";
}
// XP2 test 0x20185c0
void test_0x20185c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20185c0";
}
// XP2 test 0x2018ae0
void test_0x2018ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018ae0";
}
// XP2 test 0x200dc40
void test_0x200dc40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dc40";
}
// XP2 test 0x200dc00
void test_0x200dc00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dc00";
}
// XP2 test 0x200dcc0
void test_0x200dcc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200dcc0";
}
// XP2 test 0x200d8d0
void test_0x200d8d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x200d8d0";
}
// XP2 test 0x2018bd0
void test_0x2018bd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018bd0";
}
// XP2 test 0x2018be0
void test_0x2018be0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018be0";
}
// XP2 test 0x2018cc0
void test_0x2018cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018cc0";
}
// XP2 test 0x2018b80
void test_0x2018b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018b80";
}
// XP2 test 0x2018e00
void test_0x2018e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018e00";
}
// XP2 test 0x2018e20
void test_0x2018e20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2018e20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Economic
// XP2 test 0x20a34b0
void test_0x20a34b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a34b0";
}
// XP2 test 0x20a3b80
void test_0x20a3b80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a3b80";
}
// XP2 test 0x20a3c80
void test_0x20a3c80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a3c80";
}
// XP2 test 0x20a4280
void test_0x20a4280() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a4280";
}
// XP2 test 0x20a42d0
void test_0x20a42d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a42d0";
}
// XP2 test 0x20a4380
void test_0x20a4380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a4380";
}
// XP2 test 0x20a4390
void test_0x20a4390() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a4390";
}
// XP2 test 0x20a44b0
void test_0x20a44b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a44b0";
}
// XP2 test 0x2127f70
void test_0x2127f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127f70";
}
// XP2 test 0x20a5a90
void test_0x20a5a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5a90";
}
// XP2 test 0x20a47a0
void test_0x20a47a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a47a0";
}
// XP2 test 0x20a5050
void test_0x20a5050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5050";
}
// XP2 test 0x20a5450
void test_0x20a5450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5450";
}
// XP2 test 0x20a5770
void test_0x20a5770() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5770";
}
// XP2 test 0x20a5850
void test_0x20a5850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5850";
}
// XP2 test 0x20a5920
void test_0x20a5920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5920";
}
// XP2 test 0x20a5a60
void test_0x20a5a60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5a60";
}
// XP2 test 0x20a5a70
void test_0x20a5a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a5a70";
}
// XP2 test 0x20a3f70
void test_0x20a3f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a3f70";
}
// XP2 test 0x20a3fe0
void test_0x20a3fe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a3fe0";
}
// XP2 test 0x20a7440
void test_0x20a7440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a7440";
}
// XP2 test 0x20a7470
void test_0x20a7470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a7470";
}
// XP2 test 0x20a7050
void test_0x20a7050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a7050";
}
// XP2 test 0x20a3260
void test_0x20a3260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a3260";
}
// XP2 test 0x20a3110
void test_0x20a3110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a3110";
}
// XP2 test 0x20a6470
void test_0x20a6470() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a6470";
}
// XP2 test 0x20a69f0
void test_0x20a69f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a69f0";
}
// XP2 test 0x20a6d80
void test_0x20a6d80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a6d80";
}
#endif // XP2 scaffold
