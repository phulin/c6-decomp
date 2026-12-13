#include "c6/archaeology.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::archaeology;
namespace init = c6::initialization;
namespace py = c6::plot_yield;
namespace po = c6::player_operations;

constexpr Hash actor = 0x20001, capital = 0x10000, operation = 0x5c533acc;
constexpr PlotCoord site{4, 4}, adjacent{4, 5};
constexpr Id artifact = 7;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, religion::Effects,
                 movement::Reporter, ops::Effects, po::Effects {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_rng;
    Map map{10, 9, true, false};
    init::Initializer game{config, processor, gameplay, map_rng, *this, &map};
    research::GameTechs techs;
    civics::GameCulture civics;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants grants{game, techs, civics, policies, faith, *this, *this};
    religion::GameReligion religions{map, *this};
    found_city::World cities{grants, religions};
    py::Definitions defs{{0, 1, 2, 3, 4, 5}};
    py::Rules yields{map, defs};
    py::Player viewer;
    builder::World build{cities, yields};
    visibility::Manager sight{game};
    harvest::World harvest{build, sight};
    relics::Rules rules;
    relics::Culture culture{gameplay, rules};
    World w{harvest, culture, artifact};
    ExtractArtifact extract{w};
    Unit state{actor, capital, 0, -1, -1, false};
    const Plot& p = *map.GetPlot(site);
    py::Plot& tile = yields.plots.at(p.index);
    unit_operations::Definitions rows{{{0x80001}, {operation}}};
    Registry registry{rows};
    ops::Context context{0, actor, 0, -1, 17, -1, -1, true, true, true, false, false, true, true, 1, 1};
    ops::PathCache cache;
    std::vector<ops::Event> events;
    std::string trace;

    Fixture() {
        config.slots[0] = {3, 1, 2, init::major};
        config.eras = {{100, 1}, {101, 0}, {102, 1}, {103, 3}};
        processor.turn = 17;
        game.grants = &grants;
        game.allocation = {0};
        processor.players[0].valid = processor.players[0].alive = true;
        game.lists.alive = game.lists.ever_alive = {0};
        game.local_observer = 0;
        sight.Initialize(10, 9, true, false);
        sight.SetGroupRevealed(visibility::own, 0, p.index, true);
        grants.types.resize(1);
        auto& type = grants.types[0];
        type.hash = init::MakeHash("UNIT_ARCHAEOLOGIST");
        type.archaeologist = true;
        type.formation_class = init::MakeHash("FORMATION_CLASS_CIVILIAN");
        type.base_moves = 2;
        auto& player = grants.State(0);
        player.units.emplace(actor, StartingUnit{0, 0, actor});
        player.movement.units.try_emplace(actor);
        grants.InitializeUnit(unit());
        grants.CreateFormation(unit());
        unit().operations.location = site;
        unit().home_city = capital;
        unit().home_building = 0;
        player.formation_locations.at(*moving().formation) = site;
        grants.occupants.AddUnit({0, actor}, site, 0, map);
        grants.layer_zero_counts[p.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        defs.terrains = {{100}};
        defs.resources = {{init::MakeHash("RESOURCE_SHIPWRECK"), py::artifact_class, "artifact"},
                          {init::MakeHash("RESOURCE_ANTIQUITY_SITE"), py::artifact_class, "artifact"},
                          {123, py::artifact_class, "artifact"}};
        viewer.unlocked.resize(3);
        yields.players.slots[0] = {0, &viewer};
        tile.terrain = 0;
        tile.resource = 1;
        build.tiles[p.index].resource_count = 1;
        harvest.resource_count = harvest.land_resource_count = {0, 1, 0};
        rules.definitions = {{artifact}, {artifact}, {artifact}, {artifact}, {4}, {artifact}};
        rules.definitions[0].era = 0;
        rules.definitions[1].era = rules.definitions[2].era = rules.definitions[4].era = 1;
        rules.definitions[3].era = 2;
        w.units[0] = std::span(&state, 1);
        w.WriteRecord(9, adjacent, 1, 0, 2, 1);
        w.WriteRecord(5, site, 3, 0, 4, 1);
        w.unit_name = [](const StartingUnit& u) { return u.id == actor ? "Name" : ""; };
        context.map = &map;
        context.visible_to_any_human = [](PlotCoord) { return true; };
        registry.RegisterAvailable({.archaeology = &w});
        registry.Bind(context);
        gameplay.Initialize(2);
    }

    init::GrantPlayer& roster() { return grants.players.at(0); }
    StartingUnit& unit() { return roster().units.at(actor); }
    movement::Unit& moving() { return roster().movement.units.at(actor); }
    ops::Manager manager() { return {moving(), unit().operations, &cache, context, *this}; }
    ops::Result execute() {
        auto m = manager();
        ops::FormationState group{roster().movement.formations.at(*moving().formation), site,
                                  [&](Hash member) { return member == actor ? &m : nullptr; }};
        m.formation = &group;
        ops::Request request;
        check(registry.MakeRequest(operation, {}, request), "extraction request");
        return m.Execute(request);
    }

    void Send(Id id, Hash unit, ops::Event event) override {
        check(id == 0 && unit == actor, "event actor");
        events.push_back(event);
        if (event.type == ops::EventType::started) trace += "started ";
        if (event.type == ops::EventType(archaeology_changed)) trace += "changed ";
        if (event.type == ops::EventType(0xc1300ee7)) trace += "removed ";
    }
    void ReportOperation(Id, Hash) override { trace += "report "; }
    void Send(movement::Event) override {}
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
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

void registration() {
    Fixture f;
    const auto handler = ExtractArtifact::Create(f.w);
    check(ExtractArtifact::GetOperationHash() == operation && handler->GetHash() == operation &&
          f.extract.GetHash() == operation && &handler->world == &f.w, "constructor and factory");
    unit_operations::Definitions empty{{}};
    Registry unavailable{empty};
    ops::Request request;
    check(!Register(unavailable, f.w) && ExtractArtifact::GetOperationType(unavailable) == -1 &&
          !unavailable.MakeRequest(operation, {}, request), "missing definition");
    Registry registry{f.rows};
    check(Register(registry, f.w) && ExtractArtifact::GetOperationType(registry) == 1,
          "definition collection ID");
    namespace key = unit_operations::key;
    check(registry.MakeRequest(operation, {{key::directive, 8}, {key::flags, 42}, {key::x, 7}}, request)
          && request.runtime_id == 1 && request.directive == 8 && request.flags == 42 && !request.parameters,
          "base request ignores target and has no parameters");
}

void unit_state() {
    Unit state{actor, capital, 5, -1, -1, false};
    check(state.GetHomeCityID() == capital && state.GetHomeBuilding() == 5, "home references");
    state.SetArtifactIndex(12);
    state.SetGreatWorkIndex(101);
    state.SetChoosingArtifact(true);
    state.SetCanExtractSeaArtifacts(true);
    check(state.GetArtifactIndex() == 12 && state.GetGreatWorkIndex() == 101 &&
          state.IsChoosingArtifact() && state.IsCanExtractSeaArtifacts(), "independent unit fields");
    AdjustUnitExtractSeaArtifacts effect;
    check(effect.Initialize(true) && effect.Apply(state) && state.IsCanExtractSeaArtifacts() &&
          effect.Remove(state) && !state.IsCanExtractSeaArtifacts(), "remove writes inverse");
    check(effect.Initialize({}) && effect.Apply(state) && !state.IsCanExtractSeaArtifacts() &&
          effect.Remove(state) && state.IsCanExtractSeaArtifacts(), "missing Extract defaults false");
}

void eligibility() {
    Fixture f;
    auto m = f.manager();
    auto allows = [&](bool visible = false) { return f.extract.CanStart(m, {}, site, visible); };
    check(allows() && allows(true), "land admission");
    f.unit().type = 9;
    check(!allows(), "absent unit definition");
    f.unit().type = 0;
    f.grants.types[0].archaeologist = false;
    check(!allows(true), "wrong unit");
    f.grants.types[0].archaeologist = true;
    f.state.artifact = 0;
    check(!allows() && !allows(true), "pending record zero");
    f.state.artifact = -2;
    f.state.choosing = true;
    f.state.work = 3;
    f.moving().remaining_q8 = 0;
    check(allows(), "only signed artifact index gates the unit after type");
    f.tile.resource = 2;
    check(!allows(), "resource class alone insufficient");
    f.tile.resource = -1;
    check(!allows() && !f.extract.CanStart(m, {}, {}, false) &&
          !f.extract.CanStart(m, {}, adjacent, false), "absent site");
    auto& other = f.yields.plots.at(f.map.GetPlotIndex(adjacent));
    other.resource = 0;
    check(!f.extract.CanStart(m, {}, adjacent, true), "sea disabled in visible check");
    f.state.SetCanExtractSeaArtifacts(true);
    check(f.extract.CanStart(m, {}, adjacent, false) && !allows(), "supplied plot controls admission");
    check(f.gameplay.calls == 0 && f.culture.works.empty() && f.events.empty(), "read-only admission");
}

void records() {
    Fixture f;
    Record sample{11, site, 19, 3, 23, 5};
    check(sample.type == 11 && sample.location == site && sample.first_player == 19 &&
          sample.first_era == 3 && sample.second_player == 23 && sample.second_era == 5, "record fields");
    f.w.WriteRecord(2, site, 1, 2, 3, 4);
    const auto& list = f.w.GetArchaeologyList();
    check(&list == &f.w.records && list.size() == 3 && list.back().type == 2 &&
          f.w.GetObjectAtPlot(f.p.index) == 1 && f.w.GetObjectAtPlot(0) == -1, "first matching record");
    check(&f.w.GetGreatWorks() == &f.culture.works, "live work list");
    f.w.work_indices = {{1, 2}, {0x20003, 4}};
    check(f.w.FindGreatWork(1) == 1 && f.w.FindGreatWork(0x20003) == 4 &&
          f.w.FindGreatWork(0xffff) == -1, "index wins over hash");
    f.w.plot_override[f.p.index] = 0x20003;
    check(f.w.AssignArtifactType(f.p) == 4 && f.gameplay.calls == 0, "override ignores object and era");
    f.w.records.clear();
    check(f.w.AssignArtifactType(f.p) == -1 && f.gameplay.calls == 0, "override requires record");
}

void selection() {
    Fixture f;
    auto& rng = f.gameplay;
    const Id choices[]{6, 8};
    check(ChooseAtRandom(choices, rng) == 8 && rng.seed == 2207042835u && rng.calls == 1,
          "uniform vector selection");
    rng.Initialize(2);
    f.w.plot_override[f.p.index] = 0xdeadbeef;
    check(f.w.AssignArtifactType(f.p) == 2 && rng.seed == 2207042835u && rng.calls == 1,
          "invalid override falls through to earlier chronological era and collection order");
    f.culture.works.emplace_back(2, 11, "", 1);
    f.culture.works.emplace_back(-1, 11, "", 1);
    f.culture.works.emplace_back(0, 11, "", 1);
    check(f.w.AssignArtifactType(f.p) == 1 && rng.calls == 2, "unique least common still draws");
    f.culture.works.emplace_back(1, 1, "", 2);
    f.culture.works.emplace_back(1, 2, "", 3);
    check(f.w.AssignArtifactType(f.p) == 2 && rng.calls == 3, "minimum above zero spans players");
    auto& record = f.w.records[1];
    record.second_era = 2;
    check(f.w.AssignArtifactType(f.p) == 3 && rng.calls == 4, "equal chronology chooses second");
    record.second_era = -1;
    check(f.w.AssignArtifactType(f.p) == 0 && rng.calls == 5, "absent era uses final chronology");
    record.first_era = 3;
    check(f.w.AssignArtifactType(f.p) == -1 && rng.calls == 5, "no valid matching era reference");
}

void create_work() {
    Fixture f;
    check(f.w.AddArtifactToArchaeologist(f.unit(), true, -1) == -1 && f.culture.works.empty(),
          "invalid type leaves unit alone");
    check(f.w.AddArtifactToArchaeologist(f.unit(), false, 1) == 0 && f.state.work == 0 &&
          f.state.artifact == 1 && !f.state.choosing, "second participant");
    const auto& work = f.culture.works[0];
    check(work.type == 1 && work.player == 4 && work.turn == 17 && work.name == "Name", "work fields");
    f.w.SetGreatWorkPlayer(0, 18);
    check(work.player == 18, "chosen provenance");
    f.w.records.clear();
    check(f.w.AddArtifactToArchaeologist(f.unit(), true, 1) == -1 && f.state.work == 0 &&
          f.culture.works.size() == 1, "creation resolves record again");
}

void start() {
    Fixture f;
    auto m = f.manager();
    f.tile.owner = 6;
    f.harvest.resource_removed = [&](const Plot& p, Id resource) {
        check(&p == &f.p && resource == 1 && f.tile.resource == -1 && !f.state.choosing, "remove first");
        f.trace += "site ";
    };
    f.w.notify = [&](Id id, Hash type) {
        check(!id && type == 0x6819cf98 && f.state.artifact == 1 && f.state.choosing &&
              f.state.work == -1 && !f.gameplay.calls, "notification before draw");
        f.trace += "notice ";
    };
    f.w.at_war = [&](Id owner, Id actor) {
        check(owner == 6 && actor == 0 && f.state.work == 0 && f.culture.works[0].player == 3,
              "initial provenance before diplomacy");
        f.trace += "war ";
        return false;
    };
    f.w.add_incursion = [&](Id owner, Id actor, Hash promise, Id turn) {
        check(owner == 6 && actor == 0 && promise == 0x1347b09f && turn == 17, "incursion");
        f.trace += "incursion ";
    };
    f.w.update_promise = [&](Id owner, Id actor, Hash promise) {
        check(owner == 6 && actor == 0 && promise == 0x1347b09f, "promise");
        f.trace += "promise ";
    };
    f.w.extracted = [&](StartingUnit& unit, const Plot& p, Id type) {
        check(&unit == &f.unit() && &p == &f.p && type == 2 && f.moving().CanMove(), "signal before finish");
        f.trace += "signal ";
    };
    ops::StartData data;
    f.extract.Start(m, {}, data);
    check(f.trace == "started site notice war incursion promise changed signal ", "ordered effects");
    check(f.events == std::vector<ops::Event>{{ops::EventType::started, operation, 0},
          {ops::EventType(0x9d4424f5)}} && data.remove && !data.action, "reports and start flags");
    check(!f.moving().CanMove() && f.gameplay.calls == 1 && f.gameplay.seed == 2207042835u &&
          f.harvest.resource_count[1] == 0 && f.harvest.land_resource_count[1] == 0 &&
          !f.build.tiles[f.p.index].resource_count && !f.unit().operations.delayed_death,
          "finish movement and consume deposit");
}

void missing_work() {
    Fixture f;
    f.tile.owner = 5;
    f.w.records.clear();
    f.w.at_war = [&](Id, Id) { f.trace += "war "; return true; };
    f.w.extracted = [&](StartingUnit&, const Plot&, Id) { f.trace += "unexpected "; };
    f.w.notify = [&](Id, Hash) { f.trace += "notice "; };
    auto m = f.manager();
    ops::StartData data;
    data.action = true;
    f.extract.Start(m, {}, data);
    check(f.trace == "started notice war changed " && f.state.choosing && f.state.artifact == -1 &&
          f.state.work == -1 && f.tile.resource == -1 && data.action && data.remove &&
          !f.moving().CanMove() && !f.gameplay.calls, "no record still starts and notifies");
}

void shipwreck() {
    Fixture f;
    f.defs.terrains[0].water = true;
    f.tile.resource = 0;
    f.harvest.resource_count = {1, 0, 0};
    f.harvest.land_resource_count = {0, 0, 0};
    f.harvest.reveal.UpdateRevealedAt(&f.p, 1000);
    check(f.sight.GetRevealedResourceType(1000, f.p.index) == 0, "visible shipwreck");
    f.state.SetCanExtractSeaArtifacts(true);
    f.w.plot_override[f.p.index] = 3;
    check(f.execute() == ops::Result::started && f.state.work == 0 && f.culture.works.at(0).type == 3 &&
          !f.gameplay.calls && f.harvest.resource_count[0] == 0 && !f.harvest.land_resource_count[0] &&
          f.sight.GetRevealedResourceType(1000, f.p.index) == -1, "sea extraction with override");
}

void museum() {
    Fixture f;
    City city{1, 0};
    CityBuildings buildings;
    identity::CulturalIdentity identity{city, 0, {2, 3}};
    relics::Buildings museum{identity, buildings};
    museum.works.push_back({0, {{5}, {5}}});
    f.w.buildings = [&](Id owner, Hash id) -> relics::Buildings& {
        check(owner == 0 && id == capital, "home lookup");
        return museum;
    };
    f.w.AddArtifactToBuilding(f.unit());
    check(museum.GetFreeSlot(0) == 0, "invalid work");
    f.w.AddArtifactToArchaeologist(f.unit(), true, 2);
    f.w.try_hero_artifact = [](StartingUnit&) { return true; };
    f.w.AddArtifactToBuilding(f.unit());
    check(museum.GetFreeSlot(0) == 0, "hero path handles work");
    f.w.try_hero_artifact = [](StartingUnit&) { return false; };
    f.culture.report = [&](relics::Report r) {
        check(r.unit == actor && r.player == 0 && r.city == identity.location && r.building == 0 &&
              r.work == 0 && museum.GetGreatWorkInSlot(0, 0) == 0, "report after insertion");
        f.trace += "placed ";
    };
    f.w.AddArtifactToBuilding(f.unit());
    check(identity.great_works == 1 && museum.GetFreeSlot(0) == 1, "first free home slot");
    museum.works[0].slots.pop_back();
    f.w.AddArtifactToBuilding(f.unit());
    check(f.trace == "placed ", "full building stops before reporting");
}

void queue_and_choice() {
    Fixture f;
    Unit ordered[]{{0x30000, 0, -1, 3, 4, true}, f.state};
    ordered[1].choosing = true;
    f.w.units[0] = ordered;
    check(f.w.GetNextExtractingArchaeologistID(0) == 0x30000, "first choosing in recycled slot order");
    f.w.units[0] = std::span(&f.state, 1);
    check(f.w.GetNextExtractingArchaeologistID(0) == init::none, "none choosing");
    f.tile.resource = 0;
    check(f.execute() == ops::Result::rejected_removed && f.unit().operations.queue.empty() &&
          f.tile.resource == 0 && f.gameplay.calls == 0 && !f.state.choosing, "reject through queue");
    f.tile.owner = 0;
    f.tile.resource = 1;
    check(f.execute() == ops::Result::started && f.unit().operations.queue.empty() &&
          f.w.GetNextExtractingArchaeologistID(0) == actor && f.gameplay.calls == 1, "queue to player choice");

    City city{1, 0};
    CityBuildings buildings;
    identity::CulturalIdentity identity{city, 0, {2, 3}};
    relics::Buildings museum{identity, buildings};
    museum.works.push_back({0, {{5}}});
    f.w.buildings = [&](Id, Hash) -> relics::Buildings& { return museum; };
    auto choices = f.w.Choices(0, f);
    po::Registry registry;
    po::Manager manager{registry, f, 0, true, true, true, false};
    manager.artifacts = &choices;
    po::Request request;
    check(manager.MakeRequest(po::Operation::choose_artifact_player, {{po::key::player_one, 4u}}, request),
          "player choice request");
    f.trace.clear();
    manager.Process(request);
    check(f.culture.works.at(0).player == 4 && museum.GetGreatWorkInSlot(0, 0) == 0 &&
          !f.state.choosing && f.state.artifact == -1 && f.state.work == -1 &&
          f.trace == "changed removed report " && f.unit().operations.delayed_death &&
          !f.unit().operations.location.IsValid() && f.gameplay.calls == 1, "choice fills museum and retires unit");
}

} // namespace

int main() {
    try {
        registration();
        unit_state();
        eligibility();
        records();
        selection();
        create_work();
        start();
        missing_work();
        shipwreck();
        museum();
        queue_and_choice();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
