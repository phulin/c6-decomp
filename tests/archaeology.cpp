#include "c6/archaeology.hpp"
#include "c6/capabilities.hpp"
#include "c6/culture_components.hpp"
#include "c6/eras.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/culture_operations.hpp"
#include "c6/definition/definition_era.hpp"
#include "c6/definition/definition_great_work.hpp"
#include "c6/training.hpp"
#include "c6/player_events.hpp"
#include "c6/unit_pillage.hpp"
#include "c6/wonders.hpp"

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
    Unit& state() { return unit().archaeology; }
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
        sight.effects.team_visibility = [](const TurnUnit&) { return false; };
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
        state().home_city = capital;
        state().home_building = 0;
        player.movement.formations.at(*moving().formation).location = site;
        grants.occupants.AddUnit({0, actor}, site, 0, map);
        grants.layer_zero_counts[p.index] = 1;
        cities.plots.resize(map.GetPlotCount());
        defs.terrains = {{100}};
        defs.resources = {{init::MakeHash("RESOURCE_SHIPWRECK"), py::artifact_class, "artifact"},
                          {init::MakeHash("RESOURCE_ANTIQUITY_SITE"), py::artifact_class, "artifact"},
                          {123, py::artifact_class, "artifact"}};
        viewer.unlocked = std::vector<bool>(3);
        yields.players.slots[0] = {0, &viewer};
        tile.terrain = 0;
        tile.resource = 1;
        build.tiles[p.index].resource_count = 1;
        harvest.resource_count = harvest.land_resource_count = {0, 1, 0};
        rules.definitions = {{artifact}, {artifact}, {artifact}, {artifact}, {4}, {artifact}};
        rules.definitions[0].era = 0;
        rules.definitions[1].era = rules.definitions[2].era = rules.definitions[4].era = 1;
        rules.definitions[3].era = 2;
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
    StartingUnit unit{0, 0, actor};
    auto& live = unit.archaeology;
    const auto& view = unit.GetArchaeology();
    live = {7, capital, 12, 9, 18, true, true};
    int calls = 0;
    live.unsubscribe_home = [&] {
        check(view.unit == actor && view.GetHomeBuilding() == -1 && !view.IsChoosingArtifact(),
              "unsubscribe after parent and field reset");
        ++calls;
    };
    live.Initialize(actor);
    check(&view == &live && view.GetHomeCityID() == init::none && view.GetArtifactIndex() == -1 &&
          view.GetGreatWorkIndex() == -1 && !view.IsCanExtractSeaArtifacts() && calls == 1,
          "unit owns the archaeology component");
    live.home_building = 33;
    live.Reset();
    check(view.unit == actor && view.home_building == -1 && calls == 1, "reset retains unit");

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

void home_lifecycle() {
    Unit state;
    check(state.unit == init::none && !state.unsubscribe_home, "unbound component");
    Unit source{actor, capital, 4, 6, 12, true, true};
    int released = 0;
    source.unsubscribe_home = [&] { ++released; };
    state.unsubscribe_home = [&] { released += 10; };
    auto& result = (state = std::move(source));
    check(&result == &state && source.unit == actor && source.home_city == capital &&
          !source.unsubscribe_home && state.unit == actor && state.home_city == capital &&
          state.home_building == 4 && state.artifact == 6 && state.work == 12 && state.choosing &&
          state.can_extract_sea && !released, "move copies fields and transfers handle without disconnect");
    state.Reset();
    source.Reset();
    check(released == 1, "only destination owns transferred handle");
    state.unsubscribe_home = [&] { ++released; };
    state = std::move(result);
    check(!state.unsubscribe_home && state.unit == actor && released == 1, "self move clears handle");
}

void home_destroyed() {
    Fixture f;
    unit_lifetime::Manager manager{f.cities};
    found_city::Record city{{0, capital}, f.roster().religion};
    auto& state = f.state();
    const unit_lifetime::Component host{0, 2, 0x10003};
    manager.pairings.AddChild(host, unit_lifetime::GetComponentID(f.unit()));
    state.OnHomeCityDestroyed(manager, &f.unit(), nullptr, 0, 5, false);
    state.OnHomeCityDestroyed(manager, nullptr, &city, 0, 5, false);
    city.key.owner = 1;
    state.OnHomeCityDestroyed(manager, &f.unit(), &city, 0, 5, false);
    city.key = {0, capital + 0x10000};
    state.OnHomeCityDestroyed(manager, &f.unit(), &city, 0, 5, false);
    city.key.id = capital;
    state.OnHomeCityDestroyed(manager, &f.unit(), &city, 1, 5, false);
    check(!f.unit().operations.delayed_death && f.unit().operations.location == site &&
          manager.pairings.GetNumChildren(host) == 1 && !f.gameplay.calls,
          "requires parent, city, matching owner, full ID and building");
    state.OnHomeCityDestroyed(manager, &f.unit(), &city, 0, -1, true);
    check(f.unit().operations.delayed_death && f.unit().health.delayed_death &&
          !f.unit().operations.location.IsValid() && state.home_city == capital &&
          state.home_building == 0 && manager.pairings.GetNumChildren(host) == 0 &&
          f.grants.occupants.GetUnits(site, 0).empty() && !f.gameplay.calls,
          "manager unlinks the archaeologist before delayed disposal");
}

void home_subscription() {
    Fixture f;
    components::Context context;
    components::XP2Game game{context, [](auto, auto) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    }};
    game.AddComponent(unit_lifetime::Manager::CreateComponent(f.cities), "Units");
    game.unit_manager_index = 0;
    f.game.components = &game;
    congress::Player congress;
    stats::Stats stats{f.roster().treasury, congress, {}, {}, {}};
    CityTraining training{f.grants, stats, 0, capital, site};
    found_city::Record city{{0, capital}, f.roster().religion};
    auto& signal = f.game.GetSignals().building_destroyed;
    training.SetHomeBuilding(f.unit(), 1);
    training.SetHomeBuilding(f.unit(), 2);
    check(!signal.Empty(), "trained archaeologist subscribes to live building events");
    city.districts.world = &f.cities;
    city.buildings.Initialize(city, 2);
    city.buildings.SetBuildingLocation(1, 27);
    city.buildings.RemoveBuilding(1);
    check(!f.unit().operations.delayed_death, "former building ignored");
    f.state().Reset();
    check(signal.Empty(), "reset releases replacement without stale subscriptions");
    CityTraining::SetHomeCityID(f.unit(), capital);
    training.SetHomeBuilding(f.unit(), 0);
    city.buildings.SetBuildingLocation(0, 28);
    city.buildings.RemoveBuilding(0);
    check(!city.buildings.HasBuilding(0) && f.unit().operations.delayed_death && !f.gameplay.calls,
          "home building removal reaches the unit manager");
    f.state().Reset();
    f.game.components = nullptr;
}

void activation() {
    using culture_operations::ActivationPlot;
    Fixture f;
    auto& state = f.state();
    auto& unit = f.unit();
    bool blocked = false;
    std::vector<Id> visits;
    f.grants.plot = [&](const StartingUnit&, const Plot& plot) {
        visits.push_back(plot.index);
        return init::PlacementPlot{.impassable = blocked};
    };
    check(!state.GetExtractArtifact(f.w, nullptr, &f.p) && !state.GetExtractArtifact(f.w, &unit, nullptr)
          && visits.empty(), "missing parent or plot skips placement");
    const auto allowed = [&] { return state.GetExtractArtifact(f.w, &unit, &f.p); };
    blocked = true;
    check(!allowed(), "placement veto");
    blocked = false;
    unit.type = 9;
    check(!allowed(), "missing definition");
    unit.type = 0;
    f.grants.types[0].archaeologist = false;
    check(!allowed(), "definition cannot extract");
    f.grants.types[0].archaeologist = true;
    state.artifact = 0;
    check(allowed(), "activation ignores pending choice");
    f.tile.resource = 2;
    check(!allowed(), "unrelated resource");
    f.tile.resource = 0;
    check(!allowed(), "shipwreck needs sea extraction");
    state.SetCanExtractSeaArtifacts(true);
    check(allowed(), "sea extraction enabled");
    for (Id index : {22, 43, 54}) {
        f.yields.plots.at(index).resource = 1;
        f.sight.SetGroupRevealed(visibility::own, 0, index, true);
    }
    f.yields.plots.at(45).resource = 1;
    std::vector<ActivationPlot> plots{ActivationPlot{999}};
    state.GetActivationPlots(f.w, unit, plots, 0);
    check(plots == std::vector{ActivationPlot{44}}, "zero radius replaces output with center");
    state.GetActivationPlots(f.w, unit, plots, 1);
    check(plots == std::vector{ActivationPlot{44}, ActivationPlot{54}, ActivationPlot{43}},
          "local activation uses center then ring order");
    visits.clear();
    state.GetActivationPlots(f.w, unit, plots);
    check(plots == std::vector{ActivationPlot{22}, ActivationPlot{43}, ActivationPlot{44}, ActivationPlot{54}} &&
          visits == std::vector<Id>{22, 43, 44, 54} && !f.gameplay.calls,
          "full map checks revealed plots in index order without draws");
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
    f.state().artifact = 0;
    check(!allows() && !allows(true), "pending record zero");
    f.state().artifact = -2;
    f.state().choosing = true;
    f.state().work = 3;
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
    f.state().SetCanExtractSeaArtifacts(true);
    check(f.extract.CanStart(m, {}, adjacent, false) && !allows(), "supplied plot controls admission");
    check(f.gameplay.calls == 0 && f.culture.works.empty() && f.events.empty(), "read-only admission");
}

void components_setup() {
    Fixture f;
    components::Context context;
    components::XP2Game game{context, [](auto, auto) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    }};
    f.game.components = &game;
    game.RegisterComponents();
    great_people::GreatPeople people;
    people.classes.resize(2);
    f.culture.works.emplace_back(0, 1, "", 1);
    game.RegisterComponent("Culture", [&] {
        auto c = std::make_unique<civics::GameCulture>();
        c->works = &f.culture;
        c->slot_index = [](Hash) { return -1; };
        c->object_index = [](Hash key) { return key == init::MakeHash("GREATWORKOBJECT_ARTIFACT") ? 4 : -1; };
        return c;
    });
    using Sites = components::GameArchaeologyComponent;
    const auto sites = game.archaeology_index;
    check(sites < game.factories.size() && game.factories[sites].name == "GameArchaeology" &&
          game.archaeology_hash == init::MakeHash("GameArchaeology") &&
          !Sites::Get(game) && !Sites::Edit(game), "archaeology slot before creation");
    Sites::RegisterComponent(game, "GameArchaeology", [&] { return Sites::CreateComponent(f.w); });
    using People = components::GreatPeopleComponent;
    const auto slot = game.great_people_index;
    check(slot < game.factories.size() && game.factories[slot].name == "GreatPeople" &&
          game.great_people_hash == init::MakeHash("GreatPeople") &&
          !People::Get(game) && !People::Edit(game), "registered slot before creation");
    People::RegisterComponent(game, "GreatPeople", [&] {
        return People::CreateComponent(f.game, people);
    });
    game.CreateComponents();
    check(game.archaeology_index == sites && Sites::Get(game) == &f.w && Sites::Edit(game) == &f.w,
          "replaced archaeology factory exposes the existing world");
    check(game.great_people_index == slot && People::Get(game) == &people && People::Edit(game) == &people &&
          !people.parent && people.present.empty(), "replaced factory binds the same manager before initialization");
    f.game.InitializeBaseComponents();
    check(f.w.records.empty() && f.culture.works.empty() && people.present.size() == 2 &&
          !f.game.GetSignals().game_era_changed.Empty() && !f.gameplay.calls,
          "ordered registered components initialize the shared worlds");
    f.w.WriteRecord(5, site, 3, 0, 4, 1);
    check(f.w.AssignArtifactType(f.p) == 4 && f.gameplay.calls == 1,
          "artifact selection uses the initialized object index");
    Registry operations{f.rows};
    operations.RegisterAvailable({.harvest = &f.harvest});
    const auto* handler = dynamic_cast<const ExtractArtifact*>(operations.GetHandlerFromHash(operation));
    check(handler && &handler->world == &f.w, "operation registration resolves archaeology from the game");
    auto manager = f.manager();
    ops::StartData data;
    World unrelated(f.harvest, f.culture, 4);
    bool rejected = false;
    try {
        ExtractArtifact(unrelated).Start(manager, {}, data);
    } catch (const std::logic_error&) {
        rejected = true;
    }
    check(rejected && !f.state().choosing && f.tile.resource == 1 && f.gameplay.calls == 1,
          "mismatched archaeology owner rejected before removing the deposit");
    handler->Start(manager, {}, data);
    check(data.remove && f.state().artifact == 0 && f.state().work == 0 && f.culture.works.at(0).type == 4 &&
          f.gameplay.calls == 2, "registered extraction reads initialized records and writes the shared culture");
    game.UninitializeComponents();
    check(f.w.records.empty() && f.game.GetSignals().game_era_changed.Empty(),
          "reverse shutdown clears sites and removes listeners");
}

void lifecycle() {
    Fixture f;
    World fresh(f.harvest, f.culture, artifact);
    check(fresh.records.empty() && !fresh.land_generated && !fresh.sea_generated && fresh.candidates.empty() &&
          fresh.usage.empty() && !f.gameplay.calls, "construction leaves usage unallocated");
    fresh.TrackPlayerUsage({}, 0);
    check(fresh.usage.size() == 64 && !fresh.GetPlayerCount(63), "tracking creates all player slots");
    auto& world = f.w;
    world.land_generated = world.sea_generated = true;
    world.DoTurn();
    check(world.records.size() == 2 && world.land_generated && world.sea_generated &&
          !f.gameplay.calls, "turn is inert");
    world.Initialize();
    check(world.records.empty() && !world.land_generated && !world.sea_generated &&
          f.tile.resource == 1 && !f.gameplay.calls, "initialize only resets records and flags");
    world.WriteRecord(5, site, 3, 0);
    world.sea_generated = true;
    world.Uninitialize();
    check(world.records.empty() && !world.sea_generated && f.tile.resource == 1, "shutdown resets");
    check(Site::HigherPriority({0, INT32_MAX, 2}, {1, INT32_MIN, 0}) &&
          !Site::HigherPriority({0, 3, 2}, {1, 3, 0}) &&
          !Site::HigherPriority({0, -1, 2}, {1, 1, 0}), "strict signed site priority");
}

void records() {
    Fixture f;
    Record empty;
    check(!empty.type && empty.location == PlotCoord::Default() && empty.first_player == -1 &&
          empty.first_era == -1 && empty.second_player == -1 && empty.second_era == -1, "record sentinels");
    Record sample{11, site, 19, 3, 23, 5};
    Record copy(sample);
    Record moved(std::move(copy));
    for (const auto* record : {&copy, &moved})
        check(record->type == 11 && record->location == site && record->first_player == 19 &&
              record->first_era == 3 && record->second_player == 23 && record->second_era == 5,
              "copy and move preserve all fields including the source");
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

void catalog() {
    namespace d = GameCore::Definition;
    Fixture f;
    GreatWorks works;
    check(!works.size() && !works.GetCount() && !works.At(0), "empty Great Work collection");
    d::Era era;
    era.m_CollectionIndex = 1;
    works.m_Definitions.push_back(nullptr);
    for (auto object : {0x1154169eu, 0xc90f3f41u, 0xc90f3f41u}) {
        auto row = std::make_unique<d::GreatWork>();
        row->m_CollectionIndex = works.size();
        row->m_GreatWorkTypeHash = 0x10000 + works.size();
        row->m_GreatWorkObjectTypeHash = object;
        row->m_EraReference = &era;
        works.m_DefinitionsByHash.push_back(row.get());
        works.m_Definitions.push_back(std::move(row));
    }
    check(works.size() == 4 && works.GetCount() == 4 && !works.At(0) && !works.At(4) &&
          !works.At(UINT32_MAX) && works.At(3) == works.m_DefinitionsByHash.back(), "indexed slots include holes");
    f.w.work_definitions = &works;
    f.culture.works.emplace_back(2, 1, "", 1);
    check(f.w.AssignArtifactType(f.p) == 3 && f.gameplay.calls == 1, "artifact hash, era and existing works");
    era.m_CollectionIndex = 3;
    check(f.w.AssignArtifactType(f.p) == -1 && f.gameplay.calls == 1, "live era reference excludes all rows");
    f.w.plot_override[f.p.index] = 0x10001;
    check(f.w.AssignArtifactType(f.p) == 1 && f.gameplay.calls == 1, "hash override uses the bound catalog");
}

void custom_sites() {
    Fixture f;
    auto& world = f.w;
    world.sea_generated = world.land_generated = true;
    world.TrackPlayerUsage({}, 0);
    world.usage[0] = 9;
    world.Reset();
    check(world.records.empty() && !world.sea_generated && !world.land_generated &&
          world.usage[0] == 9 && f.tile.resource == 1, "reset changes only records and generation flags");
    world.WriteRecord(5, adjacent, 8, 3);
    const auto& record = world.records[0];
    check(record.first_player == 8 && record.first_era == 3 && record.second_player == -1 &&
          record.second_era == -1, "single participant record");
    world.Reset();
    f.game.players[0].era = 2;
    check(!world.CreateCustomAntiquitySite(0, 0, site) &&
          !world.CreateCustomAntiquitySite(1, -1, site) &&
          !world.CreateCustomAntiquitySite(1, 0, init::invalid) && world.records.empty(),
          "invalid custom requests");
    f.harvest.SetResourceType(f.p, -1, 0);
    f.harvest.reveal.resource_revealed = [&](Id, Id resource) {
        if (resource == 1) check(world.GetObjectAtPlot(44) == 0, "record before revealed resource");
    };
    check(world.CreateCustomAntiquitySite(1, 0, site) && world.records.size() == 1 &&
          world.records[0].first_era == 2 && f.tile.resource == 1 &&
          f.harvest.resource_count[1] == 1 && !f.gameplay.calls, "land site without draw");
    f.defs.terrains[0].water = true;
    f.yields.plots.at(54).terrain = 0;
    check(world.CreateCustomAntiquitySite(1, 0, adjacent) && f.yields.plots[54].resource == 0 &&
          f.harvest.resource_count[0] == 1 && !f.harvest.land_resource_count[0], "water determines resource");
    f.defs.resources[0].hash = 1;
    check(!world.CreateCustomAntiquitySite(4, 0, site) && world.records.size() == 2, "unresolved resource");
}

void site_rules() {
    Fixture f;
    auto& w = f.w;
    auto& tile = f.tile;
    wonders::World lakes{f.build};
    w.landmasses = &lakes;
    check(!w.CanHaveAntiquitySite(44, true, false), "existing resource");
    tile.resource = -1;
    tile.improvement = 2;
    check(!w.CanHaveAntiquitySite(44, true, false), "improvement");
    tile.improvement = -1;
    py::DistrictState district{1};
    tile.district = &district;
    check(!w.CanHaveAntiquitySite(44, true, false), "district");
    tile.district = nullptr;
    tile.impassable = true;
    check(!w.CanHaveAntiquitySite(44, false, false), "blocked");
    tile.impassable = false;
    f.defs.features = {{123, true}};
    tile.feature = 0;
    check(!w.CanHaveAntiquitySite(44, true, false), "natural wonder");
    f.defs.features[0].natural_wonder = false;
    check(w.CanHaveAntiquitySite(44, true, false) && !w.CanHaveAntiquitySite(44, false, true), "land");
    f.defs.terrains[0].water = true;
    f.cities.plots[44].landmass = 2;
    f.cities.landmass_sizes[2] = 9;
    check(!w.CanHaveAntiquitySite(44, false, true) && w.CanHaveAntiquitySite(44, false, false),
          "lake exclusion only for sea");
    f.cities.landmass_sizes[2] = 10;
    check(w.CanHaveAntiquitySite(44, false, true) && !w.CanHaveAntiquitySite(44, true, false), "sea");
    w.terrain_priority = {7};
    w.feature_priority = {-1};
    check(w.GetAntiquitySitePriority(44) == 60 && !w.GetAntiquitySitePriority(43),
          "terrain, feature, index remainder, no route, neutral, occupied");
    std::vector<unit_pillage::Route> routes(f.map.GetPlotCount());
    routes[44].type = 2;
    w.routes = routes;
    tile.owner = 0;
    check(w.GetAntiquitySitePriority(44) == 20, "major and route");
    f.grants.layer_zero_counts.clear();
    tile.owner = 1;
    check(w.GetAntiquitySitePriority(44) == 20, "nonmajor and unoccupied");
    w.candidates.try_emplace(40, 40, 8, -1);
    check(w.HavePlot(40) && !w.HavePlot(49) && w.HaveAdjacentPlot(49) && !w.ClearWithinOneHex(49) &&
          !w.ClearWithinOneHex(40) && w.ClearWithinOneHex(44), "site spacing wraps horizontally");
}

void registered_history() {
    Fixture f;
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras eras{f.game, people, f.techs, f.civics, scores};
    capabilities::Manager caps;
    caps.Initialize(capabilities::Rules{{history::capability}});
    f.game.capability_manager = &caps;
    TrainingDistricts districts{f.map, {}};
    wonders::World terrain{f.build};
    teleport_operations::World lookup{terrain, districts};
    diplomacy::DiplomaticRelations relations{1};
    requirements::RelationQueries queries{relations, f.processor.turn, {}, [](Id) { return true; }};
    VariantKeys keys;
    components::Context context;
    components::XP2Game game{context, [](auto, auto) -> components::Factory {
        return [] { return std::make_unique<components::Component>(); };
    }};
    f.game.components = &game;
    history::Manager::RegisterComponent(game, "HistoryManager", [&] {
        return history::Manager::CreateComponent(eras, lookup, queries, keys);
    });
    game.CreateComponents();
    auto* manager = history::Manager::Edit(game);
    check(manager, "registered history owner");
    manager->Initialize();
    Moment moment{0xcc33031a, 0, site, {{0x4de4292b, 2}}};
    manager->definitions[moment.GetType()] = {};
    manager->HandleMoment(moment);
    f.w.Reset();
    const Site candidates[]{{f.p.index, 9, 0}};
    f.w.TrackPlayerUsage(candidates, 1);
    f.w.RecordSite(candidates[0], 1, 0);
    check(f.w.GetPlayerCount(0) == 1 && f.w.records.at(0).first_era == 2 &&
          f.w.records[0].type == 2 && !f.gameplay.calls, "site history reads a live registered camp");
    game.UninitializeComponents();
}

void site_history() {
    Fixture f;
    auto& w = f.w;
    w.Reset();
    const Moment moments[]{{0x9c51164c, 2, site, {{0x4de4292b, 3}, {0xa6fe45c4, 1},
                                                   {0x569de29b, 1}, {0x569de29b, 7}}},
                           {0xcc33031a, 1, adjacent}};
    w.history = moments;
    const Site candidates[]{{44, 9, 0}, {54, 5, 1}, {0, 2, -1}};
    check(candidates[0].plot == 44 && candidates[0].priority == 9 && candidates[0].moment == 0 &&
          moments[0].GetType() == 0x9c51164c && moments[0].GetActionPlot() == site &&
          moments[0].GetActingPlayerID() == 2 && moments[0].GetExtraData(0x569de29b) == 1 &&
          moments[1].GetExtraData(0xa6fe45c4) == -1, "first extra data and missing key");
    w.TrackPlayerUsage(candidates, 0);
    check(w.GetPlayerCount(1) == 1 && w.GetPlayerCount(2) == 1, "count tested after first record");
    w.TrackPlayerUsage(candidates, 3);
    check(w.GetPlayerCount(1) == 2 && w.GetPlayerCount(2) == 1, "usage reset and missing player skipped");
    f.game.lists.ever_alive = {1, 2, 0};
    f.game.players[1].location = f.game.players[2].location = site;
    f.game.players[0].location = {6, 4};
    check(w.GetBestFakePlayer(44, -1) == 2 && w.GetBestFakePlayer(44, 2) == 0,
          "distance plus double usage, first tie wins and exclusion");
    w.max_era = 2;
    w.RecordSite(candidates[0], 1, 0);
    const auto& row = w.records.at(0);
    check(row.type == 1 && row.location == site && row.first_player == 2 && row.first_era == 2 &&
          row.second_player == 1 && row.second_era == 1 && !f.gameplay.calls, "real moment and era cap");
    w.RecordSite(candidates[1], -1, 0);
    check(w.records.size() == 1, "absent resource skips record");
    check(w.GetRandomEra(3) == 1 && f.gameplay.seed == 2207042835u && f.gameplay.calls == 1,
          "chronology three has four zeros, three ones, two twos");
    f.gameplay.Initialize(3);
    f.game.players[2].era = 3;
    w.RecordSite({44, 4, -1}, 1, 0);
    const auto& generated = w.records.back();
    check(generated.first_player == 2 && generated.second_player == 0 && generated.type == 3 &&
          generated.first_era == 1 && generated.second_era == 1 && w.GetPlayerCount(2) == 2 &&
          w.GetPlayerCount(0) == 1 && f.gameplay.calls == 1 && f.gameplay.seed == 3310558080u,
          "generated participants share a single gameplay draw");
}

void generate_sites() {
    Fixture f;
    auto& w = f.w;
    w.Reset();
    f.harvest.SetResourceType(f.p, -1, 0);
    for (auto& tile : f.yields.plots) tile.impassable = true;
    for (Id plot : {12, 44, 46, 47, 78}) {
        auto& tile = f.yields.plots[plot];
        tile.terrain = 0;
        tile.impassable = false;
    }
    f.defs.terrains.push_back({102, true});
    f.yields.plots[78].terrain = 1;
    wonders::World lakes{f.build};
    w.landmasses = &lakes;
    w.terrain_priority = {5, 2};
    w.land_per_civ = 2;
    w.sea_per_civ = 1;
    f.game.lists.ever_majors = {0};
    const Moment moments[]{{0x4f0a785e, 4, {8, 7}}, {0xba979044, 1, site, {{0x4de4292b, 0}}},
                           {0xe1a9060b, 2, {7, 3}}, {0x9c51164c, 3, init::invalid}, {0, 5, {2, 1}}};
    w.history = moments;
    w.GenerateLandSites();
    check(w.land_generated && !w.sea_generated && w.records.size() == 2 && !w.HavePlot(12) &&
          w.candidates.at(44).priority == 5400 && w.records[0].type == 2 &&
          w.records[0].first_player == 2 && w.records[1].location == site &&
          w.records[1].first_player == 1 && w.GetPlayerCount(2) == 1 && !f.gameplay.calls,
          "history-only land pass sorts neighbor and exact priorities");
    w.GenerateAntiquitySites(false, 10);
    check(w.records.size() == 2, "once per domain");
    w.GenerateNavalSites();
    check(w.sea_generated && w.records.size() == 3 && w.records.back().type == 4 &&
          w.records.back().location == PlotCoord{8, 7} && f.yields.plots[78].resource == 0 &&
          w.GetPlayerCount(4) == 1 && !w.GetPlayerCount(2), "naval moment and reset usage");
    check(f.execute() == ops::Result::started && f.state().artifact == 1 && f.state().work == 0 &&
          f.culture.works.front().player == 1 && f.gameplay.calls == 1, "generated site to queued extraction");

    Fixture zero;
    zero.w.Reset();
    zero.harvest.SetResourceType(zero.p, -1, 0);
    zero.w.terrain_priority = {5};
    zero.w.history = std::span(moments).subspan(1, 1);
    zero.w.GenerateAntiquitySites(false, 0);
    check(zero.w.records.size() == 1 && zero.w.records.front().location == site && !zero.gameplay.calls,
          "zero limit still records first historical candidate");

    Fixture fallback;
    auto& other = fallback.w;
    other.Reset();
    fallback.game.lists.ever_alive = {0, 1};
    fallback.game.players[0].location = fallback.game.players[1].location = site;
    fallback.game.players[0].era = 3;
    for (auto& tile : fallback.yields.plots) tile.impassable = true;
    for (Id plot : {12, 13, 67}) {
        fallback.yields.plots[plot].terrain = 0;
        fallback.yields.plots[plot].impassable = false;
    }
    other.terrain_priority = {1};
    other.GenerateAntiquitySites(false, 1);
    check(other.records.size() == 1 && other.records.front().location == PlotCoord{7, 6} &&
          other.HavePlot(12) && !other.HavePlot(13) && fallback.gameplay.calls == 1,
          "full fallback scan before limit, earlier adjacent candidate reserves space");
    fallback.defs.resources[0].hash = 1;
    other.GenerateAntiquitySites(true, 1);
    check(other.sea_generated && other.records.size() == 1 && other.HavePlot(12),
          "mark generated before missing resource exit");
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
    check(f.w.AddArtifactToArchaeologist(f.unit(), false, 1) == 0 && f.state().work == 0 &&
          f.state().artifact == 1 && !f.state().choosing, "second participant");
    const auto& work = f.culture.works[0];
    check(work.type == 1 && work.player == 4 && work.turn == 17 && work.name == "Name", "work fields");
    f.w.SetGreatWorkPlayer(0, 18);
    check(work.player == 18, "chosen provenance");
    f.w.records.clear();
    check(f.w.AddArtifactToArchaeologist(f.unit(), true, 1) == -1 && f.state().work == 0 &&
          f.culture.works.size() == 1, "creation resolves record again");
}

void start() {
    Fixture f;
    auto m = f.manager();
    f.tile.owner = 6;
    f.sight.EditVisibility(0).SetGroupVisibilityCount(visibility::combined, 44, 1);
    f.harvest.resource_removed = [&](const Plot& p, Id resource) {
        check(&p == &f.p && resource == 1 && f.tile.resource == -1 && !f.state().choosing, "remove first");
        check(f.events.size() == 3, "both observer reports before resource removal");
        f.trace += "site ";
    };
    f.w.notify = [&](Id id, Hash type) {
        check(!id && type == 0x6819cf98 && f.state().artifact == 1 && f.state().choosing &&
              f.state().work == -1 && !f.gameplay.calls, "notification before draw");
        f.trace += "notice ";
    };
    f.w.at_war = [&](Id owner, Id actor) {
        check(owner == 6 && actor == 0 && f.state().work == 0 && f.culture.works[0].player == 3,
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
    auto release = f.game.GetSignals().artifact_extracted.Subscribe(
        [&](const StartingUnit* unit, const Plot* plot, Id type) {
            check(unit == &f.unit() && plot == &f.p && type == 2 && f.moving().CanMove(),
                  "live artifact event before movement finishes");
            f.trace += "artifact ";
        });
    f.w.extracted = [&](StartingUnit& unit, const Plot& p, Id type) {
        check(&unit == &f.unit() && &p == &f.p && type == 2 && f.moving().CanMove(), "signal before finish");
        f.trace += "signal ";
    };
    ops::StartData data;
    f.extract.Start(m, {}, data);
    release();
    check(f.trace == "started site notice war incursion promise changed artifact signal ", "ordered effects");
    check(f.events == std::vector<ops::Event>{{ops::EventType(0xb6b48d9c), 0, 4, 4},
          {ops::EventType::started, operation, 0}, {ops::EventType(0x981a9186), 0x438e7ea2},
          {ops::EventType(0x9d4424f5)}} && data.remove && !data.action, "reports and start flags");
    check(!f.moving().CanMove() && f.gameplay.calls == 1 && f.gameplay.seed == 2207042835u &&
          f.harvest.resource_count[1] == 0 && f.harvest.land_resource_count[1] == 0 &&
          !f.build.tiles[f.p.index].resource_count && !f.unit().operations.delayed_death,
          "finish movement and consume deposit");
}

void missing_work() {
    Fixture f;
    f.tile.owner = 5;
    f.game.local_observer = 1;
    f.processor.local_player = 0;
    f.w.records.clear();
    f.w.at_war = [&](Id, Id) { f.trace += "war "; return true; };
    f.w.extracted = [&](StartingUnit&, const Plot&, Id) { f.trace += "unexpected "; };
    f.w.notify = [&](Id, Hash) { f.trace += "notice "; };
    auto m = f.manager();
    ops::StartData data;
    data.action = true;
    f.extract.Start(m, {}, data);
    check(f.events == std::vector<ops::Event>{{ops::EventType::started, operation, 0},
          {ops::EventType(archaeology_changed)}}, "foreign observer and revealed but unseen site");
    check(f.trace == "started notice war changed " && f.state().choosing && f.state().artifact == -1 &&
          f.state().work == -1 && f.tile.resource == -1 && data.action && data.remove &&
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
    f.state().SetCanExtractSeaArtifacts(true);
    f.w.plot_override[f.p.index] = 3;
    check(f.execute() == ops::Result::started && f.state().work == 0 && f.culture.works.at(0).type == 3 &&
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
    const auto earlier = 0x30000u;
    auto& first = f.roster().units.emplace(earlier, StartingUnit{0, 0, earlier}).first->second;
    first.archaeology.choosing = f.state().choosing = true;
    check(f.w.GetNextExtractingArchaeologistID(0) == 0x30000, "first choosing in recycled slot order");
    f.roster().units.erase(earlier);
    f.state().choosing = false;
    check(f.w.GetNextExtractingArchaeologistID(0) == init::none, "none choosing");
    f.tile.resource = 0;
    check(f.execute() == ops::Result::rejected_removed && f.unit().operations.queue.empty() &&
          f.tile.resource == 0 && f.gameplay.calls == 0 && !f.state().choosing, "reject through queue");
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
          !f.state().choosing && f.state().artifact == -1 && f.state().work == -1 &&
          f.trace == "changed removed report " && f.unit().operations.delayed_death &&
          !f.unit().operations.location.IsValid() && f.gameplay.calls == 1, "choice fills museum and retires unit");
}

} // namespace

int main() {
    try {
        registration();
        unit_state();
        home_lifecycle();
        home_destroyed();
        home_subscription();
        activation();
        eligibility();
        components_setup();
        lifecycle();
        records();
        catalog();
        custom_sites();
        site_rules();
        registered_history();
        site_history();
        generate_sites();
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

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>
// XP2 test 0x2246c90
void test_0x2246c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2246c90";
}
// XP2 test 0x2248ef0
void test_0x2248ef0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2248ef0";
}
// XP2 test 0x22a1780
void test_0x22a1780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a1780";
}
// XP2 test 0x22d8810
void test_0x22d8810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d8810";
}
// XP2 test 0x22d8860
void test_0x22d8860() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22d8860";
}
// XP2 test 0x2296430
void test_0x2296430() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2296430";
}
// XP2 test 0x264cce0
void test_0x264cce0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x264cce0";
}
// XP2 test 0x2296440
void test_0x2296440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2296440";
}
// XP2 test 0x264ccf0
void test_0x264ccf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x264ccf0";
}
// XP2 test 0x22960b0
void test_0x22960b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22960b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::ArchaeologicalRecord
// XP2 test 0x295ec30
void test_0x295ec30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295ec30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Archaeology
// XP2 test 0x29614c0
void test_0x29614c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29614c0";
}
// XP2 test 0x2961520
void test_0x2961520() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2961520";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ExtractArtifact
// XP2 test 0x2d9dd40
void test_0x2d9dd40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d9dd40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExtractSeaArtifacts
// XP2 test 0x2432f70
void test_0x2432f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2432f70";
}
// XP2 test 0x24b8d10
void test_0x24b8d10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24b8d10";
}
// XP2 test 0x2357680
void test_0x2357680() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357680";
}
// XP2 test 0x2357690
void test_0x2357690() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2357690";
}
#endif // XP2 scaffold
