#include "c6/map/game_core_map_component_id_vector.hpp"
#include "c6/starting_grants.hpp"
#include "c6/eras.hpp"
#include "c6/promotions.hpp"
#include "c6/formation_commands.hpp"
#include "c6/npc.hpp"
#include "c6/stats.hpp"
#include "c6/visibility.hpp"
#include "construction_fixture.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <tuple>

namespace {

using namespace c6;
using namespace c6::initialization;
using enum GrantStep;
constexpr Hash settler_hash = 0xd0649d28;
constexpr Hash ancient = 0x10000, later = 0x20000, early = 0x30000;
constexpr movement::Id first = 65536, second = 131073;
constexpr PlotCoord center{18, 11}, west{17, 11};

void expect(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Effects, religion::FaithEffects, movement::Reporter {
    Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{44, 26, true, false};
    Initializer game{config, processor, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    std::vector<std::tuple<GrantStep, Id, Id>> events;
    std::vector<Step> steps;
    std::vector<Id> balances;
    std::vector<movement::Event> movement_events;
    std::map<Id, PlacementPlot> tiles;

    Fixture() {
        game.grants = &grants;
        config.start_era = ancient;
        config.sync_seed = 591941;
        config.EditMapConfiguration().SetSeedInput(917431);
        config.eras = {{ancient, 0}, {later, 2}, {early, 1}};
        config.start_eras = {{ancient, -4000}, {later, 400}, {early, -1000}};
        config.slots[0] = Slot{3, 0x1234, 0xabcd, major};
        game.players[0].location = center;
        game.players[0].era = 0;
        gameplay.Initialize(config.sync_seed);
        map_random.Initialize(config.GetMapConfiguration().GetRandomSeed());
        policies.governments.resize(1);
        techs.definitions = {{40, 0}, {40, 1}, {40, 2}, {40}};
        culture.definitions = {{40, 0}, {40, 1}, {40, 2}, {40}};
        techs.nodes = {{0}, {1}, {2}, {3}};
        culture.nodes = {{0}, {1}, {2}, {3}};
        techs.iteration = {2, 1, 3, 4, 0};
        culture.iteration = {0, 3, 1, -1, 2};
        techs.boosts = {{0, 50}};
        culture.boosts = {{0, 50}};
        grants.eras.resize(3);
        grants.types.resize(22);
        for (std::size_t i = 0; i < grants.types.size(); ++i) {
            auto& def = grants.types[i];
            def.hash = i == 0 ? settler_hash : 0x10000 + i;
            def.base_moves = 2;
            def.formation_class = i == 0 ? 1 : 2;
            def.sight = 2;
            def.combat = i == 0 ? 0 : 20;
            def.attack = i != 0;
            def.capture = i != 0;
        }
        grants.plot = [&](const StartingUnit&, const Map::Plot& p) {
            if (tiles.contains(p.index)) return tiles.at(p.index);
            PlacementPlot t;
            t.revealed = true;
            return t;
        };
        grants.dispatch = [&](GrantStep step, Id owner, StartingUnit* unit, Id value) {
            events.emplace_back(step, owner, unit ? static_cast<Id>(unit->id) : value);
        };
    }

    void Run(Step step, Id, Id) override { steps.push_back(step); }
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const RandomAgenda&, Id) override {}
    Script ResolveScriptPath() override { return Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(Error, Hash) override { throw std::runtime_error("setup failed"); }
    void Send(movement::Event event) override { movement_events.push_back(event); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id value) override { balances.push_back(value); }
    void Report(Id, religion::FaithReport) override {}
};

void test_recorded_start() {
    Fixture f;
    f.config.slots[1] = f.config.slots[0];
    f.config.slots[0].position = center;
    f.config.slots[1].position = {28, 16};
    auto& era = f.grants.eras[0];
    era.gold = 10;
    era.major_melee = 20;
    era.major_units = {{0}, {21, 1, true}, {21, 1, true, true}};
    era.starting_civics = {-1, 0};
    era.governments = {{-1}, {0, true}, {0}};
    expect(f.game.InitializeNewGame(), "new game");
    expect(std::ranges::count(f.steps, Step::starting_state) == 0, "used bound grants");
    // early-new-game-attempt-49619.json, before PostInitialize. Positions
    // of the settlers are inputs. Map queries allow all six neighbors.
    for (Id owner : {0, 1}) {
        const auto& state = f.grants.players.at(owner);
        expect(&state.techs.GetPlayer() == &f.game.players.at(owner) &&
               state.techs.archive_id == 0x220000u + owner, "participant owns live technology component");
        const auto& units = state.units;
        const PlotCoord start = owner == 0 ? center : PlotCoord{28, 16};
        const PlotCoord warrior = owner == 0 ? west : PlotCoord{27, 16};
        expect(units.size() == 2 && units.at(first).type == 0 && units.at(second).type == 21 &&
            units.at(first).operations.location == start &&
            units.at(second).operations.location == warrior && f.game.players[owner].city_order.empty(),
            "archived unit IDs, type indices and positions");
        for (auto id : {first, second}) {
            const auto& movement = state.movement;
            const auto& formation = movement.formations.at(id);
            const auto& member = movement.units.at(id);
            expect(member.type == units.at(id).type && member.owner == owner &&
                   member.original_owner == owner && member.layer == units.at(id).layer,
                   "eligibility and fuel queries see the granted unit");
            expect(movement.units.at(id).formation == id && formation.members.size() == 1 &&
                formation.members[0] == id && formation.remaining_q8 == 512 && formation.domain == 2 &&
                state.movement.formations.at(id).GetLocation() == units.at(id).operations.location,
                "archived formation IDs and moves");
        }
        expect(state.treasury.GetGoldBalance() == 2560 && state.max_melee == 20 &&
            state.policies.current == 0 && state.culture.queue == std::vector<Id>{0},
            "era grants reached live managers");
        expect(std::ranges::count(f.events, std::tuple{starting_unit, owner, Id(first)}) == 0 &&
               std::ranges::count(f.events, std::tuple{starting_unit, owner, Id(second)}) == 1,
               "extra starting signal only after first major");
        expect(std::ranges::equal(f.grants.occupants.GetUnits(start, 0),
            std::vector<Occupant>{{owner, first}}) &&
            f.grants.layer_zero_counts.at(f.map.GetPlotIndex(start)) == 1 &&
            f.grants.layer_zero_counts.at(f.map.GetPlotIndex(warrior)) == 1,
            "warrior removed from start");
    }
    expect(f.gameplay.calls == 0 && f.map_random.calls == 0, "ordinary placement uses no draws");
}

void test_technology_lifecycle() {
    Fixture f;
    auto& state = f.grants.State(0);
    expect(state.culture.parent == &f.game.players[0] && state.culture.archive_id == UINT32_MAX
           && state.culture.progress_q8.size() == f.culture.definitions.size(),
           "preallocated culture binds to the slot before player initialization");
    auto& techs = state.techs;
    techs.queue = {1};
    expect(techs.archive_id == UINT32_MAX && f.game.InitializePlayerInstance(0, 1) &&
           techs.archive_id == 0x220000 && techs.queue.empty(), "preallocated research binds on startup");
    techs.queue = {2};
    f.game.UninitializePlayerInstance(0);
    expect(techs.archive_id == UINT32_MAX && techs.queue == std::vector<Id>{2},
           "player shutdown leaves research data");
    expect(f.game.InitializePlayerInstance(0, 1) && techs.archive_id == 0x220000 &&
           techs.queue.empty(), "participant reinitialization resets the existing manager");
}

void test_reused_managers() {
    Fixture f;
    auto& g = f.game;
    g.InitializePlayerManager();
    auto& state = f.grants.State(0);
    auto& formations = state.movement.formations;
    auto& player = *g.ManagerInitializePlayer(0, 0);
    state.treasury.SetGoldBalance(123);
    state.culture.queue = {2};
    state.techs.queue = {1};
    state.policies.current = 0;
    formations.CreateAt(first);
    state.units.emplace(first, StartingUnit{0, 0, first});
    expect(player.Reset() && formations.empty() && !formations.owner && state.units.empty() &&
           state.techs.queue.empty() &&
           state.culture.queue.empty() && state.policies.current == -1 && !state.treasury.GetGoldBalance() &&
           state.treasury.archive_id == 0x240000 && state.culture.archive_id == 0x170000,
           "reset reaches grant managers before a roster is bound");
    state.treasury.SetGoldBalance(456);
    state.culture.queue = {1};
    formations.CreateAt(first);
    state.units.emplace(state.unit_slots.Allocate(0), StartingUnit{0, 0, first});
    g.UninitializePlayerManager();
    expect(formations.empty() && state.units.empty() && !state.unit_slots.serial && state.treasury.archive_id == UINT32_MAX &&
           state.culture.archive_id == UINT32_MAX && state.treasury.GetGoldBalance() == 456 &&
           state.culture.queue == std::vector<Id>{1}, "shutdown preserves data until the next initialization");
    g.InitializePlayerManager();
    expect(g.ManagerInitializePlayer(0, 2) == &player && state.culture.queue.empty() &&
           !state.treasury.GetGoldBalance() && state.treasury.archive_id == 0x240000 &&
           state.culture.archive_id == 0x170000 && &state.culture.GetPlayer() == &player &&
           !f.gameplay.calls && !f.map_random.calls, "previous game balances and queues do not leak");
}

void test_previous() {
    Fixture f;
    auto& g = f.grants;
    auto& s = g.State(0);
    std::vector<std::pair<research::ResearchStep, Id>> trace;
    s.research_effects.dispatch = [&](research::ResearchStep step, Id tech) {
        expect(s.techs.acquired.at(tech), "acquisition flag before costs");
        trace.emplace_back(step, tech);
    };
    s.techs.acquired[2] = true;
    s.techs.queue = {0};
    s.culture.queue = {2};
    g.SetAllTechsByPreviousEra(0, 2);
    g.SetAllCivicsByPreviousEra(0, 2);
    expect(trace.empty() && f.events.empty(), "chronology one skips earlier rows");
    g.SetAllTechsByPreviousEra(0, 1);
    g.SetAllCivicsByPreviousEra(0, 1);
    using enum research::ResearchStep;
    expect(trace == decltype(trace){{unit_costs, 2}, {district_costs, 2}, {game_acquired, 2},
        {unit_costs, 0}, {district_costs, 0}, {game_acquired, 0}}, "tech order and repeated flag");
    expect(f.events == decltype(f.events){{game_civic, 0, 0}, {game_civic, 0, 2}, {player_civic, 0, 2}},
           "player signal only for last earlier civic");
    const std::vector<bool> earlier{true, false, true, false};
    expect(s.techs.acquired == earlier && s.culture.acquired == earlier &&
        s.techs.queue == std::vector<Id>{0} && s.culture.queue == std::vector<Id>{2} &&
        !s.culture.completed_this_turn, "raw earlier-era flags bypass completion");
    f.config.slots[63] = Slot{1, 0x1234, none, barbarian};
    f.game.players[63].era = 1;
    f.game.lists.alive = {63};
    expect(f.game.InitializePlayersFromStartPositions(false) && g.State(63).techs.acquired == earlier &&
        g.State(63).culture.acquired == earlier && g.State(63).units.empty(), "barbarian grants");
}

void test_previous_boosts() {
    Fixture f;
    auto& grants = f.grants;
    research::BoostManager boosts;
    grants.boost_manager = &boosts;
    research::BoostWorld world{f.techs, f.culture, {{10, 0, -1, -1, 1}, {39, -1, 2, 1}}};
    world.player = [&](Id id) { return grants.FindBoostPlayer(id); };
    boosts.Initialize(&world);
    boosts.Reset();
    f.techs.boosts = {{1, 50}};
    f.culture.boosts = {{1, 50}};
    f.culture.InitializeNewGame(f.gameplay);
    f.techs.InitializeNewGame(f.gameplay);
    expect(!grants.FindBoostPlayer(0), "uncreated slot has no boost recipient");
    f.config.slots[63] = Slot{1, 0x1234, none, barbarian};
    for (Id owner : {0, 63}) {
        grants.SetAllTechsByPreviousEra(owner, 1);
        grants.SetAllCivicsByPreviousEra(owner, 1);
        auto& state = grants.State(owner);
        expect(state.techs.acquired[0] && state.culture.acquired[2], "earlier era grants");
        const auto progress = owner == 0 ? 5120 : 0;
        expect(state.techs.progress_q8[1] == progress && state.culture.progress_q8[1] == progress,
               "earlier-era signals boost both managers except for barbarians");
    }
    expect(!f.gameplay.calls, "fixed graphs and triggered boosts do not draw");
}

void test_boosts_and_balances() {
    Fixture f;
    auto& g = f.grants;
    auto& state = g.State(0);
    f.game.players[0].era = 1;
    g.eras[0].boosted_civics = {-1, 0};
    g.eras[0].boosted_techs = {-1, 0};
    g.eras[1].boosted_civics = {1};
    g.eras[1].boosted_techs = {1};
    f.config.start_era = none;
    g.BoostCivics(0);
    g.BoostTechs(0);
    expect(!state.techs.boost_triggered[0] && !state.culture.boost_triggered[0], "missing era");
    f.config.start_era = ancient;
    int signals = 0;
    state.research_effects.boost = [&](research::BoostReport, Id tech, Id before, Id source) {
        expect(tech == 0 && before == 0 && source == -1 && state.culture.boost_triggered[0],
               "configured civic before technology boost, source minus one");
        ++signals;
    };
    g.BoostCivics(0);
    g.BoostTechs(0);
    expect(signals == 2 && state.techs.progress_q8[0] == 5120 && state.culture.progress_q8[0] == 5120 &&
        !state.techs.boost_triggered[1] && !state.culture.boost_triggered[1], "configured boost rows");
    auto& era = g.eras[1];
    era.gold = 7;
    era.faith = 3;
    era.major_melee = 5;
    era.major_ranged = 8;
    era.diplo_vp = 2;
    era.major_units = {{0}};
    f.game.players[0].city_order = {3};
    state.UpdateMaxMeleeStrengthTrained(9);
    state.UpdateMaxMeleeStrengthTrained(6);
    state.UpdateMaxRangedStrengthTrained(1);
    state.UpdateMaxRangedStrengthTrained(0);
    expect(state.max_melee == 9 && state.max_ranged == 1, "trained maxima");
    state.treasury.SetGoldBalance(12);
    f.faith.players[0].faith_q8 = 14;
    g.economic = Economic{150};
    expect(g.AdjustForGameSpeed(7) == 10 && g.AdjustForGameSpeed(-3) == -5, "speed truncation");
    g.InitializeStartingState(0);
    expect(state.treasury.GetGoldBalance() == 2572 && f.balances == std::vector<Id>{1038} &&
        state.units.empty() && state.other_diplo_vp_q8 == 512 && state.max_ranged == 8 &&
        state.techs.acquired[0] && state.culture.acquired[0], "existing city skips units only");
    f.game.players[0].era = -1;
    g.InitializeStartingState(0);
    expect(state.treasury.GetGoldBalance() == 2572 && f.balances.size() == 1, "no era exits");
}

void test_upgrade() {
    Fixture f;
    auto& g = f.grants;
    auto& state = g.State(0);
    g.types[0].upgrades = {-1, 1, 8};
    g.types[1].tech = 0;
    g.types[1].civic = 0;
    g.types[1].upgrades = {2};
    state.build_units[1] = -1;
    state.build_units[2] = 3;
    expect(state.GetBuildUnit(-2) == -1 && state.GetBuildUnit(2) == 3 &&
        g.GetNextUpgrade(0, g.types[0]) == 1 && g.GetNextUpgrade(0, 1) == 3 &&
        g.GetNextUpgrade(0, -1) == -1, "first reference, missing replacement fallback");
    expect(!g.HasPrerequisites(0, g.types[1]) && g.GetAvailableUpgrade(0, g.types[0]) == -1,
        "unmet technology");
    state.techs.acquired[0] = true;
    expect(!g.HasPrerequisites(0, g.types[1]), "unmet civic");
    state.culture.acquired[0] = true;
    expect(g.HasPrerequisites(0, g.types[1]) && !g.CheckForUnitUpgradeCycle(0, g.types[1]) &&
        g.GetAvailableUpgrade(0, g.types[0]) == 3, "highest available upgrade");
    g.types[3].upgrades = {1};
    expect(g.CheckForUnitUpgradeCycle(0, g.types[1]) && g.GetAvailableUpgrade(0, g.types[0]) == 1,
        "cycle accepts immediate upgrade");
    g.types[3].upgrades.clear();
    state.build_units[3] = 4;
    f.config.slots[0].status = 1;
    f.game.players[0].difficulty = 6;
    state.ChangeAddOnDistrictFounding(100, settler_hash, -1);
    expect(state.on_district[100][settler_hash] == none, "unsigned deferred count");
    g.eras[0].major_units = {{-1}, {0, 1, false, true, 100, 3, 0.5f},
        {0, 2, false, true, 101, 3, -0.5f}, {0, 1, false, false, {}, 7},
        {5}, {0, 1, true, true}, {0}};
    // First actual unit bypasses the forced alternate. Second conflicts by formation class.
    state.build_units[5] = -1;
    g.InitializeStartingState(0);
    expect(state.on_district[100][settler_hash] == 1 && state.on_district.at(101).at(settler_hash) == 0,
        "floor both difficulty deltas, including zero deferred quantity");
    expect(state.units.size() == 2 && state.units.at(first).type == 4 &&
        state.units.at(first).operations.location == center && state.units.at(second).operations.location == west,
        "build mapping, creation failure and first-success rule");
    g.InitializeStartingState(0);
    expect(state.units.size() == 2 && state.on_district[100][settler_hash] == 1,
        "existing units skip new grants");
}

void test_minor() {
    Fixture f;
    auto& g = f.grants;
    f.config.slots[0].level = 0x123456;
    f.game.players[0].difficulty = 5;
    auto& era = g.eras[0];
    era.minor_melee = 25;
    era.minor_ranged = 7;
    era.diplo_vp = 3;
    era.minor_bonus = {{1, 1, false, true}, {1, 2, false, false, 20, 4, 1}};
    g.types[1].upgrades = {4};
    g.types[0].hash = 0x123;
    g.InitializeStartingState(0);
    auto& s = g.State(0);
    expect(s.units.empty() && s.on_district.empty() && s.max_melee == 25 && s.max_ranged == 7 &&
           s.other_diplo_vp_q8 == 0, "missing settler skips all minor units");
    g.types[0].hash = settler_hash;
    s.build_units[0] = 10;
    s.build_units[1] = 2;
    g.InitializeStartingState(0);
    expect(s.units.at(first).type == 0 && s.units.at(second).type == 2 &&
        s.units.at(second).operations.location == west && s.on_district.at(20).at(g.types[1].hash) == 3,
        "minor settler by hash and bonus without upgrade");
    expect(std::ranges::count(f.events, std::tuple{starting_unit, 0, Id(first)}) == 1 &&
        std::ranges::count(f.events, std::tuple{starting_unit, 0, Id(second)}) == 1,
        "minor starting signals include settler");
}

void test_unit_catalog() {
    Fixture f;
    auto& g = f.grants;
    expect(g.size() == 22 && g.GetCount() == 22 && g.At(21) == &g.types.back() &&
           !g.At(22) && !g.At(none) && !g.At(settler_hash), "catalog index has no hash fallback");
    g.types.back().hash = settler_hash;
    expect(g.Find("UNIT_SETTLER") == &g.types.back() && !g.Find("unit_settler"),
           "name lookup hashes the exact name and uses the newest matching row");
    g.types.clear();
    expect(!g.size() && !g.GetCount() && !g.At(0) && !g.Find("UNIT_SETTLER"),
           "empty unit catalog");
}

void test_unit_editors() {
    Fixture f;
    auto& g = f.grants;
    auto& a = *g.Create(0, 1);
    auto& b = *g.Create(1, 1);
    auto& roster = g.State(1).movement;
    auto& moving = roster.units.at(b.id);
    b.EditArchaeology().artifact = 4;
    b.EditEspionage().espionage_operation = 8;
    b.EditTrade().plot = 12;
    expect(b.GetArchaeology().artifact == 4 && b.GetEspionage().espionage_operation == 8 &&
           b.GetTrade().plot == 12, "component editors share the borrowed records");
    b.EditCombatModifiers().combat_modifier = -7;
    b.EditHealthModifiers().friendly = 5;
    b.EditMovementModifiers(g).extra_moves = 3;
    expect(b.GetCombatModifiers().combat_modifier == -7 && b.health.GetHealthModifiers().friendly == 5 &&
           moving.GetMovementModifiers().extra_moves == 3 && a.id == b.id &&
           !a.EditMovementModifiers(g).extra_moves, "movement and health modifiers remain owner specific");
    const auto before = b.GetGreatPerson();
    auto person = b.EditGreatPerson();
    person.individual = 13;
    person.person_class = 6;
    person.charges = 2;
    expect(before.individual == 13 && before.person_class == 6 && before.charges == 2,
           "great person views refer to all three fields");
    auto* group = b.EditFormation(g);
    expect(group && group == roster.GetFormation(b.id) && group != a.EditFormation(g),
           "formation lookup uses owner and unit");
    group->has_moved = true;
    expect(roster.GetFormation(b.id)->has_moved, "formation edits reach live roster");
    moving.formation.reset();
    expect(!b.EditFormation(g), "detached formation");
    moving.formation = second;
    expect(!b.EditFormation(g) && !roster.formations.contains(second), "unresolved formation creates no entry");
    expect(!f.gameplay.calls && !f.map_random.calls, "component edits consume no draws");
}

void test_lookup() {
    Fixture f;
    auto& g = f.grants;
    expect(MakeHash("") == none && MakeHash("UNIT_SETTLER") == settler_hash &&
        MakeHash("unit_settler") != settler_hash && MakeHash("UNIT_SETTLER\0other") == settler_hash,
        "case-sensitive CRC and NUL termination");
    g.types[4].hash = 1;
    g.types[3].hash = settler_hash;
    expect(g.FindUnitDefinition(1) == &g.types[1] && g.FindUnitDefinition(settler_hash) == &g.types[3] &&
        !g.FindUnitDefinition(9999), "numeric lookup precedes hash, newest collision wins");
    expect(g.FindIndex(1u) == 1 && g.FindIndex(settler_hash) == 3 && g.FindIndex(9999u) == -1 &&
           g.FindIndex("UNIT_SETTLER") == 3 && g.FindIndex("missing") == -1,
           "unit collection index, name, hash and misses");
    expect(!g.InitUnitByName(0, "missing", center), "unknown name");
    auto* unit = g.InitUnitByName(0, "UNIT_SETTLER", center);
    auto& s = g.State(0);
    expect(unit && unit->GetType() == 3 && s.MatchesType(*unit, 3) && !s.MatchesType(*unit, 0) &&
        s.Find(3) == unit && !s.Find(static_cast<Id>(settler_hash)), "raw unit type comparison");
    expect(unit->IsHuman(f.game), "current owner is human");
    f.config.slots[0].status = 1;
    expect(!unit->IsHuman(f.game), "owner control changes apply to existing units");
    f.config.slots[1].status = 3;
    expect(g.Create(1, 1)->IsHuman(f.game), "each owner has independent control");
    const auto& espionage = unit->GetEspionage();
    expect(&espionage == &unit->operations && teleport_operations::GetOperation(espionage) == -1,
           "unit has espionage state even when not a spy");
    unit->operations.espionage_operation = 7;
    expect(teleport_operations::GetOperation(espionage) == 7, "borrowed espionage reflects mission changes");
    unit->type = -1;
    expect(unit->GetType() == -1 && s.Find(-1) == unit, "missing type sentinel passes through");
}

void test_formation_strength() {
    Fixture f;
    auto& player = f.grants.State(0);
    expect(!player.GetModifiedArmyCorpsStrength(false, false), "no formation bonus by default");
    player.SetModifiedArmyCorpsStrength(false, false, -8);
    player.SetModifiedArmyCorpsStrength(false, true, 10);
    player.SetModifiedArmyCorpsStrength(false, true, 5);
    player.SetModifiedArmyCorpsStrength(true, false, INT32_MAX);
    expect(player.GetModifiedArmyCorpsStrength(false, false) == -8 &&
           player.GetModifiedArmyCorpsStrength(false, true) == 15 &&
           player.GetModifiedArmyCorpsStrength(true, false) == INT32_MAX &&
           player.GetModifiedArmyCorpsStrength(true, true) == 0, "rank and domain select four signed words");
    player.SetModifiedArmyCorpsStrength(true, false, 1);
    expect(player.GetModifiedArmyCorpsStrength(true, false) == INT32_MIN &&
           !f.grants.State(1).GetModifiedArmyCorpsStrength(true, false), "addition wraps per owner");
}

void test_unit_reset() {
    Fixture f;
    auto& owner = f.grants.State(0);
    owner.units.emplace(first, StartingUnit{0, 0, first});
    owner.movement.units[first] = {};
    owner.unit_slots.serial = first;
    owner.peak_units = 4;
    owner.on_district[1][2] = 3;
    owner.base_promotions = {{1, 2, 1}};
    owner.SetModifiedArmyCorpsStrength(true, false, 8);
    const PromotionUnitType types[]{{10, 1, "a"}, {10, 2, "a"}, {8, 0, "b"}};
    const PromotionType defs[]{{10, {}, "a"}, {8, {}, "b"}, {10, {}, "collision"}};
    PlayerPromotions player{f.gameplay, 5, types, defs, {2}, {{4, 1}}, {{4, 6}}};
    TrainingDefinition units[3]{};
    units[0].can_train = false;
    units[0].cost = 61;
    units[0].resource_cost = 1;
    units[1].cost = 5;
    units[1].resource_cost = 7;
    units[2].cost = 1;
    PlayerUnitProduction production;
    production.entries = {{300, 3, 5, 8}};
    production.build_disabled = {true};
    production.free_passes = {0};
    production.favored = PurchaseYield::faith;
    production.unlock_techs[3] = 9;
    UnitTraining training{units, production, nullptr};
    training.economic = Economic{150};
    UnitManager manager{owner, training, player};
    manager.no_settling = true;
    manager.fuel_demands = {8};
    manager.extra_build_by_type = {3};
    manager.wall_attack_by_class = {5};
    manager.embark_passes = {0};
    const Id rates[]{33, 10, 0};
    const BuildingCosts costs{f.config, rates};
    manager.Reset({major}, costs, 2, 2, {4, 6}, {7});
    expect(owner.units.empty() && owner.movement.units.empty() && !owner.unit_slots.serial && !owner.peak_units &&
           owner.on_district.empty() && !owner.GetModifiedArmyCorpsStrength(true, false) &&
           owner.build_units == std::vector<Id>{0, 1, 2} && production.free_passes.empty(),
           "eligibility sees old passes before clearing the roster modifiers");
    expect(!manager.no_settling && manager.fuel_demands == std::vector<Id>{0, 0} &&
           manager.extra_build_by_type == std::vector<Id>{3, 0, 0} &&
           manager.wall_attack_by_class == std::vector<Id>{5, 0} && manager.embark_passes.empty() &&
           production.favored == PurchaseYield::none && !production.IsBuildDisabled(0) &&
           production.entries[0].multiplier_q8 == 300 && production.entries[0].extra_copies == 3 &&
           production.entries[1].multiplier_q8 == 256, "clear versus resize");
    expect(production.unlock_civics == std::array<Id, 4>{4, 7, 4, 7} &&
           production.unlock_techs == std::array<Id, 4>{6, -1, 6, 9} && owner.base_promotions.empty() &&
           player.unlimited.empty() && player.proposed.empty() &&
           player.selections == std::vector<RandomPromotionSelection>{{0, 0}, {0, 0}},
           "land and sea prerequisites, missing references, repeated offers");
    expect(production.entries[0].cost == 60 && production.entries[1].cost == 4 &&
           production.entries[2].cost == 0 && production.entries[1].resource_cost == 10,
           "whole speed adjustment before Q8 start-era multiplier, no minimum");
    training.economic = Economic{50};
    production.entries[2].resource_cost = 40;
    manager.InitializeResourceCosts();
    expect(!production.entries[0].resource_cost && production.entries[1].resource_cost == 3 &&
           !production.entries[2].resource_cost, "initial resource costs ignore resource links and allow zero");
    f.config.start_era = none;
    manager.Reset({major}, costs, 0, 0);
    expect(production.entries[0].cost == 30 && owner.build_units[0] == -1 &&
           player.selections.size() == 2 && !f.gameplay.calls, "missing era, cleared passes and no draws");
    manager.archive_id = 0x280000;
    manager.embark_passes = manager.wall_attack_by_class = manager.fuel_demands = {1};
    owner.base_promotions = {{1, 2, 1}};
    player.unlimited = production.free_passes = {2};
    player.proposed.push_back({2, 4});
    production.SetBuildDisabled(0, true);
    owner.units.emplace(owner.unit_slots.Allocate(0), StartingUnit{0, 0, first});
    manager.Uninitialize();
    expect(manager.archive_id == none && owner.units.empty() && manager.extra_build_by_type.empty() &&
           manager.wall_attack_by_class.empty() && manager.fuel_demands.empty() && manager.embark_passes.empty() &&
           owner.base_promotions.empty() && player.proposed.empty() && player.selections.empty() &&
           production.free_passes.empty() && production.entries.empty() &&
           production.IsBuildDisabled(0) && player.unlimited == std::vector<Id>{2} &&
           !f.gameplay.calls && !f.map_random.calls, "unit teardown retains disabled and unlimited choices");

    bool rejected = false;
    try { (void)production.GetCost(0); } catch (const std::out_of_range&) { rejected = true; }
    expect(rejected && production.build_disabled == std::vector<bool>{true, false, false},
           "a retained disable bit no longer exposes a zero cost entry");
    production.SetBuildDisabled(1, true);
    manager.Uninitialize();
    expect(production.IsBuildDisabled(1) && owner.UnitCapacity() == 8, "repeat teardown retains flags and slots");
    auto& parent = f.game.players[0];
    parent.id = 0;
    parent.ever_alive = true;
    manager.Initialize(parent, {major}, costs, 1, 2);
    expect(manager.parent == &parent && manager.archive_id == 0x280000 &&
           production.build_disabled == std::vector<bool>(3) && production.entries.size() == 3 &&
           production.GetUnitProductionMultiplier(0) == 256 && !production.GetExtraUnitCopy(0) &&
           production.GetCost(0) == 30 && production.GetResourceCost(1, 0) == 3 &&
           manager.wall_attack_by_class == std::vector<Id>(2) && manager.extra_build_by_type == std::vector<Id>(3) &&
           player.unlimited.empty() && owner.AddUnitSlot()->id == first && !f.gameplay.calls && !f.map_random.calls,
           "reinitialize rebuilds fresh arrays and reuses slot zero without consuming RNG");
}

void test_unit_slot_lifetime() {
    Fixture f;
    auto& state = f.grants.State(0);
    state.unit_slots = {first, {3, 1}};
    state.ConstructUnitSlots();
    expect(!state.UnitCapacity() && !state.unit_slots.serial && !state.GetCount(),
           "fresh unit container has no blocks");
    auto* high = state.AddUnitSlotAt(0x10009);
    auto* low = state.AddUnitSlotAt(0x20001);
    bool rejected = false;
    try { state.ConstructUnitSlots(); } catch (const std::logic_error&) { rejected = true; }
    expect(rejected && state.FindUnitSlot(1) == low && state.FindUnitSlot(9) == high &&
           state.UnitCapacity() == 16, "refuse construction over live slots");
    std::vector<Hash> released;
    for (auto* unit : {high, low}) {
        unit->archaeology.unsubscribe_home = [&, unit] {
            expect(state.FindUnitSlot(unit->id) == unit && state.movement.units.contains(unit->id),
                   "both slot views survive until release");
            released.push_back(unit->id);
        };
    }
    state.DestroyUnitSlots();
    expect(released == std::vector<Hash>{0x20001, 0x10009} && !state.UnitCapacity() &&
           state.units.empty() && state.movement.units.empty(), "destroy releases occupied slots in index order");
    auto* next = state.AddUnitSlot();
    expect(next->id == first, "first slot after block destruction");
    next->archaeology.unsubscribe_home = [&] { released.push_back(first); };
    state.ReleaseUnitSlots();
    expect(!state.UnitCapacity() && !state.unit_slots.serial && released.size() == 3 &&
           released.back() == first, "container destructor releases the new block once");
    state.unit_slots.released.resize(65537);
    rejected = false;
    try { state.ReleaseUnitSlots(); } catch (const std::length_error&) { rejected = true; }
    expect(rejected && state.unit_slots.released.size() == 65537 && released.size() == 3 &&
           f.gameplay.seed == f.config.sync_seed && !f.gameplay.calls && !f.gameplay.resets &&
           f.map_random.seed == f.config.GetMapConfiguration().GetRandomSeed() && !f.map_random.calls && !f.map_random.resets,
           "reject invalid local slot extent without releases or RNG changes");
}

void test_unit_manager_lifetime() {
    Fixture f;
    auto& state = f.grants.State(0);
    PromotionUnitType types[2]{};
    PlayerPromotions promotions{f.gameplay, 5, types, {}};
    TrainingDefinition definitions[2]{};
    PlayerUnitProduction production;
    UnitTraining training{definitions, production, nullptr};
    UnitManager units{state, training, promotions};
    state.peak_units = state.album_sales_modifier = state.formation_strength[1][0] = 5;
    units.extra_spread = units.upgrade_cost_q8 = units.wall_attack = 9;
    units.no_settling = units.no_foreign_heal = units.no_neutral_heal = true;
    production.unlock_civics.fill(3);
    production.unlock_techs.fill(7);
    production.favored = production.banned = PurchaseYield::gold;
    production.spy_capacity = 3;
    units.Construct();
    const std::array<Id, 4> locked{-1, -1, -1, -1};
    expect(!units.parent && units.archive_id == none && !state.peak_units && !state.album_sales_modifier &&
           !state.formation_strength[1][0] && !units.extra_spread && !units.upgrade_cost_q8 && !units.wall_attack &&
           !units.no_settling && !units.no_foreign_heal && !units.no_neutral_heal &&
           production.unlock_civics == locked && production.unlock_techs == locked &&
           production.favored == PurchaseYield::none && production.banned == PurchaseYield::none &&
           production.spy_capacity == 3 && state.build_units.empty() && !state.UnitCapacity(),
           "constructor sets unit defaults without touching borrowed non-unit data");
    const Id rates[]{0, 0, 0};
    UnitManagerRules rules{{major}, {f.config, rates}, 2, 3, {6, 7}};
    auto& player = f.game.players[0];
    player.ever_alive = true;
    units.Initialize(player, rules.traits, rules.era, 2, 3);
    promotions.unlimited = {1};
    production.SetBuildDisabled(1, true);
    state.on_district[2][3] = 4;
    auto* unit = state.AddUnitSlot();
    int releases = 0;
    unit->archaeology.unsubscribe_home = [&] {
        expect(units.archive_id == none && units.parent == &player && state.FindByID(first) == unit &&
               production.entries.size() == 2 && production.IsBuildDisabled(1) && promotions.unlimited.size() == 1,
               "archive detaches before units and unit tables outlive callbacks");
        ++releases;
    };
    bool rejected = false;
    try { units.Construct(); } catch (const std::logic_error&) { rejected = true; }
    expect(rejected && units.parent == &player && production.IsBuildDisabled(1) && !releases,
           "reject overwriting a live manager");
    units.Destroy();
    expect(releases == 1 && !units.parent && !state.UnitCapacity() && state.build_units.empty() &&
           production.entries.empty() && production.build_disabled.empty() && promotions.unlimited.empty() &&
           state.on_district.empty() && production.spy_capacity == 3 && !f.gameplay.calls && !f.map_random.calls,
           "destructor uninitializes then releases retained tables and slot blocks");

    auto& game = f.game;
    game.InitializePlayerManager();
    UnitManager unrelated{f.grants.State(1), training, promotions};
    state.unit_manager = &unrelated;
    rejected = false;
    try { (void)game.AllocateInstance(0); } catch (const std::invalid_argument&) { rejected = true; }
    expect(rejected && !game.GetPlayer(0) && !unrelated.owner.build_units.empty(),
           "reject a foreign manager before publishing the player or constructing units");
    state.unit_manager = &units;
    units.rules = &rules;
    definitions[0].cost = 24;
    auto* live = game.ManagerInitializePlayer(0, 0);
    expect(live == &player && units.parent == live && units.archive_id == 0x280000 &&
           production.GetCost(0) == 24 && production.unlock_techs[0] == 7 && units.wall_attack_by_class.size() == 3,
           "player startup constructs and initializes the bound manager");
    production.entries[0].extra_copies = 3;
    production.SetBuildDisabled(1, true);
    expect(live->Reset() && !production.IsBuildDisabled(1) && production.GetExtraUnitCopy(0) == 3,
           "player reset retains the live copy count");
    production.SetBuildDisabled(1, true);
    promotions.unlimited = {1};
    state.on_district[2][3] = 4;
    state.album_sales_modifier = 7;
    expect(state.AddUnitSlot()->id == first, "first live unit");
    game.UninitializePlayerInstance(0);
    expect(units.parent == live && units.archive_id == none && production.entries.empty() &&
           production.IsBuildDisabled(1) && !state.GetCount() && state.UnitCapacity() == 8 &&
           state.on_district.at(2).at(3) == 4 && promotions.unlimited == std::vector<Id>{1},
           "uninitialization leaves retained tables and parent alive");
    expect(game.InitializePlayerInstance(0, 0) && !production.GetExtraUnitCopy(0) &&
           !production.IsBuildDisabled(1) && state.album_sales_modifier == 7 && state.on_district.empty(),
           "same slot reinitialization keeps the album modifier");
    game.UninitializePlayerManager();
    expect(!units.parent && !state.UnitCapacity() && production.build_disabled.empty(),
           "deallocation destroys the bound manager");
    game.InitializePlayerManager();
    expect(game.ManagerInitializePlayer(0, 0) == live && !state.album_sales_modifier &&
           units.parent == live && production.GetCost(0) == 24,
           "fresh allocation initializes constructor-only fields");
    game.UninitializePlayerManager();
    expect(f.gameplay.seed == f.config.sync_seed && !f.gameplay.calls && !f.gameplay.resets &&
           f.map_random.seed == f.config.GetMapConfiguration().GetRandomSeed() && !f.map_random.calls && !f.map_random.resets,
           "construction, reuse, rejection and destruction leave both RNGs unchanged");
}

void test_unit_clear() {
    Fixture f;
    auto& state = f.grants.State(0);
    UnitManager::Clear(state);
    expect(state.unit_slots.released.empty() && !state.unit_slots.serial, "empty unit container");
    for (int i = 0; i < 9; ++i) {
        const auto id = state.unit_slots.Allocate(state.units.size());
        state.units.emplace(id, StartingUnit{0, 0, id});
        state.movement.units[id] = {};
    }
    state.movement.formations.CreateAt(first);
    state.peak_units = 11;
    UnitManager::Clear(state);
    expect(state.units.empty() && state.movement.units.empty() && state.movement.formations.contains(first) &&
           state.unit_slots.released.size() == 16 && state.peak_units == 11, "two blocks retained");
    UnitManager::Clear(state);
    for (Hash i = 0; i < 16; ++i)
        expect(state.unit_slots.Allocate(i) == ((i + 1) << 16 | i), "ascending slots and reset serial");
    state.unit_slots.released.resize(65537);
    bool rejected = false;
    try { UnitManager::Clear(state); } catch (const std::length_error&) { rejected = true; }
    expect(rejected && state.unit_slots.released.size() == 65537 && !f.gameplay.calls &&
           !f.map_random.calls, "reject inconsistent local capacity before changing slots");
}

void test_base_promotions() {
    Fixture f;
    auto& g = f.grants;
    auto& state = g.State(0);
    const PromotionUnitType types[]{{10, 1, "a"}, {10, 2, "a"}, {8, 0, "b"}, {9, -2, "c"}};
    const PromotionType defs[]{{10, {}, "a"}, {8, {}, "b"}, {10, {0}, "a"},
                                {10, {}, "collision"}, {9, {}, "c"}};
    PlayerPromotions player{f.gameplay, 5, types, defs, {0, 1}, {{4, 1}}, {{4, 6}}};
    state.base_promotions = {{1, 2, 4}};
    player.ResetPromotionChoices(state);
    expect(player.unlimited.empty() && player.proposed.empty() && state.base_promotions.empty() &&
           player.selections == std::vector<RandomPromotionSelection>{{0, 0}, {2, 0}, {0, 0}, {2, 0}},
           "reset repeats rows per random unit type, comparing class names");
    player.SetPromotionSelected(5, 2, false);
    expect(player.selections[1].count == 1 && player.selections[3].count == 0, "first selection only");
    expect(!state.ChangeBasePromotionCount(-1, 1, 3) && !state.ChangeBasePromotionCount(0, -1, 3) &&
           !state.ChangeBasePromotionCount(1, 2, 0) && !state.ChangeBasePromotionCount(1, 2, -1),
           "invalid and nonpositive inserts");
    expect(state.ChangeBasePromotionCount(1, 2, 2) && state.ChangeBasePromotionCount(1, 2, 1) &&
           state.ChangeBasePromotionCount(1, 2, -1) && state.base_promotions.size() == 1 &&
           state.base_promotions[0].count == 2 && state.HasBasePromotion(1, 2) &&
           !state.HasBasePromotion(0, 2), "matched count is changed on a temporary copy");
    state.base_promotions.push_back({1, 0, 0});
    state.base_promotions.push_back({0, 2, 3});
    expect(state.HasBasePromotion(1, 0) && g.GetUnitBasePromotions(0, 1) == std::vector{2, 0} &&
           g.GetUnitBasePromotions(0, -1).empty() && g.GetUnitBasePromotions(0, 22).empty(),
           "membership and ordered query include zero counts");
    expect(state.ChangeBasePromotionCount(1, 2, -2) && !state.HasBasePromotion(0, 2) &&
           state.HasBasePromotion(1, 2), "stack-copy erase decrements end on Linux");

    constexpr auto below = GrantPlayer::PromotionCopyLocation::below_storage;
    expect(state.ChangeBasePromotionCount(1, 2, 1, below) && state.base_promotions.front().count == 2,
           "positive stack copy never enters erase");
    try {
        state.ChangeBasePromotionCount(1, 2, -2, below);
        throw std::runtime_error("unsafe cross-allocation move accepted");
    } catch (const std::domain_error&) {
        expect(state.base_promotions.size() == 2 && state.base_promotions.back().promotion == 0,
               "invalid move stops before end decrement");
    }
    state.base_promotions = {{1, 2, INT32_MIN}};
    expect(state.ChangeBasePromotionCount(1, 2, -1) && state.base_promotions.empty(),
           "negative signed overflow still takes the erase path");
    state.base_promotions = {{1, 2, INT32_MAX}, {1, 2, 1}, {2, 1, 4}};
    expect(state.ChangeBasePromotionCount(1, 2, 1) && state.base_promotions.size() == 3 &&
           state.ChangeBasePromotionCount(1, 2, -1) && state.base_promotions.size() == 2 &&
           state.base_promotions.front().count == INT32_MAX,
           "signed add flags survive overflow and duplicate matches continue until erase");
    player.ResetPromotionChoices(state);
    std::map<Hash, std::pair<bool, bool>> readiness;
    std::map<Hash, UnitExperience> views;
    std::vector<std::pair<Hash, Id>> promoted;
    g.experience = [&](StartingUnit& unit) -> UnitExperience& {
        auto& flags = readiness[unit.id];
        auto [it, created] = views.try_emplace(unit.id, unit, unit.health, player, flags.first, flags.second);
        if (created) it->second.promoted = [&, id = unit.id](int index) {
            expect(views.at(id).HasPromotion(index), "grant committed before subscriber");
            promoted.emplace_back(id, index);
        };
        return it->second;
    };
    auto& a = *g.Create(0, 1);
    auto& b = *g.Create(0, 2);
    auto& c = *g.Create(0, 1);
    c.promotions.insert(3);
    state.base_promotions = {{2, 1, 1}, {1, 0, 0}};
    g.AssignBasePromotionsToUnits(0);
    expect(promoted == decltype(promoted){{b.id, 1}}, "skip nonpositive grant and match unit type");
    expect(!player.AddRandomBasePromotion(g, 0, -1) && !player.AddRandomBasePromotion(g, 0, 2) &&
           !f.gameplay.calls, "empty or sentinel skips draw and assignment");
    expect(player.AddRandomBasePromotion(g, 0, 1) && f.gameplay.calls == 1 &&
           f.gameplay.seed == 0xaebbbb9a && state.HasBasePromotion(1, 3) &&
           promoted == decltype(promoted){{b.id, 1}, {a.id, 3}},
           "draw by class hash, excluding zero counts and skipping owned promotion");
    PlayerUnitsGrantRandomBasePromotion effect;
    expect(effect.Initialize({}) && effect.type == -1 && effect.Apply(player, g, 0) && !effect.Remove() &&
           f.gameplay.calls == 1, "one-way effect succeeds on missing definition");
    expect(effect.Initialize(1) && effect.Apply(player, g, 0) && f.gameplay.calls == 2 &&
           f.gameplay.seed == 0xcc33fccb && g.GetUnitBasePromotions(0, 1) == std::vector{0, 3, 2} &&
           promoted == decltype(promoted){{b.id, 1}, {a.id, 3}, {a.id, 2}, {c.id, 2}},
           "singleton draws once and assigns in slot order without prerequisites");
    expect(!player.AddRandomBasePromotion(g, 0, 1) && effect.Apply(player, g, 0) &&
           f.gameplay.calls == 2 && promoted.size() == 4, "no grant when all candidates exhausted");
    g.types[1].initial_level = 4;
    auto& d = *g.Create(0, 1);
    auto& xp = views.at(d.id);
    expect(xp.GetPromotions() == std::vector{2, 3} && xp.level == 1 && xp.points == 15 &&
           xp.can_promote && xp.notify_needed && xp.at_threshold && player.proposed.size() == 2 &&
           f.gameplay.calls == 6 && !f.map_random.calls,
           "future units receive base grants then one threshold and a full shuffle");
    expect(promoted.size() == 6 && promoted[4] == std::pair{d.id, 3} && promoted[5] == std::pair{d.id, 2},
           "base promotions applied in insertion order");

    Fixture hostile;
    hostile.processor.players[0].valid = true;
    hostile.config.slots[0].level = barbarian;
    hostile.grants.types[1].initial_level = 2;
    PlayerPromotions barred{hostile.gameplay, 5, types, defs};
    barred.ResetPromotionChoices(hostile.grants.State(0));
    std::optional<UnitExperience> rejected;
    bool ready = false, notify = false;
    hostile.grants.experience = [&](StartingUnit& unit) -> UnitExperience& {
        return rejected.emplace(unit, unit.health, barred, ready, notify);
    };
    auto* unit = hostile.grants.Create(0, 1);
    expect(unit && unit->health.barbarian && !ready && !notify && !rejected->points &&
           !hostile.gameplay.calls && barred.proposed.empty(), "barbarian rejects starting experience");
}

void test_unit_startup() {
    Fixture f;
    auto& g = f.grants;
    StartingUnit u{0, 1, first};
    auto& moving = g.State(0).movement.units[first];
    u.operations.location = center;
    u.processed_turn = true;
    u.direction = u.ai_type = 3;
    u.levy_duration = u.levy_start = u.lifespan = 11;
    u.EditDynamicProperties()[123].Set(6);
    u.SetAiPlanner(&f);
    expect(u.InitializeInstance(g, g.types[1].hash) && u.type == 1 && !u.GetLocation().IsValid() &&
           !u.processed_turn && u.direction == -1 && u.ai_type == -1 && u.ai_planner == &f &&
           !u.levy_duration && !u.levy_start && !u.lifespan && u.GetDynamicProperties().empty(),
           "instance initialization clears location and properties while retaining planner binding");
    u.SetAiPlanner(nullptr);
    expect(!u.ai_planner && !u.InitializeInstance(g, 80) && !u.GetDefinition(g), "unknown definition");
    moving.embarked = moving.immobile = u.operations.delayed_death = true;
    moving.activity = skip_turn::sleep;
    u.operations.automation = 6;
    expect(!u.InitializeCommon(g, 80, moving) && moving.domain == -1 && !moving.embarked &&
           !moving.immobile && !u.operations.IsDelayedDeath() && !u.operations.IsAutomated() &&
           moving.activity == skip_turn::awake, "common fields initialize even on lookup failure");
    expect(u.InitializeCommon(g, 1, moving) && moving.domain == 2, "common initialization");
    constexpr Hash domains[]{0x643eada3, 0x5397d46f, 0xb6e1baac, 0xc03bbd2f, 0x44c22cdb};
    for (Id i = 0; i < 5; ++i) {
        g.types[1].domain = static_cast<Id>(domains[i]);
        u.InitializeDomain(g, moving);
        expect(moving.domain == i, "map domain hash");
    }
    g.types[1].domain = 85;
    u.InitializeDomain(g, moving);
    expect(moving.domain == -1, "unknown domain");
    const auto& combat = u.GetCombatModifiers();
    const auto& sight = u.GetSightModifiers();
    u.health.combat_modifier = 12;
    u.vision.see_hidden = 8;
    expect(combat.GetCombatStrengthModifier() == 12 && sight.see_hidden == 8, "live modifier views");
    moving.can_heal_after_action = true;
    u.health.healing = {4, -2, 1};
    u.health.religious_healing = {3, -8, 12};
    u.health.healing.Reset(moving);
    expect(!moving.can_heal_after_action && u.health.healing == c6::combat::HealingModifiers{} &&
           u.health.religious_healing.enemy == 3, "independent reset including healing flag");
    u.health.religious_healing.Reset();
    expect(u.health.religious_healing == c6::combat::HealthReligionModifiers{}, "religious healing reset");
}

void test_initial_abilities() {
    Fixture f;
    auto& g = f.grants;
    auto& player = g.State(0);
    unit_operations::Definitions definitions({{skip_turn::skip_hash}, {skip_turn::move_to_hash}});
    g.operation_definitions = &definitions;
    g.operation_overrides = {{skip_turn::skip_hash, true}, {0xfeeeca11, true},
                             {skip_turn::move_to_hash, true}, {skip_turn::skip_hash, false}};
    g.abilities = {{.all_units = true}, {.all_combat_units = true}, {.tags = {9}},
                   {.all_units = true, .inactive = true}, {.tags = {10}}};
    g.unit_tags[1] = {9};
    g.person_class_count = 2;
    g.feature_count = 7;
    g.types[1].spread_charges = 4;
    player.base_promotions = {{1, 5, 1}};
    std::vector<Id> gained;
    g.ability_signal = [&](StartingUnit& u, Id index, bool active) {
        expect(u.veteran.HasAbility(index) == active && u.promotions.empty(), "signal precedes promotions");
        gained.push_back(active ? index : -index);
    };
    auto& u = *g.Create(0, 1);
    auto& moving = player.movement.units.at(u.id);
    expect(gained == std::vector<Id>{0, 1, 2} && u.promotions.contains(5) &&
           g.CanHaveAbility(u, 2) && !g.CanHaveAbility(u, 4) &&
           u.veteran.abilities == std::vector<Id>{1, 1, 1, 0, 0}, "eligible active abilities in order");
    g.AddInitialAbilities(u);
    expect(gained.size() == 3 && u.veteran.abilities == std::vector<Id>{2, 2, 2, 0, 0},
           "duplicate initial count does not signal");
    u.points_per_kill = u.points_per_strength = {5};
    u.bypass_classes[0] = u.wall_attack_classes[0] = 2;
    u.archaeology.home_city = 7;
    u.operations.espionage_operation = 4;
    u.great_person_charges = 7;
    u.hero_class = 4;
    g.types[1].spread_charges = 3;
    u.trade.IncrementPlunderImmunity(2);
    moving.ignore_feature = moving.invalid_terrain = moving.ignore_terrain = {true};
    u.disabled_operations->SetOperationDisabled(0, true);
    g.ResetUnit(u);
    expect(u.veteran.abilities == std::vector<Id>(5) && u.points_per_kill == std::vector<Id>(2) &&
           u.points_per_strength == std::vector<Id>(2) && u.bypass_classes.empty() &&
           u.wall_attack_classes.empty() && moving.ignore_feature == std::vector<bool>(7) &&
           moving.invalid_terrain == std::vector<bool>(17) && moving.ignore_terrain == std::vector<bool>(17),
           "reset sizes arrays against current definitions");
    expect(u.archaeology.home_city == none && u.operations.espionage_operation == -1 && u.promotions.empty() &&
           !u.great_person_charges && !u.trade.IsImmuneToPlunder(2) && u.hero_class == -1 &&
           u.religion.GetSpreadCharges() == 3 && !u.disabled_operations->IsOperationDisabled(0) &&
           u.disabled_operations->IsOperationDisabled(1), "component resets and ordered XP2 overrides");
    f.game.game_attached = false;
    g.AddInitialAbilities(u);
    expect(gained.size() == 3 && u.veteran.HasAbility(2) && !f.gameplay.calls, "detached game suppresses signals");
}

void test_unit_rules() {
    Fixture f;
    auto& g = f.grants;
    g.types[0].replaced_by = {-1, 1};
    g.types[1].replaced_by = {2};
    expect(g.AreSameOrReplacement(-1, -1) && g.AreSameOrReplacement(0, 1) &&
           g.AreSameOrReplacement(1, 0) && !g.AreSameOrReplacement(0, 2) &&
           !g.AreSameOrReplacement(0, -1) && !g.AreSameOrReplacement(91, 0),
           "same ID or direct valid replacement in either direction");
    g.economic = Economic{150};
    g.types[1].base_lifespan = 11;
    expect(!g.GetUnitBaseLifespan(-1) && !g.GetUnitBaseLifespan(92) &&
           !g.GetUnitBaseLifespan(0) && g.GetUnitBaseLifespan(1) == 16, "missing and speed-scaled durations");
    eras::Speed speed{67, {{0x50b150fa, 75, {{11, 9}}}}};
    g.duration_speed = &speed;
    auto& u = *g.Create(0, 1);
    expect(g.GetUnitBaseLifespan(1) == 9 && u.lifespan == 9 &&
           u.GetDynamicProperties().at(0xb16c65f9).AsInt() == 9, "duration override written on creation");
    g.types[1].base_lifespan = -8;
    auto& other = *g.Create(0, 1);
    expect(g.GetUnitBaseLifespan(1) == -6 && !other.lifespan && other.GetDynamicProperties().empty() &&
           !f.gameplay.calls, "nonpositive lifespan leaves property unset");
}

void test_unit_creation() {
    Fixture f;
    auto& g = f.grants;
    auto& s = g.State(0);
    auto& def = g.types[1];
    def.range = 1;
    def.park_charges = 1;
    def.build_charges = 3;
    def.disaster_charges = 2;
    def.zoc = true;
    def.initial_level = 3;
    s.base_promotions = {{0, 2, 1}, {1, 3, 0}, {1, 4, 1}, {1, 4, 2}};
    expect(!g.Create(0, none) && !g.InitUnit(0, -1, center) && !g.InitUnit(0, center, none) &&
           f.events.empty(), "missing type has no signals or ID");
    auto* unit = g.Create(0, def.hash);
    expect(unit && unit->id == first && !unit->operations.location.IsValid() &&
        unit->build_charges == 3 && unit->park_charges == 1 && unit->disaster_charges == 2 &&
        unit->military_formation == 0 && unit->sight == 2 && unit->range == 1 && unit->zoc &&
        unit->promotions == std::set<Id>{4} && s.peak_units == 1, "initial unit fields");
    expect(f.events == decltype(f.events){{initial_abilities, 0, first}, {promotion, 0, first},
        {initial_experience, 0, first}, {game_unit, 0, first}, {player_unit, 0, first}},
        "unit initialization sequence");
    g.AssignBasePromotions(nullptr);
    s.base_promotions.push_back({1, 8, 1});
    g.AssignBasePromotions(unit);
    expect(unit->promotions == std::set<Id>{4, 8} && f.events.size() == 6, "promotion gating");
    StartingUnit direct{0, 0, second};
    s.movement.units.try_emplace(second);
    expect(g.InitializeUnit(direct) && direct.military_formation == -1 &&
        s.movement.units.at(second).remaining_q8 == 512, "direct initialization");
    g.CreateFormation(direct);
    expect(s.movement.formations.at(second).members == std::vector<movement::Id>{second} &&
        s.movement.units.at(second).formation == second && !f.movement_events.empty(), "new formation");

    Fixture h;
    auto& grants = h.grants;
    h.tiles[h.map.GetPlotIndex(center)].impassable = true;
    auto* rejected = grants.InitUnit(0, 1, center);
    expect(rejected && rejected->id == first && rejected->operations.location == invalid &&
           grants.occupants.layers.empty(), "failed placement preserves created unit");
    auto* unplaced = grants.InitUnit(0, invalid, settler_hash);
    expect(unplaced && unplaced->operations.location == invalid && unplaced->id == second,
           "invalid location skips Set");
    grants.Set(*unplaced, west, true);
    grants.Set(*rejected, center, false);
    h.game.players[0].location = invalid;
    h.game.lists.alive = {0};
    expect(h.game.InitializePlayersFromStartPositions(false) && h.game.players[0].location == center,
        "raw hash misses numeric settler index and falls back to first live unit");
}

void test_tracked_grants() {
    Fixture f;
    auto& state = f.grants.State(0);
    congress::Player congress;
    congress.id = 0;
    stats::Stats stats{state.treasury, congress};
    state.statistics = &stats;
    stats.ChangeDiplomaticVictoryPointsBasedOnTooltip("LOC_DVP_TOOLTIP_OTHER_SOURCES", 3);
    stats.ChangeDiplomaticVictoryPointsBasedOnTooltip("other", 1);
    std::vector<Id> signals;
    stats.diplomatic_changed = [&](Id owner, Id delta, bool flag) {
        expect(owner == 0 && !flag && state.max_melee == 22, "strength before tracked grant");
        signals.push_back(delta);
    };
    auto& era = f.grants.eras[0];
    era.major_melee = 22;
    era.diplo_vp = 2;
    f.grants.InitializeStartingState(0);
    era.diplo_vp = 0;
    f.grants.InitializeStartingState(0);
    const auto& steps = stats.history.diplomatic_steps;
    expect(signals == std::vector<Id>{2, 0} && steps.size() == 2 && steps.front().source == MakeHash("other") &&
           steps.back().points.Value() == 1280 && congress.victory_points_q8 == 1536 &&
           state.other_diplo_vp_q8 == 512 && f.events.empty(), "merge source steps and dispatch once per grant");
}

void test_creation_parameters() {
    Fixture f;
    auto& g = f.grants;
    auto& s = g.State(0);
    auto& def = g.types[1];
    def.spy = def.archaeologist = true;
    def.initial_level = 2;
    def.base_lifespan = 11;
    g.hero_types = {0, def.hash, def.hash};
    g.feature_count = 3;
    s.names = {{true, true}};
    s.name_counts = {0};
    s.base_promotions = {{1, 4, 1}};
    std::vector<UnitComponent> initialized;
    g.component = [&](UnitComponent c, StartingUnit& u) {
        if (c == UnitComponent::set_hero)
            expect(u.hero_class == 1 && !u.lifespan && u.promotions.contains(4), "hero after promotion");
        initialized.push_back(c);
    };
    const Hash requested = 0x80000003;
    auto* u = g.Create(0, 1, 37, {.id = requested, .do_not_name = true, .starts_levied = true});
    using enum UnitComponent;
    expect(u && u->id == requested && u->levied && u->attack_after_moving && u->health.hero &&
           u->lifespan == 11 && u->citizen_name == -1 && !f.gameplay.calls && s.unit_slots.serial == 0 &&
           initialized == std::vector{reset, rock_band, hero, archaeology, espionage, set_hero},
           "special components, levy, first matching hero, lifespan and name suppression");
    f.events.clear();
    expect(!g.Create(0, 1, 37, {.id = 3}) && s.units.size() == 1 && s.peak_units == 1 &&
           f.events == decltype(f.events){{game_unit, 0, 37}, {player_unit, 0, -1}},
           "occupied low word still sends both null signals");
    expect(g.Create(0, 0)->id == first && g.Create(0, 0, none, {.id = 7})->id == 7 &&
           g.Create(0, 0)->id == second && g.Create(0, 0)->id == 0x30002 &&
           g.Create(0, 0)->id == 0x40004, "automatic allocation visits gaps and skips reserved slots");
    g.component = {};
    f.events.clear();
    f.game.scratch_player.scratch = true;
    auto& scratch = g.State(Initializer::scratch_id);
    scratch.names = s.names;
    scratch.name_counts = {0};
    scratch.base_promotions = s.base_promotions;
    auto* probe = g.Create(Initializer::scratch_id, 1);
    expect(probe && !probe->levied && probe->citizen_name == -1 && !f.gameplay.calls &&
           probe->promotions.contains(4) && f.events.size() == 4,
           "scratch player retains base promotions without naming or experience");
    StartingUnit missing{0, -1, 50};
    auto& moving = s.movement.units[50];
    moving.invalid_terrain = {true};
    missing.operations.timer = 2;
    missing.SetAiPlanner(&f);
    missing.SetExertsZOC(true);
    missing.health.damage = 20;
    missing.promotions.insert(7);
    missing.trade.IncrementPlunderImmunity(4);
    missing.trade.SetActiveRoute({0, 1}, {1, 2}, {});
    expect(g.InitializeUnit(missing) && missing.sight == 3 && missing.military_formation == -1 &&
           moving.remaining_q8 == 512 && !missing.health.damage && !missing.operations.timer &&
           !missing.ai_planner && !missing.zoc && missing.promotions.empty() && moving.ignore_feature.size() == 3 &&
           !missing.GetTrade().IsImmuneToPlunder(4) && !missing.GetTrade().definition &&
           !missing.GetTrade().trader && missing.GetTrade().GetLastOriginTradeCity() == trade::no_city &&
           !moving.invalid_terrain[0] && !moving.invalid_terrain[16], "definition-less initialization fallback");
}

void test_formation_attachment() {
    test::ConstructionFixture f;
    auto& g = f.grants;
    g.types.resize(2);
    g.types[0].hash = 100;
    g.types[0].base_moves = 3;
    g.types[1].hash = 101;
    g.types[1].base_moves = 2;
    unit_lifetime::Manager lifetime{f.cities};
    formation_commands::State formations{lifetime, {}, {}, {}};
    g.formations = &formations;
    auto& player = g.State(0);
    auto& roster = player.movement;
    auto& a = *g.Create(0, 0);
    auto& b = *g.Create(0, 1, none, {.formation = 0xff000000});
    expect(roster.units.at(b.id).formation == first &&
           roster.formations.at(first).members == std::vector<Hash>{a.id, b.id} &&
           roster.formations.at(first).remaining_q8 == 512 && !player.movement.formations.at(first).GetLocation().IsValid(),
           "creation joins existing group by low word, restoring movement");
    g.CreateFormation(b);
    expect(roster.formations.at(first).members == std::vector<Hash>{a.id} &&
           roster.formations.at(first).remaining_q8 == 768 && roster.units.at(b.id).formation == second,
           "formation creation splits an existing member and refreshes survivors");
    g.CreateFormation(b);
    expect(!roster.formations.contains(second) &&
           roster.units.at(b.id).formation == 0x30002, "empty old group released after allocation");
    g.types[1].spy = true;
    auto* rejected = g.Create(0, 1, none, {.formation = first});
    expect(roster.units.at(rejected->id).formation == 0x40001 &&
           roster.formations.at(first).members.size() == 1, "denied attachment falls back to recycled group");
    auto* absent = g.Create(0, 0, none, {.formation = 77});
    expect(roster.units.at(absent->id).formation == 0x50003, "absent attachment creates a new formation");
}

void test_grid_construction() {
    UnitContainer grid;
    expect(!grid.width && !grid.height && !grid.GetLayerCount() && grid.GetUnits(center).empty(),
           "new unit container has no geometry or occupancy");
    UnitLayer empty{3, 0, 7}, wrapped{4, 65536, 65536};
    expect(!empty.GetGridSize() && empty.GetHeight() == 7 && !empty.Get(0) &&
           !wrapped.GetGridSize() && !wrapped.Add({0, first}, 0), "grid product wraps in 32 bits");
    UnitLayer cells{5, 3, 2};
    expect(cells.GetGridSize() == 6 && !cells.GetAllocationCount() && !cells.Get(5) &&
           cells.Add({0, first}, {2, 1}) && cells.Get(5) && !cells.Add({0, first}, 6),
           "new sparse grid owns dimensions and starts with all cells empty");
    expect(LayeredPlotCoord{center, none}.GetLayerID() == none &&
           LayeredPlotCoord{west, 0x80000001u}.GetLayerID() == 0x80000001u,
           "layer ID preserves all bits");
}

void test_layers() {
    Fixture f;
    auto& container = f.grants.occupants;
    auto& layer = container.AddLayer(8, f.map);
    const Occupant a{0, first}, b{1, first};
    const auto index = static_cast<Hash>(f.map.GetPlotIndex(center));
    expect(&layer == &container.AddLayer(8, f.map) && container.layers.size() == 1,
        "reuse existing layer");
    expect(!layer.Get(none) && !layer.Get(center) && !layer.Add(a, none) && layer.plots.empty(),
        "absent grid cells");
    expect(layer.Add(a, index) && layer.Add(a, center) && layer.Add(b, center) &&
        layer.Get(center) == layer.Get(index) && *layer.Get(index) == std::vector<Occupant>{a, b},
        "ordered unique components");
    expect(layer.Remove(a, center) && !layer.Remove(a, center) && layer.Get(center)->front() == b &&
        layer.Remove(b, center) && !layer.Get(center), "last removal frees cell");
    container.AddUnit(a, center, 8, f.map);
    container.AddUnit(a, center, 3, f.map);
    expect(container.GetUnits(center, -1).empty() && container.GetUnits(center, 3).front() == a &&
        container.RemoveUnit(a, center, 9) == -1 && container.RemoveUnit(a, center, -1) == 3 &&
        container.GetUnits(center, 8).empty() && container.GetUnits(center, 3).empty(),
        "wildcard removes across layers and returns the last match in insertion order");
    container.AddUnit(b, center.x, center.y, 8, f.map);
    expect(container.RemoveUnit(b, center, 8) == 8, "targeted removal");
    container.AddUnit(b, west, -3, f.map);
    expect(container.RemoveUnit(b, center.x, center.y, -3) == -1 &&
           container.RemoveUnit(b, west.x, west.y, -3) == -3, "forward both coordinates and layer bits");
}

void test_layer_queries() {
    Fixture f;
    auto& grid = f.grants.occupants;
    const auto& read = grid;
    const Occupant a{0, first}, b{1, first};
    std::vector<Occupant> ids{b, a, b};
    const auto& view = ids;
    expect(FindOccupant(ids, b) == ids.data() && FindOccupant(view, a) == ids.data() + 1 &&
           RemoveOccupant(ids, b) && ids == std::vector<Occupant>{a, b} &&
           !RemoveOccupant(ids, {1, second}), "component lookup and first match erase");
    AddOccupant(ids, a);
    AddOccupant(ids, {1, second});
    expect(ids == std::vector<Occupant>{a, b, {1, second}},
           "duplicate ID keeps its position and a new ID appends");
    const Hash width = f.map.GetGridWidth(), height = f.map.GetGridHeight();
    grid.Initialize(width, height);
    expect(grid.GetUnitCount(center) == 0 && !grid.FindLayer(0), "empty container");
    auto& layer = grid.AddLayer(8, f.map);
    grid.AddUnit(a, center, 0, f.map);
    grid.Initialize(width, height);
    const auto [x, y] = center;
    expect(layer.GetID() == 8 && layer.GetWidth() == width && layer.GetHeight() == height &&
           !layer.GetAllocationCount() && grid.GetLayerCount() == 2 && grid.FindLayer(8) == &layer &&
           read.FindLayer(8) == &layer && !read.FindLayer(7), "reuse based on first layer only");
    expect(grid.GetLayerIDIndex(0) == 1 && grid.GetLayerIDIndex(7) == -1 &&
           grid.GetLayerIndexID(0) == 8 && grid.GetLayerIndexID(-1) == -1 && grid.GetLayerIndexID(2) == -1,
           "layer IDs and insertion indices");
    expect(grid.GetUnits(center).size() == 1 && grid.GetUnitCount(center) == 0 &&
           grid.GetUnits(x, y, 0).size() == 1 && grid.GetUnits(center, 0).front() == a,
           "implicit units select layer zero, implicit count selects the first grid");
    grid.AddUnit(b, center, 8, f.map);
    grid.AddUnit(a, center, 8, f.map);
    expect(layer.Contains(a, x, y) && !layer.Contains(a, -1, 0) && layer.GetAllocationCount() == 1 &&
           grid.IsUnitAt(b, x, y, -1) && !grid.IsUnitAt(b, x, y, 0) && !grid.IsUnitAt(b, x, y, 3) &&
           grid.GetUnitLayerID(a, x, y) == 8 && grid.GetUnitLayerID(a, 0, 0) == -1,
           "one allocation per plot, first containing layer wins");
    expect(grid.GetUnits(x, y, &layer).size() == 2 && grid.GetUnits(center, &layer).front() == b &&
           grid.GetUnits(x, y, nullptr).empty() && grid.GetUnitCount(x, y) == 2 &&
           grid.GetUnitCount(x, y, 0) == 1 && grid.GetUnitCount(center, 8) == 2 &&
           !grid.GetUnitCount(center, -1) && grid.GetUnitCountByIndex(center, 1) == 1 &&
           grid.GetUnitCountByIndex(x, y, 0) == 2 && !grid.GetUnitCountByIndex(x, y, 2),
           "counts, resolved grids and missing layers");
    layer.Clear(x, y);
    expect(!layer.Get(center) && layer.GetAllocationCount() == 1, "single-cell clear retains counter");
    layer.Clear();
    expect(layer.GetAllocationCount() == 0, "whole grid clear resets counter");
    grid.Clear();
    expect(grid.GetLayerCount() == 2 && grid.GetUnits(center).empty(), "clear retains layers");
    grid.AddUnit(b, center, 8, f.map);
    grid.Initialize(width, height);
    expect(!grid.GetLayerCount(), "live first grid forces recreation");
    grid.AddLayer(0, f.map);
    grid.Initialize(width + 1, height);
    expect(!grid.GetLayerCount() && grid.width == width + 1u, "dimension change");
    grid.AddLayer(0, f.map);
    grid.DestroyLayers();
    expect(grid.layers.empty(), "destroy layers");
    grid.AddLayer(0, f.map);
    grid.Uninitialize();
    expect(grid.layers.empty(), "uninitialize layers");
}

void test_placement() {
    Fixture f;
    auto& g = f.grants;
    auto* unit = g.InitUnit(0, 1, center);
    auto* other = g.InitUnit(0, 2, west);
    auto& moving = g.State(0).movement.units.at(first);
    expect(g.AreSameFormationClass(&g.types[1], &g.types[2]) &&
        !g.AreSameFormationClass(nullptr, &g.types[0]) && g.AreUnitsOfSameType(*unit, *other, true),
        "formation class match");
    g.types[2].domain = 0;
    expect(!g.AreTheSameType(1, 2), "distinct domains");
    g.types[2].domain = 4;
    expect(g.AreTheSameType(1, 2) && g.AreTheSameType(2, 1), "hover wildcard");
    g.types[1].domain = 1;
    expect(!g.AreTheSameType(1, 2), "air excluded");
    g.types[1].domain = 2;
    g.types[2].domain = 2;
    g.types[2].trader = true;
    expect(!g.AreTheSameType(1, 2) && !g.AreTheSameType(-1, 2) && !g.AreTheSameType(0, 1),
           "trade route, invalid and differing class");
    g.types[2].trader = false;
    g.SetInvalidTerrain(moving, 3);
    expect(g.GetInvalidTerrain(moving, 16) && g.GetInvalidTerrain(moving, 3) &&
        !g.GetInvalidTerrain(moving, -1) && !g.GetInvalidTerrain(moving, 17), "terrain table");
    PlotCoord result = invalid;
    expect(g.IsValidLocation(*unit, center, 0, &result, 0) == 1 && result == center &&
        g.FindAlternateLocation(*unit, center, 0, false)->location == center, "valid center");
    expect(g.FindAlternateLocation(*unit, center, 1, true)->location != west, "occupied alternate");
    for (Id i = 0; i < static_cast<Id>(f.map.GetPlotCount()); ++i) f.tiles[i] = {};
    auto& tile = f.tiles[f.map.GetPlotIndex(west)];
    tile.revealed = true;
    result = invalid;
    expect(!g.IsValidLocation(*unit, center, 0x20, &result, 1) && result == invalid,
           "occupied or unrevealed alternates");
    tile.terrain = 3;
    expect(!g.IsValidLocation(*unit, west, 0, &result, 1) && g.Set(*unit, west, true) == 0 &&
        unit->operations.location == center, "invalid terrain rejects without movement");
    tile.terrain = 0;
    tile.area = 1;
    tile.fortification = 3;
    expect(g.Set(*other, {19, 11}, false) == 1, "second unit relocated");
    const PlotCoord far{16, 11};
    f.tiles[f.map.GetPlotIndex(far)].revealed = true;
    expect(g.IsValidLocation(*unit, center, 0x20, &result, 1) == 2 && result == west &&
        g.IsValidLocation(*unit, center, 0x20, &result, 2) == 2 && result == far,
        "minor radius one, major radius two and triple cost across areas");
    tile.owner = 1;
    tile.borders_closed = true;
    expect(!g.IsValidLocation(*unit, west, 0, nullptr, 0), "foreign borders");
    tile.war = true;
    tile.defensible = true;
    expect(!g.IsValidLocation(*unit, west, 0x40, nullptr, 0), "defensible enemy district");
    tile.owner = -1;
    tile.water = true;
    expect(!g.IsValidLocation(*unit, west, 0, nullptr, 0), "cannot embark");
    moving.can_embark = true;
    expect(g.Set(*unit, west, true) == 1 && unit->operations.fortify_turns == 3 &&
        moving.embarked && g.State(0).movement.formations.at(first).GetLocation() == west, "placement effects");
    expect(f.gameplay.calls == 0 && f.map_random.calls == 0, "search and ties use no RNG");
}

void test_scalar_placement() {
    Fixture f;
    auto& grants = f.grants;
    auto& unit = *grants.InitUnit(0, 1, center);
    auto& state = grants.State(0);
    const auto east = PlotCoord{19, 11};
    for (Id i = 0; i < static_cast<Id>(f.map.GetPlotCount()); ++i) f.tiles[i] = {};
    f.tiles[f.map.GetPlotIndex(west)].revealed = true;
    f.tiles[f.map.GetPlotIndex(east)].impassable = true;
    f.events.clear();
    expect(!grants.Set(unit, east.x, east.y, 1, 0) && unit.operations.location == center &&
           state.movement.formations.at(first).GetLocation() == center && f.events.empty(), "rejection leaves placement intact");
    expect(grants.Set(unit, east.x, east.y, 1, 0x10) == 2 && unit.operations.location == west &&
           state.movement.formations.at(first).GetLocation() == west && grants.occupants.GetUnitCount(center) == 0 &&
           grants.occupants.GetUnitCount(west) == 1, "validation selects and returns an alternate");
    expect(grants.Set(unit, east.x, east.y, 0x80000000u, 0x20) == 1 &&
           unit.operations.location == east, "without option one, validation flags are ignored");
    expect(grants.Set(unit, center.x, center.y, 1, 0x20) == 2 && unit.operations.location == west &&
           f.gameplay.calls == 0 && f.map_random.calls == 0, "forced alternate and no random draws");
}

void test_placement_effects() {
    Fixture f;
    auto& g = f.grants;
    auto& unit = *g.InitUnit(0, 1, center);
    auto& player = g.State(0);
    auto& moving = player.movement.units.at(unit.id);
    auto& orders = unit.operations;
    auto& tile = f.tiles[f.map.GetPlotIndex(west)];
    tile.building_fortification = {6, 0, 2, -1};
    f.events.clear();
    g.check_siege = [&](PlotCoord location, Id owner) {
        expect(location == unit.operations.location && owner == unit.owner &&
               std::get<0>(f.events.back()) == entry_effects, "siege follows placement signal");
    };
    expect(g.Set(unit, west, 3) == 1 && orders.GetNeedsMovementCompletion() &&
           orders.fortify_turns == 2, "adjacent step defers completion, last positive building wins");
    auto& port = f.tiles[f.map.GetPlotIndex(center)];
    port.water = true;
    port.improvement = port.improvement_pillaged = true;
    port.fortification = 4;
    port.building_fortification = {7};
    moving.can_embark = true;
    std::vector<bool> transitions;
    g.embark_changed = [&](StartingUnit& current, bool value, bool placed) {
        expect(&current == &unit && current.health.embarked == value && moving.embarked == value &&
               placed && !orders.GetNeedsMovementCompletion() &&
               g.occupants.GetUnitCount(current.operations.location) == 1,
               "placement and completion precede embark rule");
        transitions.push_back(value);
    };
    f.events.clear();
    expect(g.Set(unit, center, 3) == 1 && moving.embarked && !orders.GetNeedsMovementCompletion() &&
           !orders.fortify_turns && transitions == std::vector<bool>{true},
           "embark completes immediately and pillaged improvement excludes buildings");
    expect(f.events == decltype(f.events){{movement_completed, 0, first}, {movement_completed, 0, first},
           {sight, 0, first}, {improvement_moved, 0, first}, {entry_effects, 0, first}},
           "old then current movement completed before sight");
    moving.can_embark = false;
    expect(g.Set(unit, center, 0) == 1 && moving.embarked && transitions.size() == 1,
           "already embarked stays embarked on water when capability expires");
    port.city_domain_valid = true;
    expect(g.Set(unit, center, 1) == 1 && !moving.embarked &&
           transitions == std::vector<bool>{true, false}, "valid water city disembarks");
    const PlotCoord far{22, 11};
    expect(g.Set(unit, far, 2) == 1 && !orders.GetNeedsMovementCompletion() &&
           g.Set(unit, west, 4) == 1 && orders.GetNeedsMovementCompletion(),
           "nonadjacent land step requires bit two for deferred completion");
    moving.domain = 1;
    expect(g.Set(unit, far, 10) == 1 && orders.GetNeedsMovementCompletion(),
           "air movement can defer across nonadjacent plots");
    g.locally_visible = [&](const StartingUnit& current, PlotCoord position, bool arriving) {
        expect(current.operations.location == position && g.occupants.GetUnitCount(position) == 1,
               "visibility reads occupied plots");
        return !arriving;
    };
    expect(g.Set(unit, center, 2) == 1 && !orders.GetNeedsMovementCompletion(),
           "loss of visibility completes a deferred move");
    g.locally_visible = {};
    f.events.clear();
    g.dispatch = [&](GrantStep step, Id, StartingUnit* active, Id previous) {
        expect(step == remove_sight && active == &unit && previous == f.map.GetPlotIndex(center) &&
               orders.location == center && !g.occupants.GetUnitCount(center),
               "sight removal occurs after unlinking but before coordinate write");
        f.events.emplace_back(step, 0, first);
    };
    expect(g.Set(unit, invalid, 0) == 1 && orders.location == invalid &&
           player.movement.formations.at(first).GetLocation() == invalid && f.events.size() == 1 &&
           g.layer_zero_counts.at(f.map.GetPlotIndex(center)) == 0, "off-map set skips all arrival effects");
    f.game.map = nullptr;
    g.dispatch = [&](GrantStep step, Id, StartingUnit*, Id previous) {
        expect(step == entry_effects && previous == -1 && orders.location == center,
               "mapless placement dispatches only the location signal");
        f.events.emplace_back(step, 0, first);
    };
    expect(g.Set(unit, center, 0) == 1 && f.events.size() == 2 && !g.occupants.GetUnitCount(center) &&
           player.movement.formations.at(first).GetLocation() == invalid && !f.gameplay.calls && !f.map_random.calls,
           "mapless placement updates only the unit");
}

void test_placement_filters() {
    Fixture f;
    f.config.slots[0].level = barbarian;
    f.processor.players[0].valid = true;
    auto& g = f.grants;
    auto& u = *g.Create(0, 1);
    auto& moving = g.State(0).movement.units.at(u.id);
    auto& tile = f.tiles[f.map.GetPlotIndex(center)];
    tile.impassable = true;
    std::vector<Hash> calls;
    g.defender = [&](const StartingUnit& unit, PlotCoord p, Hash flags) -> std::optional<bool> {
        expect(&unit == &u && p == center, "defender query subject");
        calls.push_back(flags);
        return true;
    };
    LocationFilter filter = [&](const Map::Plot* p, const StartingUnit* unit, const UnitType* type) {
        expect(unit == &u && p->location == center && type == &g.types.at(1), "filter arguments");
        calls.push_back(1);
        return false;
    };
    PlotCoord result = west;
    expect(!g.IsValidLocation(u, center, 9, &result, 1, filter) && result == west &&
           calls == std::vector<Hash>{0x109, 1}, "terrain rejection still performs defender then filter");
    tile.impassable = false;
    expect(g.IsValidLocation(u, center, 1, &result, 1, filter) == 1 && result == center &&
           calls[2] == 0x108, "unembarked attacker tolerates defender");
    moving.embarked = true;
    expect(!g.IsValidLocation(u, center, 1, nullptr, 1), "two embarked units reject");
    moving.embarked = false;
    g.defender = {};
    tile.owner = 1;
    tile.borders_closed = true;
    moving.enter_foreign = true;
    u.barbarian_tribe = 0;
    plot_yield::Definitions defs{};
    plot_yield::Rules world{f.map, defs};
    std::vector<NpcUnitDefinition> npc_types(2);
    NpcPlayer npc{0, world, npc_types};
    Clans clans{0, 0, 0};
    BarbarianManager manager;
    manager.player = &npc;
    manager.clans = &clans;
    g.barbarians = &manager;
    g.clans_active = true;
    expect(g.IsValidLocation(u, center, 0, nullptr, 1) == 1, "no tribe, border exemption");
    manager.tribes.resize(1);
    manager.tribes[0].bribes = {0, 2};
    expect(!g.IsValidLocation(u, center, 3, nullptr, 1), "positive bribe overrides border permission");
    npc_types[1].clan_excluded = true;
    expect(g.IsValidLocation(u, center, 0, nullptr, 1) == 1, "excluded type bypasses bribe");
    npc_types[1].clan_excluded = false;
    g.clans_active = false;
    expect(g.IsValidLocation(u, center, 0, nullptr, 1) == 1, "inactive clans bypass bribe");

    const PlotCoord east{19, 11};
    std::vector<PlotCoord> visited;
    LocationFilter reject = [&, n = 0](const Map::Plot* p, const StartingUnit*, const UnitType*) mutable {
        expect(++n == 1, "each candidate gets an independent filter copy");
        visited.push_back(p->location);
        return p->location != east;
    };
    expect(g.FindAlternateLocation(u, center, 1, true, reject)->location == east &&
           visited.size() == 6 && visited.front() == west, "ordered search visits all neighbors");
    visited.clear();
    expect(g.IsValidLocation(u, center, 0x20, &result, 1, reject) == 2 && result == east &&
           visited.size() == 6, "forced search forwards filter without visiting center");
    visited.clear();
    expect(!g.IsValidLocation(u, center, 0x20, nullptr, 1, reject) && visited.size() == 6,
           "null result still executes the full filter search");
    expect(!g.FindAlternateLocation(u, invalid, 1, false) &&
           !g.FindAlternateLocation(u, center, -1, false) && !f.gameplay.calls, "no origin or range");
}

void test_placement_reports() {
    Fixture f;
    auto& g = f.grants;
    g.types[1].team_visibility = true;
    g.types[1].spread_charges = 4;
    g.types[1].build_charges = 2;
    f.processor.players[0].valid = f.processor.players[1].valid = true;
    f.config.slots[0].team = f.config.slots[1].team = 8;
    f.game.local_observer = 1;
    auto& unit = *g.Create(0, 1);
    auto& moving = g.State(0).movement.units.at(unit.id);
    std::vector<Hash> order;
    std::vector<PlacementReport> reports;
    g.placement.report = [&](const StartingUnit& u, const PlacementReport& report) {
        expect(&u == &unit, "movement report subject");
        reports.push_back(report);
        order.push_back(report.event);
    };
    g.locally_visible = [](const StartingUnit&, PlotCoord p, bool) { return p == center; };
    expect(g.Set(unit, center, 0) == 1 && order == std::vector<Hash>{0xb8515a41, 0xc1300ee7, 0x9deb82e7} &&
           reports[0].team_visible && reports[0].charges == 4 && reports[1].first_placement &&
           reports[1].visibility_state == 2, "initial placement, visibility and location reports");
    auto& source = f.tiles[f.map.GetPlotIndex(center)];
    auto& destination = f.tiles[f.map.GetPlotIndex(west)];
    source.city = source.district = true;
    source.owning_city = {0, 2, 18};
    destination.district = true;
    destination.district_id = {1, 3, 25};
    destination.owning_city = {1, 2, 39};
    g.placement.city_unit_changed = [&](NotificationTarget city) { order.push_back(city.id); };
    g.check_siege = [&](PlotCoord, Id) { order.push_back(3); };
    g.placement.rule_60 = [&](StartingUnit&, PlotCoord p) { expect(p == west, "destination"); order.push_back(4); };
    g.placement.rule_68 = [&](StartingUnit&, PlotCoord) { order.push_back(5); };
    g.placement.diplomacy = [&](StartingUnit&, PlotCoord p) { expect(p == center, "previous"); order.push_back(6); };
    g.placement.units = [&](StartingUnit&, PlotCoord) { order.push_back(7); };
    order.clear();
    reports.clear();
    expect(g.Set(unit, west, 4) == 1 && order == std::vector<Hash>{0xcc6f2070, 0xc1300ee7, 39, 0xc1f57315,
           3, 18, 0x8ee31e6f, 4, 5, 6, 7} && reports[2].target == destination.district_id &&
           reports[3].target == source.owning_city && reports[0].was_visible && !reports[0].visible &&
           !unit.operations.GetNeedsMovementCompletion(), "arrival identity, siege, departure and rule order");
    g.placement.rule_60 = g.placement.diplomacy = {};
    g.placement.parent = [&](Occupant key) {
        expect(key == Occupant{0, first}, "aircraft pairing query");
        return NotificationTarget{0, 1, 40};
    };
    moving.domain = 1;
    reports.clear();
    expect(g.Set(unit, center, 14) == 1 && reports.size() == 4 && reports[1].event == 0xbe121408 &&
           reports[1].parent == NotificationTarget{0, 1, 40} && reports[2].event == 0x89facdc3 &&
           reports[3].event == 0x4ce3627a, "aircraft parent, city arrival and district departure");
    expect(reports[1].moved &&
           std::get<NotificationTarget>(reports[1].moved->Get().at(0xc02eac8a)) == *reports[1].parent &&
           std::get<bool>(reports[1].moved->Get().at(0xc6a27b74)) &&
           !std::get<bool>(reports[1].moved->Get().at(0x476bda03)), "live aircraft move parameters");
    reports.clear();
    destination.impassable = true;
    expect(!g.Set(unit, west, 1) && reports.empty() && unit.operations.location == center &&
           !f.gameplay.calls && !f.map_random.calls, "no reports or draws for rejected placement");
}

void test_restore_visibility() {
    Fixture f;
    auto& g = f.grants;
    f.game.allocation = f.game.lists.ever_alive = {0, 1};
    f.processor.local_player = 1;
    visibility::Manager manager{f.game};
    f.game.visibility = &manager;
    manager.Initialize(44, 26, true, false);
    manager.effects.team_visibility = [](const TurnUnit&) { return false; };
    auto& viewer = manager.EditVisibility(1);
    const auto plot = f.map.GetPlotIndex(center);
    g.types[1].spread_charges = 4;
    auto& unit = *g.Create(0, 1);
    auto& moving = g.State(0).movement.units.at(unit.id);
    std::vector<PlacementReport> reports;
    g.placement.report = [&](const StartingUnit& subject, const PlacementReport& report) {
        expect(&subject == &unit && report.target == NotificationTarget{0, 1, unit.id},
               "restore reports use unit component");
        reports.push_back(report);
    };
    unit.health.damage = unit.health.max_damage = 85;
    unit.build_charges = 3;
    moving.activity = skip_turn::sleep;
    expect(unit.RestoreVisibility(g) && reports.empty(), "dead unit");
    unit.health.damage = 7;
    expect(unit.RestoreVisibility(g) && reports.empty(), "unplaced unit");
    unit.operations.SetLocation(center);
    unit.operations.delayed_death = true;
    expect(unit.RestoreVisibility(g) && reports.empty(), "delayed death");
    unit.operations.delayed_death = false;
    expect(unit.RestoreVisibility(g) && reports.size() == 3 && reports[0].event == 0xf8a5ab14 &&
           reports[0].damage == 7 && !reports[0].previous && reports[0].max_damage == 85 &&
           reports[1].event == 0xb2176dc4 && reports[1].charges == 4 && !reports[1].previous &&
           reports[2].event == 0xe23b112d && reports[2].activity == skip_turn::sleep,
           "unknown plot still reports damage, larger spread count and activity");
    viewer.SetGroupRevealed(visibility::own, plot, true);
    reports.clear();
    unit.build_charges = 5;
    expect(unit.RestoreVisibility(g) && reports.size() == 4 && reports[0].event == 0xc1300ee7 &&
           reports[0].visibility_state == 1 && reports[2].charges == 5, "revealed plot and build count");
    viewer.SetGroupVisibilityCount(visibility::combined, plot, 1);
    unit.health.damage = unit.build_charges = 0;
    unit.religion = {};
    moving.activity = skip_turn::awake;
    reports.clear();
    expect(unit.RestoreVisibility(g) && reports.size() == 1 && reports[0].visibility_state == 2 &&
           !f.gameplay.calls && !f.map_random.calls, "visible and awake with zero damage and charges");
}

void test_placement_visibility() {
    Fixture f;
    auto& g = f.grants;
    f.game.allocation = f.game.lists.ever_alive = {0, 1};
    f.processor.local_player = 1;
    visibility::Manager manager{f.game};
    f.game.visibility = &manager;
    manager.Initialize(44, 26, true, false);
    manager.effects.team_visibility = [](const TurnUnit&) { return false; };
    auto& source = manager.EditVisibility(0);
    source.AddOutgoingVisibility(1);
    auto& unit = *g.Create(0, 1);
    std::vector<Id> changes;
    g.placement.report = [&](const StartingUnit&, const PlacementReport& event) {
        if (event.event == 0xc1300ee7) changes.push_back(event.visibility_state);
    };
    g.Set(unit, center, 0);
    expect(changes == std::vector<Id>{2}, "outgoing sight makes an arriving unit visible");
    source.AddOutgoingVisibilityBlocker(1);
    auto& viewer = manager.EditVisibility(1);
    viewer.SetGroupVisibilityCount(visibility::combined, f.map.GetPlotIndex(center), 1);
    g.Set(unit, west, 2);
    expect(changes == std::vector<Id>{2, 0} && !unit.operations.GetNeedsMovementCompletion(),
           "blocked sharing falls back to local unit and plot sight");
    f.game.visibility_disabled = true;
    g.Set(unit, center, 2);
    expect(changes.size() == 2 && unit.operations.GetNeedsMovementCompletion(),
           "disabled messages suppress visibility reports without clearing the new movement");
}

void test_water_search() {
    Fixture f;
    auto& g = f.grants;
    g.types[1].domain = 0;
    auto* ship = g.InitUnit(0, 1, center);
    expect(ship && ship->operations.location == invalid, "ship rejected on land");
    f.tiles[f.map.GetPlotIndex(west)] = {.area = 2, .revealed = true, .water = true};
    const PlotCoord east{19, 11};
    f.tiles[f.map.GetPlotIndex(east)] = {.area = 3, .revealed = true, .water = true};
    g.closest_water = [&](PlotCoord origin, Id radius, Id area) {
        expect(origin == center && radius == 31 && area == -1, "closest water query");
        return east;
    };
    expect(g.FindAlternateLocation(*ship, center, 1, true)->location == east,
        "closest water area for sea origin on land");
    g.occupants.AddUnit({1, first}, east, 0, f.map);
    PlotCoord result = invalid;
    expect(g.IsValidLocation(*ship, center, 0x10, &result, 1) == 2 && result == west &&
        !g.IsValidLocation(*ship, center, 0x10, nullptr, 1), "foreign unit and absent result");
}

void test_names() {
    Fixture f;
    auto& g = f.grants;
    auto& s = g.State(0);
    expect(g.GetNextCitizenNameIndex(0, 0) == -1 && f.gameplay.calls == 0, "empty collection");
    const std::array<WeightedChoice, 3> choices{{{3, 2}, {6, 1}, {9, 1}}};
    expect(g.GetTotalWeight(choices) == 4 && g.ChooseByWeight(choices) == 6 &&
        f.gameplay.seed == 2931538842u && f.gameplay.calls == 1, "weighted gameplay draw");
    s.names = {{false, false}, {true, false}, {false, true}, {true, true}};
    s.name_counts = {0, 2, 0, 1};
    expect(g.GetNextCitizenNameIndex(0, 0) == 2 && g.GetNextCitizenNameIndex(0, 3) == 1 &&
        s.name_counts == std::vector<std::int16_t>{0, 3, 1, 1} && f.gameplay.calls == 3,
        "least-used pool, single candidate still draws");
    g.types[1].archaeologist = true;
    Id observed = -1;
    g.dispatch = [&](GrantStep step, Id, StartingUnit* unit, Id) {
        if (step == game_unit) observed = unit->citizen_name;
    };
    expect(g.Create(0, g.types[1].hash)->citizen_name == 0 && observed == 0 &&
        f.gameplay.calls == 4 && f.gameplay.seed == 2847335361u && f.map_random.calls == 0,
        "citizen draw before creation signals");
    for (Id source = 1; source <= 6; ++source) {
        const auto name = s.names.at(g.GetNextCitizenNameIndex(0, source));
        expect(name.female == (source % 2 == 1) && (source <= 2 || name.modern == (source >= 5)),
            "source-specific name eligibility");
    }
}

} // namespace

int main() {
    try {
        test_recorded_start();
        test_technology_lifecycle();
        test_reused_managers();
        test_previous();
        test_previous_boosts();
        test_boosts_and_balances();
        test_upgrade();
        test_minor();
        test_unit_catalog();
        test_unit_editors();
        test_lookup();
        test_formation_strength();
        test_unit_reset();
        test_unit_slot_lifetime();
        test_unit_manager_lifetime();
        test_unit_clear();
        test_base_promotions();
        test_unit_startup();
        test_initial_abilities();
        test_unit_rules();
        test_unit_creation();
        test_tracked_grants();
        test_creation_parameters();
        test_formation_attachment();
        test_grid_construction();
        test_layers();
        test_layer_queries();
        test_placement();
        test_scalar_placement();
        test_placement_effects();
        test_placement_filters();
        test_placement_reports();
        test_restore_visibility();
        test_placement_visibility();
        test_water_search();
        test_names();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>
// XP2 test 0x2247660
void test_0x2247660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2247660";
}
// XP2 test 0x2247b50
void test_0x2247b50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2247b50";
}
// XP2 test 0x22a5c30
void test_0x22a5c30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22a5c30";
}
// XP2 test 0x230f6b0
void test_0x230f6b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x230f6b0";
}
// XP2 test 0x230f6f0
void test_0x230f6f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x230f6f0";
}
// XP2 test 0x231ec80
void test_0x231ec80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231ec80";
}
// XP2 test 0x1fe2660
void test_0x1fe2660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2660";
}
// XP2 test 0x231ec90
void test_0x231ec90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231ec90";
}
// XP2 test 0x1fe2670
void test_0x1fe2670() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2670";
}
// XP2 test 0x2114a20
void test_0x2114a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2114a20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::LayeredPlotCoord
// XP2 test 0x2807b20
void test_0x2807b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2807b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::SparseComponentIDGrid
// XP2 test 0x2a4df00
void test_0x2a4df00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4df00";
}
// XP2 test 0x2a4df90
void test_0x2a4df90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4df90";
}
// XP2 test 0x2a4e0c0
void test_0x2a4e0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4e0c0";
}
// XP2 test 0x2a4de10
void test_0x2a4de10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4de10";
}
// XP2 test 0x2a4db70
void test_0x2a4db70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4db70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::SparseComponentIDGridEntry
// XP2 test 0x2a4f050
void test_0x2a4f050() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4f050";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::UnitContainer
// XP2 test 0x2a4e240
void test_0x2a4e240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4e240";
}
// XP2 test 0x2a4e2d0
void test_0x2a4e2d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4e2d0";
}
// XP2 test 0x2a4e350
void test_0x2a4e350() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4e350";
}
// XP2 test 0x2a4ebe0
void test_0x2a4ebe0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a4ebe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::IInstance
// XP2 test 0x2c1c590
void test_0x2c1c590() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c1c590";
}
// XP2 test 0x2c1c630
void test_0x2c1c630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c1c630";
}
// XP2 test 0x2c1c760
void test_0x2c1c760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c1c760";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Instance
// XP2 test 0x2c26a70
void test_0x2c26a70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c26a70";
}
// XP2 test 0x2c26a90
void test_0x2c26a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c26a90";
}
// XP2 test 0x2c26aa0
void test_0x2c26aa0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c26aa0";
}
// XP2 test 0x1fe4f00
void test_0x1fe4f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4f00";
}
// XP2 test 0x26d75c0
void test_0x26d75c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26d75c0";
}
// XP2 test 0x26d74f0
void test_0x26d74f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x26d74f0";
}
// XP2 test 0x213ca00
void test_0x213ca00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x213ca00";
}
// XP2 test 0x2805b90
void test_0x2805b90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2805b90";
}
// XP2 test 0x2c29880
void test_0x2c29880() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c29880";
}
// XP2 test 0x2c27370
void test_0x2c27370() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c27370";
}
// XP2 test 0x2c28c90
void test_0x2c28c90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c28c90";
}
// XP2 test 0x2c28e00
void test_0x2c28e00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c28e00";
}
// XP2 test 0x2c283a0
void test_0x2c283a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c283a0";
}
// XP2 test 0x24227f0
void test_0x24227f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x24227f0";
}
// XP2 test 0x2c28d20
void test_0x2c28d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c28d20";
}
// XP2 test 0x2c29040
void test_0x2c29040() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c29040";
}
// XP2 test 0x2c295b0
void test_0x2c295b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c295b0";
}
// XP2 test 0x265af30
void test_0x265af30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265af30";
}
// XP2 test 0x265ae50
void test_0x265ae50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265ae50";
}
// XP2 test 0x265ae30
void test_0x265ae30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x265ae30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 50>
// XP2 test 0x2b557b0
void test_0x2b557b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b557b0";
}
// XP2 test 0x2b558c0
void test_0x2b558c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b558c0";
}
// XP2 test 0x2b557e0
void test_0x2b557e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b557e0";
}
// XP2 test 0x2b55820
void test_0x2b55820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b55820";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 50>::WeightedElement
// XP2 test 0x2b55cc0
void test_0x2b55cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b55cc0";
}
// XP2 test 0x2b55e70
void test_0x2b55e70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2b55e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::CInstance
// XP2 test 0x2c12ad0
void test_0x2c12ad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c12ad0";
}
// XP2 test 0x2c12b40
void test_0x2c12b40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2c12b40";
}
#endif // XP2 scaffold
