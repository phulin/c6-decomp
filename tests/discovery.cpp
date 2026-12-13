#include "c6/discovery.hpp"
#include "c6/contact.hpp"
#include "c6/relics.hpp"
#include "c6/capabilities.hpp"
#include "c6/npc.hpp"
#include "c6/resource_reveal.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
namespace init = c6::initialization;
using init::Id;
using init::Hash;
using visibility::State;
constexpr PlotCoord site{1, 1};
constexpr Id index = 5;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture : init::Effects, religion::FaithEffects, movement::Reporter {
    init::Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{4, 3, false, false};
    init::Initializer game{config, processor, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    init::StartingGrants units{game, techs, culture, policies, faith, *this, *this};
    plot_yield::Definitions defs{};
    plot_yield::Rules tiles{map, defs};
    visibility::Manager sight{game};
    visibility::Discovery rules{units, tiles, 2};

    Fixture() {
        defs.features = {{1}, {2, true}};
        defs.improvements = {{5}, {6, {}, {}, {}, 0, 0, true, true}};
        units.types = {{.hash = 0x3000}, {.hash = 0x4000}, {.hash = 0x5000}};
        game.grants = &units;
        game.visibility = &sight;
        sight.discovery = &rules;
        game.InitializePlayerManager();
        for (Id id : {3, 0, 1}) {
            config.slots[id] = init::Slot{1, 2, 3, id == 3 ? init::barbarian : init::major};
            game.ManagerInitializePlayer(id, 0);
            units.State(id);
        }
        sight.Initialize(4, 3, false, false);
    }

    NotificationTarget add(Id owner, Hash type, Id layer) {
        auto& unit = *units.Create(owner, type);
        unit.operations.location = site;
        units.occupants.AddUnit({owner, unit.id}, site, layer, map);
        return {static_cast<std::int16_t>(owner), 0, unit.id};
    }

    void Run(init::Step, Id, Id) override {}
    bool AIActive() const override { return false; }
    Hash ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const init::RandomAgenda&, Id) override {}
    init::Script ResolveScriptPath() override { return init::Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(init::Error, Hash) override {}
    void Send(movement::Event) override {}
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id) override {}
    void Report(Id, religion::FaithReport) override {}
};

void memory() {
    Fixture f;
    auto& p = f.game.players[0];
    p.SetHasFoundContinent(1, true);
    p.SetHasFoundContinent(2, true);
    p.SetRevealedFeature(0, true);
    p.SetRevealedFeature(-2, true);
    p.SetHasEncountered(2, true);
    p.SetHasCircumnavigatedWorld(true);
    check(p.HasFoundContinent(1) && !p.HasFoundContinent(2) && !p.HasFoundContinent(-1) &&
          p.GetRevealedFeature(0) && !p.GetRevealedFeature(-2) && !p.GetRevealedFeature(2) &&
          p.HasEncountered(2) && !p.HasEncountered(1) && p.HasCircumnavigatedWorld(),
          "definition-sized discovery flags");
    p.SetHasFoundContinent(1, false);
    p.SetRevealedFeature(0, false);
    p.SetHasEncountered(2, false);
    p.SetHasCircumnavigatedWorld(false);
    check(!p.HasFoundContinent(1) && !p.GetRevealedFeature(0) && !p.HasEncountered(2) &&
          !p.HasCircumnavigatedWorld(), "clear independent discoveries");
    auto& tile = f.tiles.plots[index];
    tile.continent = 1;
    check(tile.GetContinentType() == 1 && !tile.IsGoodyNotify(f.defs), "no improvement");
    tile.improvement = 1;
    check(tile.IsGoodyNotify(f.defs), "notifiable village");
    f.defs.improvements[1].goody = false;
    check(!tile.IsGoodyNotify(f.defs), "notification flag alone is insufficient");
    f.defs.improvements[1].goody = true;
    f.defs.improvements[1].goody_notify = false;
    check(!tile.IsGoodyNotify(f.defs), "silent village");
    p.SetHasEncountered(0, true);
    f.units.types.resize(4);
    f.defs.features.resize(3);
    f.defs.terrains.resize(5);
    f.rules.continent_count = 1;
    check(p.Reset() && p.encountered_units == std::vector<bool>(4) &&
          p.revealed_features == std::vector<bool>(3) && p.found_continents == std::vector<bool>(1) &&
          p.terrain_work_impassable == std::vector<Id>(5) && !f.gameplay.calls && !f.map_random.calls,
          "reset sizes discovery memory from live definitions");
}

void units() {
    Fixture f;
    auto& grid = f.units.occupants;
    auto a = f.add(1, 0x3000, 17);
    auto b = f.add(3, 0x4000, 2);
    check(grid.GetLayerCount() == 2 && grid.GetUnitsByIndex(site, 0).front().owner == 1 &&
          grid.GetUnitsByIndex(1, 1, 1).front().owner == 3 && grid.GetUnitsByIndex(site, 17).empty() &&
          grid.GetUnitsByIndex(0, 1, 0).empty() && grid.GetUnitsByIndex(site, -1).empty(),
          "layers use insertion order, independent of layer ID");
    check(!visibility::no_source.IsValid() && !NotificationTarget{0, 1, UINT32_MAX}.IsValid() &&
          a.IsValid() && !f.rules.GetUnit({2, 0, a.id}) && !f.rules.GetUnit({1, 0, 5}),
          "source validation and lookup");
    auto unit = f.rules.GetUnit(a);
    check(unit && unit->location == site && unit->health.id == a.id, "resolved unit");
    std::string trace;
    f.rules.encountered = [&](Id id, Id type) {
        check(f.game.players[id].HasEncountered(type), "set before signal");
        trace += 'E';
    };
    f.rules.clans_active = true;
    f.rules.clan_sighting = [&](const TurnUnit& u, const Map::Plot& plot) {
        check(u.health.owner == 1 && plot.index == 7, "clan location uses origin");
        trace += 'C';
    };
    f.rules.ViewUnit(-1, *unit);
    f.rules.ViewUnit(0, *unit);
    f.rules.ViewUnit(0, *unit, 7, false);
    f.rules.ViewUnit(3, *unit, -1, true);
    f.rules.ViewUnit(3, *unit, 7, false);
    f.rules.ViewUnit(3, *f.rules.GetUnit(b), 7, true);
    check(trace == "EECE", "encounter once per type and player, repeat clan sighting");
}

void contents() {
    Fixture f;
    auto& p = f.game.players[0];
    auto& tile = f.tiles.plots[index];
    auto& rules = f.rules;
    auto& faith = f.units.State(0).religion;
    faith.natural_wonder_relic = 3;
    p.capital = PlotCoord{2, 0};
    tile.feature = tile.improvement = tile.continent = 1;
    const auto source = f.add(0, 0x3000, 8);
    f.add(1, 0x5000, 8);
    f.units.occupants.AddUnit({1, 77}, site, 8, f.map);
    f.add(3, 0x4000, 1);
    std::string trace;
    rules.view_plot = [&](Id, const Map::Plot*, Id, bool, State, NotificationTarget) { trace += 'P'; };
    rules.view_unit = [&](Id, const TurnUnit* unit, const Map::Plot*, Id origin, bool, NotificationTarget) {
        check(origin == 7, "unit revealed by origin");
        trace += char('0' + unit->type);
    };
    rules.encountered = [&](Id, Id) { trace += 'E'; };
    rules.found_continent = [&](Id, Id id) {
        check(p.HasFoundContinent(id), "continent visible during signal");
        trace += 'C';
    };
    rules.unit_continent = [&](const TurnUnit& u, Id id) {
        check(u.health.id == source.id && id == 1, "source and continent");
        trace += 'c';
    };
    rules.notify = [&](Id, Hash hash, PlotCoord) {
        if (hash == 0x342afde6) trace += 'N';
        else if (hash == 0xe5cc5a74) trace += 'G';
        else if (hash == 0xb1c06f51) trace += 'W';
        else throw std::runtime_error("unexpected notification");
    };
    rules.found_wonder = [&](Id, Id feature, PlotCoord plot) {
        check(p.GetRevealedFeature(feature) && plot == site, "wonder visible during signal");
        trace += 'F';
    };
    rules.unit_wonder = [&](const TurnUnit&, Id, PlotCoord) { trace += 'f'; };
    rules.create_relic = [&](Id, PlotCoord location, Hash reason) {
        check(location == *p.capital && reason == 0x28c7ddf5, "relic at capital");
        trace += 'R';
        faith.natural_wonder_relic = 2;
    };
    f.sight.ViewPlotContents(0, index, 7, true, State::unknown, source);
    check(trace == "P", "unknown plot reaches diplomacy alone");
    trace.clear();
    f.sight.ChangeVisibilityCount(0, index, 0, -1, false, false, 7, 1, source);
    check(trace == "PGFfWRR" && !p.HasFoundContinent(1) && faith.GetNaturalWonderRelic() == 2,
          "zero-delta revelation discovers wonder, reads changing relic award");
    trace.clear();
    f.sight.ChangeVisibilityCount(0, index, 1, -1, false, false, 7, 1, source);
    check(trace == "P2E1ECcN" && !p.HasEncountered(0), "foreign units precede continent");
    trace.clear();
    f.sight.ViewPlotContents(0, index, 7, true, State::visible, source);
    check(trace == "P21G" && !f.gameplay.calls, "repeat sightings skip discovered types");
}

void first_contact() {
    enum Scenario { territory_revealed, unit_revealed, unit_arrives, scout_moves };
    for (auto scenario : {territory_revealed, unit_revealed, unit_arrives, scout_moves}) {
        const bool territory = scenario == territory_revealed;
        Fixture f;
        f.config.game_mode = 0xe9685ee7;
        f.config.slots[0].SetAsHuman();
        f.processor.players[0].human = true;
        diplomacy::Manager sessions;
        diplomacy::DiplomaticRelations relations{4};
        diplomacy::PlayerDiplomacy people[4];
        contact::Manager contacts{f.game, relations, sessions, 6, &f.sight};
        for (Id id : f.game.allocation) {
            auto& person = people[id];
            person.player = id;
            person.manager = &sessions;
            relations.players[id] = &person;
            sessions.players[id].ai = !f.config.slots[id].IsHuman();
            sessions.players[id].major = f.config.slots[id].IsMajor();
        }
        sessions.ever_alive = f.game.lists.ever_alive;
        sessions.local_player = 0;
        contacts.owner = [&](const Map::Plot& plot) { return f.tiles.plots.at(plot.index).owner; };
        f.rules.contacts = &contacts;
        int encounters = 0, meetings = 0;
        contacts.players_met = [&](Id first, Id second) {
            check(first == 0 && second == 1 && sessions.open.size() == 1, "human meets AI");
            ++meetings;
        };
        f.rules.encountered = [&](Id viewer, Id type) {
            check(viewer == 0 && type == 1 && people[0].HasMet(1, relations) &&
                  people[1].HasMet(0, relations) && meetings == 1, "meeting before unit encounter");
            ++encounters;
        };
        if (territory) f.tiles.plots[index].owner = 0;
        else if (scenario != unit_arrives) f.add(1, 0x4000, 7);
        const Id viewer = territory ? 1 : 0;
        f.sight.ChangeVisibilityCount(viewer, index, 0);
        check(meetings == int(territory) && !encounters, "revealed territory but hidden units");
        unit_sight::Manager vision{f.units, f.tiles, f.sight};
        if (scenario == scout_moves) {
            f.units.unit_sight = &vision;
            f.units.types[0].sight = 1;
            f.units.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
            auto& scout = *f.units.Create(0, 0x3000);
            check(f.units.Set(scout, {3, 1}, false) && !meetings &&
                  f.units.Set(scout, {2, 1}, false) && meetings == 1 && encounters == 1 &&
                  scout.vision.plots.front().plot == 6 &&
                  f.sight.GetVisibility(0).GetVisibilityCount(7) == 1,
                  "live radius after placement and moving one tile, overlap stays visible once");
        } else f.sight.ChangeVisibilityCount(viewer, index, 1);
        if (scenario == unit_arrives) {
            f.units.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
            auto& unit = *f.units.Create(1, 0x4000);
            check(!meetings && f.units.Set(unit, {0, 1}, false) == 1 && !meetings &&
                  f.units.Set(unit, site, false) == 1 && meetings == 1 && encounters == 1,
                  "entering existing sight dispatches diplomacy before the unit encounter");
        }
        f.sight.ChangeVisibilityCount(viewer, index, -1);
        f.sight.ChangeVisibilityCount(viewer, index, 1);
        check(meetings == 1 && encounters == int(!territory) && sessions.open.size() == 1 &&
              sessions.open.front().pending.size() == 1, "one meeting on repeated sight");
        const auto& statement = sessions.open.front().pending.front();
        check(statement.from == 1 && statement.to == 0 && statement.type == 3600420322u &&
              statement.subtype == 3069842052u && !f.gameplay.calls && !f.map_random.calls,
              "first meeting statement without random draws");
    }
}

void wonder_relic() {
    Fixture f;
    auto& faith = f.units.State(0).religion;
    faith.natural_wonder_relic = 2;
    f.game.players[0].capital = PlotCoord{2, 0};
    f.tiles.plots[index].feature = 1;
    f.tiles.plots[6].feature = 1;
    relics::Rules rules{4, {0}, {{4}, {4}}, {{8, 4}}};
    rules.buildings.resize(1);
    relics::Culture culture{f.gameplay, rules, 5};
    City city{1, 0};
    identity::CulturalIdentity capital{city, 0, *f.game.players[0].capital};
    CityBuildings buildings{{{2}}};
    relics::Buildings sites[]{{capital, buildings, {{0, {{8}}}}}};
    relics::Player recipient{faith, f.map, culture, sites};
    f.rules.relic_players[0] = &recipient;
    f.gameplay.Initialize(3);
    f.sight.ChangeVisibilityCount(0, index, 0);
    check(culture.works.size() == 1 && culture.works[0].name == "LOC_NATURAL_WONDER_NAME" &&
          culture.works[0].player == 0 && culture.works[0].turn == 5 &&
          sites[0].GetGreatWorkInSlot(0, 0) == 0 && capital.great_works == 1 &&
          f.gameplay.calls == 1 && !f.map_random.calls, "one slot available for two wonder relics");
    sites[0].works[0].slots.push_back({8});
    f.sight.ChangeVisibilityCount(0, 6, 1);
    check(culture.works.size() == 1 && f.gameplay.calls == 1,
          "second wonder tile cannot grant a duplicate award");
}

void incite_targets() {
    InciteTargets weights{{2, 1}, {3, 2}, {0, 2}};
    check(HigherInciteWeight(weights[1], weights[0]) && !HigherInciteWeight(weights[2], weights[1]),
          "signed descending weights and stable ties");
    StableSortItems(weights);
    check(weights == InciteTargets{{3, 2}, {0, 2}, {2, 1}}, "stable order");
    BarbarianTribe tribe;
    tribe.incite_targets = weights;
    tribe.AddInciteTarget(2);
    tribe.AddInciteTarget(2);
    tribe.AddInciteTarget(1);
    tribe.AddInciteTarget(3);
    auto copied = tribe.GetInciteTargets();
    check(copied == InciteTargets{{2, 3}, {3, 3}, {0, 2}, {1, 1}}, "ties keep latest ranking");
    copied.clear();
    check(tribe.incite_targets.size() == 4, "target snapshot");
    diplomacy::DiplomaticRelations relations{5};
    diplomacy::PlayerDiplomacy people[4];
    for (int id = 0; id < 4; ++id) {
        people[id].player = id;
        relations.players[id] = &people[id];
    }
    check(tribe.GetAvailableInciteTargetsForPlayer(-1, relations).empty() &&
          tribe.GetAvailableInciteTargetsForPlayer(4, relations).empty() &&
          tribe.SelectInciteTarget(0, relations) == -1, "absent player and unmet targets");
    relations.SetHasMet(2, 1, 1);
    relations.SetHasMet(2, 3, 1);
    check(tribe.GetAvailableInciteTargetsForPlayer(2, relations) == InciteTargets{{3, 3}, {1, 1}} &&
          tribe.SelectInciteTarget(2, relations) == 3, "exclude self, retain known targets in rank order");
}

void clan_movement() {
    Fixture f;
    const std::vector<NpcUnitDefinition> definitions;
    NpcPlayer barbarian{3, f.tiles, definitions};
    BarbarianManager manager;
    manager.player = &barbarian;
    manager.improvement = 0;
    manager.tribes.resize(3);
    auto& tribe = manager.tribes[1];
    auto* camp = f.map.GetPlot(6);
    tribe.camp = manager.tribes[2].camp = camp->location;
    f.tiles.plots[6].improvement = 0;
    const auto& reader = manager;
    check(manager.GetPlayer() == &barbarian && !manager.IsPlotBarbarianCamp(nullptr) &&
          !manager.IsPlotBarbarianCamp(f.map.GetPlot(index)) && manager.IsPlotBarbarianCamp(camp),
          "match current camp improvement");
    check(manager.EditTribe(1) == &tribe && manager.GetTribe(1) == &tribe && reader.GetTribe(1) == &tribe &&
          !manager.EditTribe(-1) && !manager.GetTribe(3) && !reader.GetTribe(-1), "tribe slot range");
    check(tribe.GetCampLocation() == camp->location &&
          reader.GetTribeByCampLocation(camp->location) == &tribe &&
          manager.GetTribeByCampLocation(camp->location) == &tribe &&
          manager.EditTribeByCampLocation(camp->location) == &tribe &&
          !manager.EditTribeByCampLocation(init::invalid) && !reader.GetTribeByCampLocation(init::invalid) &&
          !manager.GetTribeByCampLocation(site), "first matching camp, regardless of alive flag");
    capabilities::Manager caps;
    f.game.capability_manager = &caps;
    f.rules.barbarians = &manager;
    f.rules.clans_active = true;
    auto foreign = f.rules.GetUnit(f.add(1, 0x4000, 3));
    const auto local = f.add(3, 0x3000, 2);
    auto own = f.rules.GetUnit(local);
    check(!Clans::IsActive(caps), "empty capabilities override");
    f.rules.UnitMoved(*foreign, init::invalid);
    check(tribe.incite_targets.empty(), "clan mode inactive");
    caps.Initialize(capabilities::Rules{{0x6e293fcc}});
    check(Clans::IsActive(caps), "clan capability");
    Clans::OnForeignUnitMovedNearCamp(manager, true, nullptr, camp);
    Clans::OnForeignUnitMovedNearCamp(manager, true, &*foreign, nullptr);
    Clans::OnForeignUnitMovedNearCamp(manager, false, &*foreign, camp);
    Clans::OnForeignUnitMovedNearCamp(manager, true, &*own, camp);
    f.rules.VisitCamp(*foreign, f.map.GetPlot(index));
    foreign->location = init::invalid;
    f.rules.UnitMoved(*foreign, site);
    check(tribe.incite_targets.empty(), "invalid movement, wrong improvement or own unit");
    foreign->location = site;
    f.rules.UnitMoved(*foreign, init::invalid);
    check(!f.game.players[3].HasEncountered(1) && tribe.incite_targets == InciteTargets{{1, 1}},
          "movement near camp counts without sight");
    f.rules.VisitCamp(*foreign, camp);
    Clans::OnForeignUnitMovedNearCamp(manager, true, &*foreign, camp);
    auto& local_unit = f.units.State(3).units.at(local.id);
    check(local_unit.GetBarbarianTribeIndex() == -1, "unaffiliated unit");
    Clans::OnViewForeignUnit(manager, true, &*foreign, f.map.GetPlot(index), f.units);
    local_unit.barbarian_tribe = 1;
    auto second = f.add(3, 0x5000, 8);
    f.units.State(3).units.at(second.id).barbarian_tribe = 1;
    Clans::OnViewForeignUnit(manager, true, &*own, f.map.GetPlot(index), f.units);
    Clans::OnViewForeignUnit(manager, false, &*foreign, f.map.GetPlot(index), f.units);
    check(tribe.incite_targets == InciteTargets{{1, 3}}, "no credit from unaffiliated or own sightings");
    Clans::OnViewForeignUnit(manager, true, &*foreign, f.map.GetPlot(index), f.units);
    f.rules.ViewUnit(3, *foreign, index, false);
    check(tribe.incite_targets == InciteTargets{{1, 7}} && manager.tribes[2].incite_targets.empty() &&
          !f.gameplay.calls && !f.map_random.calls, "each clan unit at origin counts, including repeats");
}

void team_sight() {
    Fixture f;
    diplomacy::Manager sessions;
    diplomacy::DiplomaticRelations relations{4};
    diplomacy::PlayerDiplomacy people[2];
    contact::Manager contacts{f.game, relations, sessions, 6, &f.sight};
    for (int i = 0; i < 2; ++i) {
        people[i].player = i;
        relations.players[i] = &people[i];
        people[i].AddDynamicVisibility(i + 1, 4, 7);
        f.config.slots[i].team = 9;
    }
    contacts.owner = [](const Map::Plot&) { return -1; };
    contacts.sources = {{.index=4, .tech=true}};
    f.rules.contacts = &contacts;
    relations.allies_share_visibility = true;
    relations.effects.sight = &f.sight;
    f.tiles.plots[index].continent = 1;
    f.tiles.plots[6].feature = 1;
    f.sight.ChangeVisibilityCount(0, index, 1);
    f.sight.ChangeVisibilityCount(0, 6, 0);
    f.processor.turn = 7;
    f.game.InitializeTeams();
    check(relations.IsPermanentlyAllied(0, 1) && relations.GetDeclaredFriendshipTurn(0, 1) == 7 &&
          people[0].GetVisibilityOn(1) == 1 && people[1].GetVisibilityOn(0) == 2,
          "mutual alliance then both diplomatic visibility checks");
    check(f.sight.GetOutgoingVisibility(0).at(1).count == 2 &&
          f.sight.GetVisibility(1).GetVisibilityCount(index) == 1 &&
          f.game.players[1].HasFoundContinent(1) && !f.game.players[1].GetRevealedFeature(1),
          "one shared contribution and unknown visitor state for a grant without sight");
    f.sight.AddOutgoingVisibilityBlocker(0, 1);
    f.tiles.plots[7].feature = 1;
    f.sight.ChangeVisibilityCount(0, 7, 0);
    check(!f.game.players[1].GetRevealedFeature(1), "blocked grant");
    f.sight.RemoveOutgoingVisibilityBlocker(0, 1);
    check(f.game.players[1].GetRevealedFeature(1), "unblocking visits revealed state");
}

void placement_and_resources() {
    Fixture f;
    f.defs.resources = {{123, 0xa9f06a65, "luxury"}};
    f.tiles.plots[index].resource = 0;
    plot_yield::Player viewers[2];
    for (Id id : {0, 1}) {
        viewers[id].unlocked = {true};
        f.tiles.players.slots[id] = {id, &viewers[id]};
    }
    resource_reveal::Builder resources{f.game, f.sight, f.tiles};
    f.sight.resources = &resources;
    std::vector<Id> reveals;
    resources.resource_revealed = [&](Id player, Id resource) {
        check(resource == 0 && f.tiles.ReadRevealedResource(player, index) == 0,
              "yield rules see layer before signal");
        reveals.push_back(player);
    };
    f.sight.ChangeVisibilityCount(0, index, 0);
    check(reveals.empty() && f.tiles.ReadRevealedResource(0, index) == -1, "revelation without sight");
    f.sight.ChangeVisibilityCount(0, index, 1);
    f.sight.AddOutgoingVisibility(0, 1);
    check(reveals == std::vector<Id>{0, 1}, "direct sight and shared discovery update resources");

    f.units.plot = [](const auto&, const auto&) { return init::PlacementPlot{}; };
    auto* unit = f.units.Create(1, 0x4000);
    check(unit && f.units.Set(*unit, site, false) == 1 && f.game.players[0].HasEncountered(1) &&
          !f.game.players[1].HasEncountered(1) && !f.game.players[3].HasEncountered(1),
          "placement into existing sight encounters foreign unit only");
}

void columns() {
    Fixture f;
    auto& p = f.game.players[0];
    int awards = 0;
    f.rules.circumnavigated = [&](Id viewer, PlotCoord plot) {
        check(viewer == 0 && p.HasCircumnavigatedWorld() && plot == PlotCoord{3, 1},
              "award follows flag change");
        ++awards;
    };
    for (Id plot : {0, 5, 10}) f.sight.ChangeVisibilityCount(0, plot, 1);
    check(!p.HasCircumnavigatedWorld(), "last column missing");
    f.sight.ChangeVisibilityCount(0, 3, 0);
    f.sight.ChangeVisibilityCount(0, 3, 1);
    check(!awards, "requires a new visible discovery");
    f.sight.ChangeVisibilityCount(0, 7, 1);
    f.sight.ChangeVisibilityCount(0, 11, 1);
    check(awards == 1, "each column revealed on a non-wrapping map");
}

} // namespace

int main() {
    try {
        memory();
        units();
        contents();
        first_contact();
        wonder_relic();
        incite_targets();
        clan_movement();
        team_sight();
        placement_and_resources();
        columns();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>
// XP2 test 0x2709000
void test_0x2709000() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2709000";
}
// XP2 test 0x282b5c0
void test_0x282b5c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x282b5c0";
}
// XP2 test 0x28292e0
void test_0x28292e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28292e0";
}
// XP2 test 0x26a6180
void test_0x26a6180() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6180";
}
// XP2 test 0x2829c20
void test_0x2829c20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2829c20";
}
// XP2 test 0x28293c0
void test_0x28293c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28293c0";
}
// XP2 test 0x26a6170
void test_0x26a6170() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26a6170";
}
// XP2 test 0x2829c00
void test_0x2829c00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2829c00";
}
// XP2 test 0x2708f60
void test_0x2708f60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2708f60";
}
// XP2 test 0x2829c10
void test_0x2829c10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2829c10";
}
// XP2 test 0x2708f70
void test_0x2708f70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2708f70";
}
// XP2 test 0x282b670
void test_0x282b670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x282b670";
}
// XP2 test 0x282a230
void test_0x282a230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x282a230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement
// XP2 test 0x282b7b0
void test_0x282b7b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x282b7b0";
}
// XP2 test 0x2708f80
void test_0x2708f80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2708f80";
}
// XP2 test 0x282b7c0
void test_0x282b7c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x282b7c0";
}
// XP2 test 0x282a350
void test_0x282a350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x282a350";
}
#endif // XP2 scaffold
