#include "Simulation/FoundCity/Parameters.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Religious.hpp"
#include "Simulation/Religion/Types.hpp"
#include "PlotRows.hpp"
#include "GameCore/City/Citizens.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Barbarian/Conversion.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "UnitOwnerFixture.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "Serialization/NpcStream.hpp"

#include <iostream>
#include <sstream>

namespace {
using namespace Simulation;
using GameCore::UnitTypes;
using owner_tests::check;
using owner_tests::barbarians;
using owner_tests::warrior;
using Initialization::Id;
using Initialization::Hash;
namespace init = Initialization;
constexpr PlotCoord camp{4, 4};
constexpr Id minor = 3;

struct Turns : TurnEffects {
    void BeginPlayerTurn(Id) override {}
    void BeginWorldTurn(Id) override {}
    void BeginPhase(Id) override {}
    void DoTurnActivate(Id, bool) override {}
    void DoTurn(Id) override {}
    void DoInactiveAITurn(Id) override {}
    void ReportTurn(TurnReport) override {}
    Id EndTurnBlockingState(Id, bool) override { return -1; }
    bool IsDoneTurn(Id) override { return false; }
    void DoSetTurnComplete(Id, Hash) override {}
    bool DoAutomation(Id) override { return false; }
    void DoTurnDeactivate(Id) override {}
    void EndPhase(Id) override {}
    void EndPlayerTurn(Id) override {}
    void StartEndTurnTimer() override {}
    double EndTurnSeconds() const override { return 0; }
    void ReportRound(RoundReport) override {}
    void BroadcastGameTurnComplete(GameCore::Messages::GameTurnComplete) override {}
    void EndWorldTurn(Id) override {}
    bool TestAutoPlayEndTurn() override { return false; }
    void ProcessPendingDiplomacy() override {}
};

struct Fixture : owner_tests::Fixture {
    Turns turns;
    GameCore::Game::GreatPeople people;
    Score::Eras score_eras;
    GameCore::Game::Eras world_eras{game, people, techs, culture, score_eras};
    CityTransfer::World transfers{cities, &world_eras};
    Elimination::World players{transfers, turns};
    GameCore::Map::Player::Visibility::Manager sight{game};
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{5};
    GameCore::Player::Diplomacy diplo[5];
    Contact::Manager contacts{game, relations, sessions, 6, &sight};
    ClanReports reports{game, relations};
    GameCore::AI::ValueManager defs{{0,1,2,3,4,5}};
    GameCore::Map::Improvement::Yields yields{map, defs};
    PlotYield::Player worker_player;
    GameCore::Map::Improvement::Builder builder{cities, yields};
    Simulation::Movement::Relations movement_relations{5, {0, 0, 0, 0, 0}};
    ImprovementEntry::Rules entry{builder, movement_relations, *this};
    std::vector<NpcUnitDefinition> units{{"scout", {"scout"}, 9}, {"warrior", {"melee"}, 20},
                                         {"archer", {"ranged"}, 8}, {"catapult", {"siege"}, 11}};
    NpcPlayer npc{barbarians, yields, units};
    GameCore::Barbarian::ClansManager clans{100, 1, 0};
    GameCore::Barbarian::Manager manager;
    ClanOperations rules{manager, builder};
    TribeLifecycle lifecycle{rules, lifetime};
    TribeConversion conversion{lifecycle, players, world_eras, contacts, 100, 10, 10};
    NpcGame services;
    std::vector<NpcGame::Signal> host_signals;
    std::optional<GameCore::Player::Stats> minor_stats;
    std::vector<ClanNotice> notices;
    std::vector<WorkerPlot> plots;
    std::array<WorkerYield, 1> food{{{0}}};
    std::string order;
    const Id tile = map.GetPlotIndex(camp);

    Fixture() {
        config.start_era = 0x3000;
        config.eras = {{0x4000, 1}, {0x3000, 0}, {0x5000, 2}};
        people.eras = {{1, 0}, {0, 0}, {2, 0}};
        people.current_era = 2;
        config.slots[minor] = {5, 0x10002, 0x20002, Simulation::Religion::minor_level, 3, 7};
        config.slots[barbarians].SetAsAI();
        config.slots[1].SetAsAI();
        game.InitializePlayerManager();
        for (Id i : {0, 1, barbarians}) game.ManagerInitializePlayer(i, 0);
        game.visibility = &sight;
        sight.Initialize(12, 9, true, false);
        for (Id i = 0; i < 5; ++i) {
            diplo[i].player = i;
            diplo[i].manager = &sessions;
            relations.players[i] = &diplo[i];
            sessions.players[i].ai = !config.slots[i].IsHuman();
            sessions.players[i].major = config.slots[i].IsMajor();
        }
        defs.terrains = PlotRows::terrains({{100}});
        defs.yields = {{PlotYield::food}};
        defs.terrain_changes = {{100, {PlotYield::food, 1}}};
        cities.yield_rules = &yields;
        yields.players.slots[minor] = {minor, &worker_player};
        defs.improvements = {{200}};
        for (auto& plot : yields.plots) plot.terrain = 0;
        builder.definitions.resize(1);
        builder.definitions[0].camp = true;
        yields.plots.at(tile).improvement = cities.plots.at(tile).improvement = 0;
        cities.center_district = 0;
        cities.capital_buildings = {true};
        cities.workers = [&](GameCore::City::Instance& city) {
            plots.clear();
            const auto at = city.identity.location;
            map.IterateNeighbors(at.x, at.y, 1, [&](const GameCore::Map::IInstance::Plot* p) {
                plots.push_back(WorkerPlot{p->location});
                plots.back().working_city_matches = cities.plots[p->index].working == city.key;
            });
            WorkerInputs work{city.key, plots, food};
            work.food_surplus_q8 = [] { return 0; };
            work.yield_rules = &yields;
            return work;
        };
        units[0].clan_excluded = true;
        units[2].ranged_combat = 15;
        units[3].bombard = 25;
        manager.player = &npc;
        manager.clans = &clans;
        manager.names = {{0}};
        manager.types = {{.defender="guard", .scout="scout", .melee="melee", .ranged="ranged",
                          .siege="siege", .support="support"}};
        manager.improvement = 0;
        manager.num_camps = 1;
        manager.tribes.emplace_back();
        auto& t = manager.tribes.front();
        t.index = t.name = 0;
        t.alive = true;
        t.camp = camp;
        t.bribes.resize(64);
        clans.reports = &reports;
        reports.notify = [&](ClanNotice n) { notices.push_back(n); order += 'N'; };
        lifecycle.Bind();
        conversion.stats_for = [&](Id owner) -> GameCore::Player::Stats& {
            check(owner == minor, "first status-5 slot");
            if (!minor_stats) {
                auto& state = grants.State(owner);
                state.statistics = &minor_stats.emplace(state.treasury, congress);
                minor_stats->player = &state;
                minor_stats->yields_q8.clear();
            }
            return *minor_stats;
        };
        conversion.change_owner = std::ref(transfer);
        conversion.Bind();
        conversion.Reset();
    }

    void initialize_clans() {
        services.conversion = &conversion;
        services.subscribe = [&](NpcGame::Signal signal, NpcGame::Receiver receiver) {
            check(std::get<GameCore::Barbarian::ClansManager*>(receiver) == &clans, "clan listener");
            host_signals.push_back(signal);
            return [this, signal] { std::erase(host_signals, signal); };
        };
        manager.Initialize(services);
    }

    void Run(init::Step step, Id owner, Id) override {
        if (owner != minor) return;
        switch (step) {
        case init::Step::alive_configuration: order += 'a'; break;
        case init::Step::player_report: order += 'r'; break;
        case init::Step::listeners:
            check(game.players[owner].location.IsValid(), "location before listeners");
            order += 'L';
            break;
        case init::Step::player_era_signal: order += 'E'; break;
        case init::Step::player_ai: order += 'A'; break;
        case init::Step::player_signal:
            check(grants.State(owner).max_melee == 20 && minor_stats->history.max_bombard == 25,
                  "stats before player signal");
            order += 'S';
            break;
        case init::Step::ai_post_load: order += 'P'; break;
        default: break;
        }
    }
};

void validity() {
    Fixture f;
    auto& c = f.conversion;
    auto& t = f.manager.tribes[0];
    check(t.GetTribeNameReference(f.manager) == &f.manager.names[0], "name resolves");
    t.name = -1;
    check(!t.GetTribeNameReference(f.manager), "absent name");
    t.alive = false;
    check(!c.IsTribeValidCityLocation(nullptr) && !c.CanTribeConvertToMinorCivNow(nullptr) &&
          c.IsTribeValidCityLocation(&t) && c.CanTribeConvertToMinorCivNow(&t),
          "location ignores name, points and alive");
    auto& tile = f.cities.plots[f.tile];
    tile.owner = 0;
    check(!c.IsTribeValidCityLocation(&t) && !c.CanTribeConvertToMinorCivNow(&t), "neutral founder");
    tile.owner = -1;
    f.config.slots[63].status = 5;
    check(c.CountConversionCandidatesAvailable() == 2, "counts status only");
    f.config.slots[63].status = 1;
    std::vector<Hash> events;
    c.validity_report = [&](Hash event, PlotCoord at, Id index) {
        check(at == camp && index == 0 && t.IsConversionEnabled() == (event == 0x085098eb),
              "validity report follows write");
        events.push_back(event);
    };
    t.conversion = 101;
    t.SetConversionEnabled(c, true);
    check(t.GetConversionPoints() == 101, "enable preserves progress");
    t.SetConversionEnabled(c, false);
    t.SetConversionEnabled(c, false);
    check(t.GetConversionPoints() == -1 && events.size() == 1, "disable transition");
    t.conversion = -7;
    t.SetConversionEnabled(c, false);
    check(t.conversion == -7, "negative sentinel preserved");
    c.RefreshAllTribeConversionValidity();
    check(t.conversion == 0, "dead slot re-enabled");
    f.config.slots[minor].status = 1;
    c.InitializePostLoad();
    check(t.conversion == -1 && c.CanTribeConvertToMinorCivNow(&t), "no candidate gate only in refresh");
    f.config.slots[minor].status = 5;
    c.OnTribeCreated(nullptr);
    check(t.conversion == -1, "null creation");
    c.created_log = [&](Id index) { check(!index && !t.conversion, "refresh precedes log"); };
    c.OnTribeCreated(&t);
    c.created_log = {};
    t.conversion = 99;
    tile.impassable = true;
    f.manager.tribe_created(t);
    tile.impassable = false;
    auto* city = f.cities.Create(0, {});
    t.bribes[0] = 3;
    Id expelled = 0;
    f.rules.expel = [&](GameCore::Barbarian::Instance& affected, Id owner) {
        check(&affected == &t && owner == 0 && affected.IsConversionEnabled(), "refresh before bribe expulsion");
        ++expelled;
    };
    f.clans.OnCityBuilt(city);
    t.bribes[0] = 0;
    f.game.GetSignals().city_built.Emit(city, false);
    t.bribes[0] = -1;
    f.game.GetSignals().city_built.Emit(city, true);
    check(expelled == 1, "only positive bribe timer expels");
    check(events == std::vector<Hash>{0xb0c7744c,0x085098eb,0xb0c7744c,0x085098eb,0xb0c7744c,0x085098eb},
          "creation and city listeners refresh validity");
}

void manager_lifecycle() {
    Fixture f;
    NpcGame game;
    game.conversion = &f.conversion;
    game.occupants = &f.grants.occupants;
    int count = 0;
    game.subscribe = [&](NpcGame::Signal, NpcGame::Receiver) {
        check(f.clans.m_iUniqueUnitClaimCounter == 0 && f.clans.GetConversionPointThreshold() == 151,
              "manager resets conversion before subscribing");
        ++count;
        return [&] { --count; };
    };
    f.grants.economic = Economic{150};
    f.conversion.standard_points = 101;
    f.clans.m_iUniqueUnitClaimCounter = 8;
    f.manager.Initialize(game);
    auto& signals = f.game.GetSignals();
    check(count == 8 && !signals.city_built.Empty() && !signals.turn_ended.Empty() && !signals.barbarian_tribe_stole_tech.Empty() &&
          !signals.barbarian_tribe_claimed_unique_unit.Empty() && !signals.barbarian_tribe_converted_to_civ.Empty() &&
          f.manager.tribes.size() == 1, "eight host and five live listeners preserve tribes");
    f.manager.tribes[0].conversion = -1;
    f.manager.InitializePostLoad();
    check(f.manager.tribes[0].conversion == 0, "post-load refreshes active clans");
    f.clans.m_iUniqueUnitClaimCounter = 4;
    f.npc.remove_tree = [&](unsigned) {
        check(!count && f.clans.m_iUniqueUnitClaimCounter == 4, "clan disconnect before tribe reset");
    };
    f.manager.Uninitialize();
    check(!f.clans.m_iUniqueUnitClaimCounter && f.manager.tribes.empty(), "conversion reset after tribes");
    check(signals.city_built.Empty() && signals.turn_ended.Empty() && signals.barbarian_tribe_stole_tech.Empty() &&
          signals.barbarian_tribe_claimed_unique_unit.Empty() && signals.barbarian_tribe_converted_to_civ.Empty(),
          "release live listeners");
    GameCore::Game::Capabilities::Manager caps;
    f.game.capability_manager = &caps;
    f.clans.m_iUniqueUnitClaimCounter = 7;
    f.manager.Initialize(game);
    check(!count && signals.city_built.Empty() && signals.turn_ended.Empty() && !f.clans.m_iUniqueUnitClaimCounter, "inactive capability still resets conversion");
    auto& restored = f.manager.tribes.emplace_back();
    restored.conversion = 6;
    f.manager.InitializePostLoad();
    check(restored.conversion == 6, "inactive clans skip post-load refresh");
    f.manager.player = &f.npc;
    restored.name = restored.index = 0;
    restored.camp = camp;
    restored.alive = true;
    restored.scouts = 1;
    const auto calls = f.gameplay.calls;
    f.clans.game_started = [] { throw std::logic_error("inactive clans at game start"); };
    f.manager.OnGameStarted({});
    restored.OnTurnActivate(f.manager, f.gameplay);
    check(restored.conversion == 6 && f.gameplay.calls == calls && restored.turns_since_spawn == 1,
          "disabled mode skips conversion RNG even with a bound manager");
}

void clan_events() {
    Fixture f;
    auto& t = f.manager.tribes[0];
    auto& clans = f.clans;
    std::vector<std::pair<ClanLog, Id>> log;
    f.reports.log = [&](ClanLog event, Id index, Id subject, Id other) {
        check(index == 0 && other == -1, "clan log subject");
        log.emplace_back(event, subject);
    };
    clans.OnTribeStoleTech(nullptr, 1);
    clans.OnTribeClaimedUniqueUnit(nullptr, 2);
    clans.OnTribeConvertedToCiv(nullptr, minor);
    check(log.empty(), "ignore null tribes");
    clans.OnTribeStoleTech(&t, 1);
    clans.OnTribeClaimedUniqueUnit(&t, 2);
    clans.OnTribeConvertedToCiv(&t, minor);
    const std::vector<std::pair<ClanLog, Id>> expected{
        {ClanLog::stole_tech, 1}, {ClanLog::claimed_unit, 2}, {ClanLog::converted, minor}};
    check(log == expected && t.alive && t.clan_techs.empty() && clans.unique_claims.empty(),
          "event handlers only log");
    log.clear();
    const auto city_listener = clans.m_kOnCityBuilt.get();
    f.initialize_clans();
    clans.SubscribeToSignals();
    check(f.host_signals.size() == 8 && city_listener && clans.m_kOnCityBuilt.get() == city_listener,
          "manager setup keeps the single live city listener");
    f.processor.turn = 17;
    f.game.GetSignals().barbarian_tribe_stole_tech.Subscribe([&](auto* tribe, Id tech) {
        check(tribe == &t && t.HasClanTech(tech) && t.steal_cooldown == 17 && log.size() == 1,
              "theft signal follows ownership and temporary turn stamp");
    });
    t.StealTech(f.manager, 1);
    t.StealTech(f.manager, 1);
    clans.unique_claims = {{UnitTypes{2}}};
    f.conversion.TribeClaimUniqueUnit(0, 0);
    f.game.GetSignals().barbarian_tribe_converted_to_civ.Emit(&t, minor);
    check(log == expected && clans.unique_claims[0].m_iTurnClaimed == 17, "live listeners and duplicate theft gate");
    f.unchanged_rng();
}

void city_placement(bool transfer) {
    Fixture f;
    auto& t = f.manager.tribes.front();
    const Id owner = transfer ? 1 : 0;
    f.yields.players.slots[owner] = {owner, &f.worker_player};
    if (transfer) f.initialize_clans();
    t.bribes[owner] = 3;
    t.conversion = 90;
    std::string trace;
    f.conversion.validity_report = [&](Hash event, PlotCoord where, Id index) {
        check(event == 0xb0c7744c && where == camp && index == 0, "nearby placement blocks conversion");
        trace += 'V';
    };
    constexpr PlotCoord from{6, 4}, to{7, 4};
    auto& unit = *f.grants.InitUnit(barbarians, warrior, from);
    unit.barbarian_tribe = t.index;
    unit.operations.queue.emplace_back(7, 0, SkipTurn::hold, -1);
    f.yields.plots.at(f.map.GetPlotIndex(from)).owner = owner;
    auto& player = f.grants.State(barbarians).movement;
    auto& moving = f.moving(unit);
    moving.activity = SkipTurn::sleep;
    SkipTurn::Context context{};
    context.owner = barbarians;
    context.unit_id = unit.id;
    context.map = &f.map;
    context.skip_id = 7;
    GameCore::Pathfinder::ResultNodeArray cache;
    SkipTurn::MoveServices moves{player, f};
    SkipTurn::FormationState group{player.formations.at(*moving.formation), from, {}};
    GameCore::Unit::Operations::Manager actor{moving, unit.operations, &cache, context, f, &group, &moves};
    group.find = [&](unsigned id) { return id == unit.id ? &actor : nullptr; };
    f.lifecycle.operations = [&](auto& found) -> GameCore::Unit::Operations::Manager& {
        check(&found == &unit && !t.IsConversionEnabled(), "refresh before owner expulsion");
        return actor;
    };
    moves.validate = [&](const auto&, auto, unsigned, PlotCoord* dest, int, auto) {
        *dest = to;
        return 2;
    };
    moves.placement = [&](auto&, auto dest, auto options, auto) {
        trace += 'E';
        return f.grants.Set(unit, dest, options);
    };
    auto& built = f.game.GetSignals().city_built;
    auto disconnect = built.Subscribe([&](auto* city, bool transferred) {
        check(city->key.owner == owner && transferred == transfer, "placement forwards owner and transfer status");
        check(unit.GetLocation() == to && moving.activity == SkipTurn::awake && unit.operations.queue.empty(),
              "city listener moved the bribed tribe unit, cleared its queue and woke it");
        trace += 'B';
    });
    f.cities.dispatch = [&](FoundCity::Step step, auto*, auto*, Id) {
        if (step == FoundCity::Step::created) trace += 'C';
    };
    auto* city = f.cities.Create(owner, {}, PlotCoord{5, 4}, transfer);
    check(city && trace == "VEBC", "one clan response inside city_built before the created step");
    disconnect();
    f.clans.Uninitialize();
    t.conversion = 42;
    built.Emit(city, transfer);
    check(t.conversion == 42 && trace == "VEBC" && built.Empty(), "no stale listener after disconnect");
    f.unchanged_rng();
}

void raid_turn_end() {
    Fixture f;
    f.initialize_clans();
    auto& t = f.manager.tribes.front();
    std::map<unsigned, NpcUnit> views;
    f.npc.BindUnits(f.lifetime, views);
    f.units[warrior].tags.push_back("guard");
    auto& ended = f.game.GetSignals().turn_ended;
    t.last_raid = -1;
    f.clans.OnGameTurnEnded(UINT32_MAX);
    check(views.empty(), "empty camp gets no defender");
    auto* visitor = f.grants.InitUnit(0, warrior, camp);
    t.last_raid.reset();
    ended.Emit(0);
    t.last_raid = -1;
    ended.Emit(1);
    t.alive = false;
    ended.Emit(UINT32_MAX);
    t.alive = true;
    t.camp = {-9999, -9999};
    ended.Emit(UINT32_MAX);
    t.camp = camp;
    check(views.empty() && visitor->GetLocation() == camp, "raid property, turn, alive and map gates");
    f.processor.turn = 42;
    t.stats.resize(64);
    TurnUnit raider{f.moving(*visitor), visitor->health, visitor->operations};
    raider.location = visitor->GetLocation();
    raider.movement.remaining_q8 = 256;
    check(f.rules.CanStartRaid(raider) && f.rules.StartRaid(&raider) && t.last_raid == 42,
          "legal raid writes current turn");
    ended.Emit(42);
    check(visitor->GetLocation() != camp && views.size() == 1 && views.begin()->second.GetAIType() == 4 &&
          views.begin()->second.record->GetLocation() == camp &&
          views.begin()->second.record->GetBarbarianTribeIndex() == 0, "expel before creating defender");
    ended.Emit(42);
    check(views.size() == 1 && t.last_raid == 42, "own defender blocks replacement, property preserved");
    f.unchanged_rng();
}

void percent_and_era() {
    Fixture f;
    auto& c = f.conversion;
    auto& t = f.manager.tribes[0];
    f.grants.economic = Economic{150};
    f.clans.m_iUniqueUnitClaimCounter = 12;
    c.standard_points = 101;
    c.Reset();
    check(!f.clans.m_iUniqueUnitClaimCounter && f.clans.GetConversionPointThreshold() == 151, "scaled points and counter");
    t.conversion = 150;
    check(t.GetConversionPercent(c) == 99, "truncated percent");
    t.conversion = 303;
    check(t.GetConversionPercent(c) == 200, "uncapped percent");
    f.clans.m_iConversionPointThreshold = 0;
    check(!t.GetConversionPercent(c), "threshold guard");
    f.clans.m_iConversionPointThreshold = 5;
    t.conversion = -1;
    check(t.GetConversionPercent(c) == -20, "signed percent");
    t.conversion = INT32_MAX;
    check(t.GetConversionPercent(c) == -20, "signed product wrap");
    GameCore::Game::Capabilities::Manager caps;
    f.game.capability_manager = &caps;
    check(!t.GetConversionPercent(c), "inactive percent");
    c.InitializePostLoad();
    c.DoTurnActivate(true);
    check(t.conversion == INT32_MAX && !f.clans.m_iUniqueUnitClaimCounter, "inactive post-load and turn");
    check(c.GetCurrentEra() == 2, "current era");
    for (Id era : {0, -1}) {
        f.people.current_era = era;
        check(c.GetCurrentEra() == 1, "first chronological era fallback");
    }
}

void stats_and_training() {
    Fixture f;
    auto& c = f.conversion;
    auto& t = f.manager.tribes[0];
    auto& player = f.grants.State(minor);
    player.max_melee = 22;
    c.PopulatePlayerStatsFromTribe(minor, nullptr);
    check(player.max_melee == 22 && !player.max_ranged && !f.minor_stats->history.max_bombard,
          "null tribe updates zero maxima");
    f.units.push_back({"engineer", {"support"}, 24});
    f.units.back().can_ever_train = false;
    f.units.push_back({"guard", {"guard"}, 21});
    f.units.back().ranged_combat = 18;
    f.units[0].bombard = 30;
    check(!c.CanTribeTrainUnit(nullptr, 4) && !c.CanTribeTrainUnit(&t, -1) &&
          !c.IsUnitAllowedByTribeData(&t, 4), "missing training row");
    c.conditions = {{1, 4, 1}, {0, 4, 1, 2}, {0, 4, 5}};
    f.units[2].major_only = true;
    check(!c.IsUnitAllowedByTribeData(&t, 4), "first matching replacement must be trainable");
    f.units[2].major_only = false;
    check(c.IsUnitAllowedByTribeData(&t, 4) && c.CanTribeTrainUnit(&t, 4), "clan condition override");
    c.PopulatePlayerStatsFromTribe(minor, &t);
    check(player.max_melee == 24 && player.max_ranged == 18 && f.minor_stats->history.max_bombard == 30,
          "independent maxima include support, defender and scout");
    f.config.civilizations[0x12345] = 0;
    f.config.slots[0].civilization = 0x12345;
    c.civilization_traits = {{0x12345, 7}};
    f.units[4].trait_hash = 7;
    check(!c.IsUnitAllowedByTribeData(&t, 4), "trait of an ever-alive major");
    f.clans.unique_claims = {{UnitTypes{4}, 0}};
    check(c.CanTribeTrainUnit(&t, 4), "claim bypasses condition checks");
    c.conditions = {{0, 1, 1}};
    auto* old = f.grants.InitUnit(barbarians, warrior, camp);
    old->barbarian_tribe = 0;
    old->operations.delayed_death = true;
    check(!c.IsUnitAllowedByTribeData(&t, warrior), "per-tribe count includes delayed death");
}

void claims() {
    Fixture f;
    auto& c = f.conversion;
    auto& t = f.manager.tribes[0];
    auto& rows = f.clans.unique_claims;
    const auto& empty = rows.emplace_back();
    check(empty.m_eUnitType == UnitTypes{-1} && empty.m_iTribeIndex == -1 && empty.m_iTurnClaimed == -1,
          "new claim has three independent negative sentinels");
    f.config.civilizations = {{0xa001, 0}, {0xa002, 1}, {0xa003, 2}};
    f.config.slots[0].civilization = 0xa001;
    f.config.slots[1].civilization = init::none;
    f.processor.players[0].alive = false;
    f.game.InitializeLists();
    c.civilization_traits = {{0xa001,10}, {0xa002,10}, {0xa003,10}, {0xa001,11},
                             {0xa002,GameCore::Utilities::MakeHash("TRAIT_BARBARIAN")}};
    f.units[0].trait_hash = 10;
    f.units[1].trait_hash = 11;
    f.units[2].trait_hash = GameCore::Utilities::MakeHash("TRAIT_BARBARIAN");
    c.RebuildUniqueUnitClaimList();
    check(rows.size() == 2 && rows[0].m_eUnitType == UnitTypes{0} && rows[1].m_eUnitType == UnitTypes{0} && rows[1].m_iTurnClaimed == -1 &&
          c.CountTribeUniqueUnitClaims(-1) == 2, "ordered joins, duplicates, excluded and dead majors");
    rows.clear();
    c.OnGameStarted();
    check(rows.size() == 2, "active game start rebuild");
    f.clans.game_started();
    f.processor.turn = 36;
    Id signals = 0;
    auto unsubscribe = f.game.GetSignals().barbarian_tribe_claimed_unique_unit.Subscribe([&](GameCore::Barbarian::Instance* target, Id unit) {
        check(target == &t && !unit && rows[1].m_iTurnClaimed == 36 && rows[1].m_iTribeIndex == 0,
              "claim written before signal");
        ++signals;
    });
    c.TribeClaimUniqueUnit(-1, 0);
    c.TribeClaimUniqueUnit(0, -1);
    c.TribeClaimUniqueUnit(0, 2);
    c.TribeClaimUniqueUnit(5, 0);
    c.TribeClaimUniqueUnit(0, 1);
    check(signals == 1 && rows[0].m_iTribeIndex == 5 && c.CountTribeUniqueUnitClaims(0) == 1,
          "missing tribe still writes valid row");
    c.ClearTribeUniqueUnitClaim(0);
    check(rows[0].m_iTurnClaimed == -1 && rows[1].m_iTribeIndex == -1 && rows[1].m_eUnitType == UnitTypes{0}, "clear all duplicate rows");
    unsubscribe();
    f.techs.definitions = {{1, 2}};
    f.culture.definitions = {{1, 1}};
    check(c.GetUnitEraAvailable(-1) == -1 && !c.GetUnitEraAvailable(0), "no prerequisite era");
    f.units[0].civic = 0;
    check(c.GetUnitEraAvailable(0) == 1, "civic era");
    f.units[0].tech = 0;
    f.people.current_era = 0;
    check(c.GetUnitEraAvailable(0) == 2 && !c.CanTribeClaimUniqueUnit(&t, 0), "tech and chronology");
    f.people.current_era = 2;
    check(c.CanTribeClaimUniqueUnit(&t, 0) && !c.CanTribeClaimUniqueUnit(nullptr, 0) &&
          !c.CanTribeClaimUniqueUnit(&t, 4), "equal era and valid references");
    f.units[0].tags = {"other"};
    check(!c.CanTribeClaimUniqueUnit(&t, 0), "tag required");
    f.units[0].tags = {"support"};
    f.units[0].civic = f.units[0].tech = -1;
    check(c.CanTribeClaimUniqueUnit(&t, 0), "optional support tag");
    t.alive = false;
    check(c.SelectNextTribeToClaimUniqueUnit() == -1 && !f.gameplay.calls, "dead tribes excluded");
    t.alive = true;
    f.units[2].ranged_combat = 0;
    check(!c.AttemptTribeClaimUniqueUnit(t) && !f.gameplay.calls, "both strengths required");
    f.units[2].ranged_combat = 15;
    f.units[0].can_ever_train = false;
    f.units[0].combat = 23;
    check(!c.AttemptTribeClaimUniqueUnit(t) && !f.gameplay.calls, "above scaled strength limit");
    f.units[0].combat = 22;
    check(c.AttemptTribeClaimUniqueUnit(t) && rows[1].m_iTribeIndex == 0 && f.gameplay.seed == 0x9a47de98,
          "zero-weight roll falls through to last row");
    f.manager.tribes.push_back(t);
    f.manager.tribes.back().index = 1;
    check(c.SelectNextTribeToClaimUniqueUnit() == 1 && f.gameplay.seed == 0x57fc46f1,
          "one existing claim halves weight");
}

void rejections() {
    Fixture f;
    auto& c = f.conversion;
    auto& t = f.manager.tribes[0];
    c.ConvertTribeToMinorCiv(nullptr);
    t.name = -1;
    c.ConvertTribeToMinorCiv(&t);
    t.name = 0;
    f.cities.plots[f.tile].water = true;
    c.ConvertTribeToMinorCiv(&t);
    check(f.config.slots[minor].status == 5 && t.alive, "invalid location or name preserves slot");
    f.cities.plots[f.tile].water = false;
    f.config.slots[minor].status = 2;
    c.ConvertTribeToMinorCiv(&t);
    check(!f.game.players[minor].initialized && t.alive, "no reserved minor");
    f.config.slots[minor].status = 5;
    f.game.manager_initialized = false;
    c.ConvertTribeToMinorCiv(&t);
    check(f.config.slots[minor].status == 1 && !f.game.players[minor].initialized &&
          t.alive && f.manager.num_camps == 1, "failed initialization leaves slot consumed");
    f.unchanged_rng();
}

void convert() {
    Fixture f;
    auto& c = f.conversion;
    auto& t = f.manager.tribes[0];
    f.config.slots[4].status = 5;
    f.sight.SetGroupRevealed(Visibility::combined, 0, f.tile, true);
    f.sight.SetGroupRevealed(Visibility::combined, barbarians, f.tile, true);
    auto tribe_unit = [&](Id type, Id x) -> GameCore::Unit::Instance& {
        auto* u = f.grants.InitUnit(barbarians, type, {x, 4});
        u->barbarian_tribe = 0;
        return *u;
    };
    const auto foreign = f.grants.InitUnit(1, warrior, camp)->id;
    auto& old = tribe_unit(warrior, 4);
    old.health.damage = 25;
    auto& excluded = tribe_unit(0, 5);
    auto& unrelated = tribe_unit(warrior, 6);
    unrelated.barbarian_tribe = 1;
    auto& dead = tribe_unit(warrior, 7);
    dead.health.damage = 100;
    auto& delayed = tribe_unit(warrior, 8);
    delayed.operations.delayed_death = true;
    auto* remote = &tribe_unit(warrior, 9);
    c.slot_changed = [&](Id id) {
        check(id == minor && f.config.slots[id].status == 1 && !f.game.players[id].initialized, "slot report");
        f.order += 'B';
    };
    Components::Context context;
    Components::Game registry(context, {});
    registry.rules->Register("PLAYERS", {});
    registry.rules->Initialize();
    f.game.components = &registry;
    auto* rules = GameCore::Rules::Players::Instance::Get(*registry.rules);
    check(rules, "registered rules for player introduction");
    rules->introduced = [&](GameCore::Player::Instance& player, Hash reason) {
        check(&player == &f.game.players[minor] && reason == 0xc6b5c993 && t.alive,
              "introduction before removal");
        f.order += 'I';
    };
    c.validity_report = [&](Hash event, PlotCoord at, Id) {
        check(!t.alive && event == 0xb0c7744c && at == camp && f.cities.plots[f.tile].city &&
              !old.operations.IsDelayedDeath() && f.grants.State(1).units.at(foreign).operations.location != camp,
              "expulsion and guarded removal before founding refresh");
        f.order += 'F';
    };
    f.transfer.unit_signal = [&](auto& next) {
        check(next.owner == minor && !next.levied && f.moving(next).GetOriginalOwner() == barbarians,
              "unit transfer before original owner update");
        f.order += 'U';
    };
    f.game.GetSignals().barbarian_tribe_converted_to_civ.Subscribe([&](auto* tribe, Id id) {
        check(!tribe->alive && id == minor && f.grants.State(id).units.size() == 2, "post-load conversion signal");
        f.order += 'T';
    });
    f.contacts.report = [&](Hash, GameCore::Player::ComponentID source, Id, Id second) {
        check(second == minor && source == UnitLifetime::empty, "contact without moving unit");
        f.order += 'M';
    };
    f.grants.entry = &f.entry;
    t.bribes[minor] = 1;
    f.rules.expel = [&](auto& tribe, Id owner) {
        check(&tribe == &t && !t.IsConversionEnabled() && owner == minor, "conversion refresh precedes expulsion");
        f.order += 'X';
    };
    c.ConvertTribeToMinorCiv(&t);
    check(f.order == "BaraLEASIFXUUPTMMNM", "conversion and contact order");
    check(f.grants.State(minor).statistics == &*f.minor_stats &&
          f.minor_stats->GetPlayer() == &f.grants.State(minor), "minor statistics use the live roster");
    f.game.components = nullptr;
    check(f.game.lists.minors == std::vector<Id>{minor} && f.config.slots[4].status == 5 &&
          f.game.players[minor].difficulty == 7 && f.game.players[minor].era == 2 &&
          f.processor.alive_order.back() == minor && f.game.players[minor].capital == camp,
          "minor roster, start, difficulty and era");
    auto& city = f.cities.players.at(minor).cities.begin()->second;
    check(city.identity.capital && city.original_capital && city.city.population == 1 &&
          f.cities.plots[f.tile].owner == minor && f.yields.plots[f.tile].owner == minor &&
          f.yields.plots[f.tile].improvement == -1 &&
          !f.manager.num_camps && !t.IsConversionEnabled(), "capital, territory and guarded removal");
    check(old.operations.IsDelayedDeath() && remote->operations.IsDelayedDeath() &&
          !excluded.operations.IsDelayedDeath() && !unrelated.operations.IsDelayedDeath() &&
          !dead.operations.IsDelayedDeath() && delayed.operations.IsDelayedDeath(), "unit filters");
    auto& replacement = f.grants.State(minor).units.begin()->second;
    check(replacement.health.damage == 25 && replacement.operations.location == camp &&
          f.moving(replacement).GetOriginalOwner() == minor && replacement.processed_turn, "new unit fields");
    check(f.diplo[0].met[minor] && f.diplo[barbarians].met[minor] && !f.diplo[1].met[minor] &&
          f.notices == std::vector<ClanNotice>{{0xada8bc3f, 0, 0, camp, minor}}, "revealed contacts and notice");
    f.unchanged_rng();
}

void convertedPlayerAi() {
    using GameCore::Context::Globals;
    auto* oldContext = Globals::GetContext();
    auto* oldGame = Globals::GetGame();
    Fixture f;
    Test::DefinitionContext context(f.game);
    context.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    GameCore::Game::Instance active;
    Globals::ms_pkCurrentGame = &active;
    auto& ai = context.global_ai;
    active.global_ai = &ai;
    ai.Initialize();
    CityTransfer::Player participant{f.transfers, minor};
    CityTransfer::Roster roster{participant};
    auto& actor = f.game.players[minor];
    auto& tribe = f.manager.tribes.front();
    std::string order;
    f.game.GetSignals().player_initialized.Subscribe([&](auto* player) {
        const auto* governors = GameCore::AI::Governors::Find(actor);
        check(actor.owned_ai_systems && actor.ai_control && actor.ai_control->IsInitialized() &&
              actor.ai_control->owner == &actor && actor.unit_planning->IsInitialized() &&
              actor.military_ai->boundTo(actor) && actor.behavior_trees->GetOwner() == &actor &&
              roster.city_manager == actor.GetCityManager() && roster.city_manager->IsInitialized() &&
              roster.manager.ai_control == actor.ai_control && actor.era == 2 && !actor.ai_control->turn_cache,
              "converted minor owns initialized managers before post-load");
        check(player == &actor && governors && governors->boundTo(actor) && f.minor_stats &&
              ai.GetEspionageManager().empty() && ai.GetReligiousManager().empty(),
              "AI startup and stats precede player initialization signal");
        order += 'S';
    });
    f.game.GetSignals().player_introduced.Subscribe([&](const auto* player, int reason) {
        const GameCore::PlayerTypes owner{minor};
        check(player == &actor && unsigned(reason) == 0xc6b5c993 && tribe.alive &&
              ai.GetEspionageManager().GetEspionageAi(owner).GetOwner() == owner &&
              ai.GetReligiousManager().GetReligiousAi(owner).GetOwner() == owner,
              "introduction binds both AI managers before clan removal");
        order += 'I';
    });
    f.conversion.ConvertTribeToMinorCiv(&tribe);
    check(order == "SI" && !tribe.alive && actor.ai_control->turn_cache &&
          !actor.ai_control->listeners.empty() && f.order.find('P') == std::string::npos,
          "converted minor rebuilds its controller turn listeners after founding");
    auto& capital = f.cities.players.at(minor).cities.begin()->second;
    check(capital.HasCityBuildAI() && capital.GetCityBuildAI().GetCity() == &capital, "the converted capital uses the activated player city manager");
    capital.ReleaseCityBuildAI();
    ai.Uninitialize();
    check(ai.GetEspionageManager().empty() && ai.GetReligiousManager().empty(), "converted AI releases");
    f.unchanged_rng();
    Globals::ms_pkCurrentGame = oldGame;
    Globals::ms_pkCurrentContext = oldContext;
}

void failed_founding() {
    Fixture f;
    f.cities.center_district = -1;
    bool signaled = false;
    f.game.GetSignals().barbarian_tribe_converted_to_civ.Subscribe([&](auto*, Id id) { signaled = id == minor; });
    f.conversion.ConvertTribeToMinorCiv(&f.manager.tribes[0]);
    check(signaled && f.cities.players.at(minor).cities.empty() && f.processor.players[minor].alive &&
          !f.manager.tribes.front().alive && !f.manager.num_camps, "failed city does not roll back conversion");
}

void activation() {
    Fixture f;
    auto& c = f.conversion;
    auto& tribes = f.manager.tribes;
    f.gameplay.Initialize(123);
    c.DoTurnActivate(false);
    check(!f.clans.m_iUniqueUnitClaimCounter && !f.gameplay.calls, "non-first turn");
    c.DoTurnActivate(true);
    check(f.clans.m_iUniqueUnitClaimCounter == 1 && !f.gameplay.calls, "no conversion draw under threshold");
    std::stringstream checkpoint;
    Serialization::OStream out{checkpoint, f.defs, {}};
    out << *f.manager.GetClansManager();
    c.Reset();
    check(!f.clans.m_iUniqueUnitClaimCounter, "reset before loading claim interval");
    Serialization::IStream in{checkpoint, f.defs, {}};
    in >> *f.manager.EditClansManager();
    check(f.clans.m_iUniqueUnitClaimCounter == 1 && !f.gameplay.calls, "restored counter precedes next claim");
    tribes[0].conversion = 200;
    tribes.push_back(tribes[0]);
    auto& other = tribes[1];
    other.index = 1;
    other.camp = {10, 4};
    other.conversion = 100;
    f.manager.num_camps = 2;
    c.standard_claim_interval = 2;
    f.processor.turn = 21;
    f.clans.unique_claims = {{UnitTypes{1}}};
    std::string trace;
    f.game.GetSignals().barbarian_tribe_converted_to_civ.Subscribe([&](auto* t, Id) {
        check(!t->index && !t->alive && other.conversion == -1 && f.gameplay.calls == 1,
              "roll 180 of 300 picks heavier first tribe, refresh disables others");
        trace += 'C';
    });
    f.game.GetSignals().barbarian_tribe_claimed_unique_unit.Subscribe([&](auto* t, Id unit) {
        check(t->index == 1 && unit == 1 && f.clans.m_iUniqueUnitClaimCounter == 2, "only surviving tribe claims");
        trace += 'U';
    });
    c.log_stats = [&] { trace += 'L'; };
    c.DoTurnActivate(true);
    check(trace == "CUL" && !f.clans.m_iUniqueUnitClaimCounter && f.gameplay.seed == 0x636dd2d6 &&
          f.gameplay.calls == 3 && f.clans.unique_claims[0].m_iTurnClaimed == 21,
          "conversion, tribe roll, unit roll, reset and log");
    c.DoTurnActivate(true);
    c.DoTurnActivate(true);
    c.DoTurnActivate(true);
    check(f.clans.m_iUniqueUnitClaimCounter == 3 && f.gameplay.calls == 5,
          "failed claim keeps elapsed count and retries next activation");
}

void turn_binding() {
    Fixture f;
    auto& owner = f.grants.State(barbarians);
    NpcKnowledge knowledge{f.techs, f.culture, owner.techs, owner.culture};
    f.manager.knowledge = &knowledge;
    f.clans.increment_chance = 0;
    auto& t = f.manager.tribes[0];
    t.conversion = 99;
    f.manager.DoTurnActivate(3, true, f.gameplay);
    check(f.gameplay.calls == 0 && t.conversion == 99, "priority gate");
    f.manager.DoTurnActivate(4, true, f.gameplay);
    check(!t.alive && t.turns_since_spawn == 1 && f.game.players[minor].capital == camp &&
          f.gameplay.calls == 2 && f.gameplay.seed == 0x57fc46f1 && !f.map_rng.calls,
          "tribe growth crosses threshold before singleton selection");
}

void selection_edges() {
    Fixture f;
    auto& tribes = f.manager.tribes;
    tribes.front().alive = false;
    tribes.front().conversion = 100;
    tribes.push_back(tribes.front());
    tribes[1].alive = true;
    tribes[1].index = 1;
    tribes[1].camp = {10, 4};
    tribes[1].conversion = 65536;
    f.conversion.DoTurnActivate(true);
    check(f.game.players[minor].capital == camp && tribes[1].alive &&
          f.gameplay.calls == 1 && f.gameplay.seed == 0x9a47de98,
          "dead conversion candidate and 16-bit sum truncation");

    Fixture rejected;
    auto& t = rejected.manager.tribes.front();
    t.conversion = 100;
    rejected.config.slots[minor].status = 1;
    rejected.conversion.DoTurnActivate(true);
    check(t.alive && rejected.gameplay.calls == 1 && rejected.clans.m_iUniqueUnitClaimCounter == 1,
          "selection consumes RNG even if no slot remains");
    rejected.cities.plots[rejected.tile].impassable = true;
    rejected.conversion.DoTurnActivate(true);
    check(rejected.gameplay.calls == 1, "invalid location excluded before draw");
}

} // namespace

int main() {
    validity();
    manager_lifecycle();
    clan_events();
    city_placement(false);
    city_placement(true);
    raid_turn_end();
    percent_and_era();
    stats_and_training();
    claims();
    rejections();
    convert();
    convertedPlayerAi();
    failed_founding();
    activation();
    turn_binding();
    selection_edges();
    std::cout << "tribe_conversion checks passed\n";
}
