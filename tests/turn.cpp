#include "c6/turn.hpp"

#include "c6/game.hpp"
#include "c6/upkeep.hpp"
#include "c6/production.hpp"

#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

using c6::PlayerTurn;
using c6::Processor;
using Id = std::int32_t;
constexpr std::uint32_t reason = 0xb6fa1284u;

void check(bool condition, std::string_view message) {
    if (!condition) {
        throw std::runtime_error(std::string(message));
    }
}

constexpr PlayerTurn human{.valid = true, .alive = true, .human = true, .major = true};
constexpr PlayerTurn npc{.valid = true, .alive = true};

// The capture used an external policy. Queue the NPC completion on the first
// update and leave it pending until the caller processes the message.
struct Fixture : c6::TurnEffects {
    Processor state;
    c6::PlayerTurnManager* activation = nullptr;
    c6::Game game;
    std::vector<std::string> trace;
    std::vector<c6::TurnReport> reports;
    Id pending = -1;
    bool ai_processing = false;
    Id unready = -1;
    bool exercise_world_hook = false;
    bool npc_done = false;
    std::uint32_t waiting = 0;

    Fixture() {
        state.players[0] = human;
        state.players[1] = human;
        state.players[62] = npc;
        state.players[63] = npc;
        game.initialized = true;
        game.gameplay.Initialize(11);
        game.map.Initialize(22);
        game.policy.Initialize(33);
        game.cities.try_emplace(9, 1, 3839);
    }

    std::string snapshot() {
        std::istringstream input("snapshot");
        std::ostringstream output;
        c6::game_command(input, output, game);
        return output.str();
    }

    void BeginPlayerTurn(Id id) override {
        const auto& p = state.players[id];
        check(p.needs_activation && p.first_activation && p.needs_activation_event &&
                  !p.automation_processed && !p.turn_complete && !p.game_turn_complete &&
                  p.turn_updates == 0 && p.ai_updates == 0 && p.blocking_state == 0,
              "turn state must be reset before player upkeep");
        trace.push_back("begin " + std::to_string(id) + " on " + std::to_string(state.turn));
    }

    void BeginWorldTurn(Id turn) override {
        check(state.phase == -1 && state.IsNewTurn() && state.ActivePlayer() == -1,
              "world upkeep must precede activation and flag clearing");
        trace.push_back("world " + std::to_string(turn));
        if (exercise_world_hook) {
            // Controlled side effects to catch skipped or repeated callbacks.
            game.gameplay.Get(5);
            ++game.cities.at(9).growth.food_q8;
        }
    }

    void BeginPhase(Id phase) override {
        check(state.phase == 0 && phase == state.phase && state.ActivePlayer() == -1,
              "unexpected phase at phase begin");
        for (const auto& p : state.players) {
            check(p.phase_updates == 0, "phase counter survived phase begin");
        }
        trace.emplace_back("begin phase");
    }

    void DoTurnActivate(Id id, bool first) override {
        check(first == (state.players[id].phase_updates == 0) &&
                  !state.players[id].first_activation &&
                  state.players[id].IsTurnActiveAndUpdated(),
              "activation event must be consumed before the player callback");
        if (activation) {
            check(id == 0, "test activation manager bound to another player");
            activation->DoTurnActivate(first);
        }
        ai_processing = !state.players[id].human;
        trace.push_back("activate " + std::to_string(id));
    }

    void DoTurn(Id id) override {
        const auto& p = state.players[id];
        check(p.active && p.IsTurnActiveComplete(), "turn update before activation");
        if (!p.human && !npc_done && !p.turn_complete) {
            if (pending == -1) {
                pending = id;
            } else {
                check(pending == id, "another NPC ran with an undrained request");
                ++waiting;
            }
        }
        trace.push_back("update " + std::to_string(id));
    }

    void DoInactiveAITurn(Id id) override {
        check(!state.players[id].active, "inactive AI called on active player");
        trace.push_back("inactive " + std::to_string(id));
    }

    void ReportTurn(c6::TurnReport report) override {
        const auto& player = state.players[report.player];
        using enum c6::TurnReport::Type;
        if (report.type == activated) {
            check(player.active && !player.needs_activation_event,
                  "report preceded activation flag consumption");
            if (!report.subtype) {
                check(trace.back() == "activate " + std::to_string(report.player),
                      "activation report precedes manager");
            }
        } else if (report.type == deactivated) {
            check(!player.active && trace.back() == "deactivate " + std::to_string(report.player),
                  "deactivation report precedes manager");
        }
        reports.push_back(report);
    }

    std::int32_t EndTurnBlockingState(Id id, bool refresh) override {
        const auto& p = state.players[id];
        if (p.phase_updates == 1) {
            check(p.blocking_state == -1, "first phase update must invalidate blocking state");
        }
        check(refresh == !p.turn_complete, "completed turns must reuse the blocker query");
        return 17;
    }

    bool IsDoneTurn(Id id) override {
        check(!state.players[id].human && !state.players[id].turn_complete,
              "unexpected NPC query");
        return npc_done;
    }

    void DoSetTurnComplete(Id id, std::uint32_t subtype) override {
        check(subtype == reason && state.players[id].turn_complete, "completion event ordering");
        trace.push_back("complete " + std::to_string(id));
    }

    bool DoAutomation(Id id) override {
        check(!state.players[id].active && !state.players[id].automation_processed,
              "automation before deactivation");
        trace.push_back("automation " + std::to_string(id));
        return unready == id;
    }

    void DoTurnDeactivate(Id id) override {
        ai_processing = false;
        trace.push_back("deactivate " + std::to_string(id));
    }

    void EndPhase(Id phase) override {
        check(phase == 0 && !state.IsNewTurn(), "end phase must precede EndTurn");
        trace.emplace_back("end phase");
    }

    void EndPlayerTurn(Id id) override {
        check(state.turn_complete && state.advance_turn && state.phase == 0,
              "player end callbacks must see both turn flags and the old phase");
        trace.push_back("end " + std::to_string(id));
    }

    void EndWorldTurn(Id turn) override {
        check(state.phase == -1 && turn == state.turn, "end signal phase or turn mismatch");
        trace.push_back("end world " + std::to_string(turn));
    }

    void ProcessPendingDiplomacy() override { trace.emplace_back("diplomacy"); }

    void complete(Id id, bool paused = false) {
        state.ExecutePlayerTurnComplete(id, reason, paused, *this);
    }

    void process_message() {
        const auto id = pending;
        pending = -1;
        complete(id);
    }
};

struct Activation : c6::ActivationEffects {
    using Step = c6::ActivationStep;
    c6::movement::Player player;
    c6::PlayerTurnManager manager{player, *this};
    std::vector<Step> steps;
    std::vector<std::string> visits;
    std::vector<Id> city_order, unit_order, formation_order;
    std::map<Id, c6::ActivationCity> cities;
    std::map<Id, bool> processed;
    c6::Random random;
    bool change_level = false;
    unsigned scores = 0;
    unsigned ai_activations = 0;

    void Run(Step step) override {
        steps.push_back(step);
        if (step == Step::research) {
            check(scores == 1, "research preceded score");
            random.Get(7);
        }
        if (step == Step::resource_maintenance) {
            visits.emplace_back("maintenance");
        }
        if (step == Step::end_signal) {
            visits.emplace_back("end");
        }
    }
    void CalculateScore(bool flag) override {
        check(!flag && !steps.empty() && steps.back() == Step::begin_signal, "score argument or order");
        ++scores;
    }
    void ActivateAIControl(bool flag) override {
        check(flag && !steps.empty() && steps.back() == Step::update_influence_map,
              "AI activation flag or order");
        ++ai_activations;
    }
    std::span<const Id> CityOrder() const override { return city_order; }
    c6::ActivationCity* FindCity(Id id) override {
        return cities.contains(id) ? &cities.at(id) : nullptr;
    }
    void ActivateCity(Id id) override {
        check(!steps.empty() && steps.back() == Step::improvement_captures,
              "city pass out of order");
        visits.push_back("city " + std::to_string(id));
        if (id == 9) {
            cities.at(9).transfer_player = 4;
            city_order.push_back(2);
        } else if (id == 2) {
            cities.at(9).transfer_player = 5;
            cities.at(3).transfer_player = -1;
            cities.erase(7);
            cities.at(8).owner = -1;
        }
        if (change_level) {
            player.civilization_level = 0x04e6b0a0;
        }
    }
    void TransferCityByCulturalIdentity(Id city, std::int32_t target) override {
        visits.push_back("transfer " + std::to_string(city) + " to " + std::to_string(target));
    }
    std::span<const Id> UnitOrder() const override { return unit_order; }
    void Send(c6::movement::Event event) override {
        using enum c6::movement::EventType;
        if (event.type == unit_restored) {
            visits.push_back("moves " + std::to_string(event.id));
            player.units.at(event.id).bonus_attacks = 2;
        } else if (event.type == formation_zoc) {
            visits.push_back("formation " + std::to_string(event.id));
        }
    }
    void ReportAttacksRemaining(Id id, std::int32_t value) override {
        check(player.units.at(id).attacks_remaining == value, "report before attack write");
        visits.push_back("attacks " + std::to_string(id) + " " + std::to_string(value));
    }
    void TurnStartCheck(Id id) override {
        visits.push_back("start " + std::to_string(id));
        if (id == 8) {
            unit_order.push_back(1);
        }
    }
    void CheckPromoteNotification(Id id) override {
        check(processed.at(id), "processed flag cleared before promotion");
        visits.push_back("promote " + std::to_string(id));
    }
    bool& ProcessedTurn(Id id) override { return processed.at(id); }
    void ReportProcessedTurn(Id id) override {
        check(processed.at(id), "unexpected processed report");
        visits.push_back("processed " + std::to_string(id));
    }
    std::span<const Id> FormationOrder() const override { return formation_order; }
};

void test_player_activation() {
    using enum c6::ActivationStep;
    Fixture f;
    Activation a;
    f.activation = &a.manager;
    a.city_order = {9, 7, 8, 11, 3};
    a.cities = {{9, {0, -1}}, {7, {0, 3}}, {8, {0, 4}}, {3, {0, 2}}, {2, {0, -1}}};
    a.unit_order = {8};
    a.processed = {{8, true}, {1, true}};
    auto& unit = a.player.units[8];
    unit.base_moves = 3;
    unit.formation = 6;
    a.player.units[1].remaining_q8 = 0;
    a.formation_order = {6};
    auto& group = a.player.formations[6];
    group.members = {8};
    group.has_moved = group.moved_into_zoc = true;

    f.state.Update(f);
    check(a.steps.empty() && a.random.calls == 0, "manager ran before activation event");
    f.state.Update(f);
    f.state.Update(f);
    check(a.steps == std::vector<c6::ActivationStep>{
              begin_signal, research, tax, deals, culture, religion, great_people_points,
              influence, quests, diplomacy, cities, heroes, congress, espionage,
              reset_resource_consumption, resources, units, governors, trade, stats, log_stats,
              eras, forced_unit_rebase, improvement_captures, resource_maintenance,
              resource_notifications, trade_capacity_notification, end_signal,
              activation_signal, update_influence_map} &&
              a.ai_activations == 1 && a.random.calls == 1, "player activation sequence");
    check(a.visits == std::vector<std::string>{
              "city 9", "city 7", "city 8", "city 3", "city 2", "transfer 9 to 5",
              "transfer 3 to -1", "maintenance", "moves 8", "attacks 8 3", "start 8",
              "promote 8", "start 1", "promote 1", "formation 6", "end"},
          "deferred transfers or unit and formation restoration order");
    check(unit.remaining_q8 == 768 && unit.attacks_remaining == 3 && unit.eligible_to_heal &&
              !a.processed.at(8) && !a.processed.at(1) && group.remaining_q8 == 768 &&
              !group.has_moved && !group.moved_into_zoc, "restoration state");

    a.steps.clear();
    a.visits.clear();
    unit.remaining_q8 = 0;
    unit.attacks_remaining = 0;
    a.processed.at(8) = true;
    a.manager.DoTurnActivate(false);
    check(a.steps == std::vector<c6::ActivationStep>{activation_signal, update_influence_map} &&
              a.ai_activations == 2 && a.scores == 1 && a.random.calls == 1 && a.visits.empty() &&
              unit.remaining_q8 == 0 && unit.attacks_remaining == 0 && a.processed.at(8),
          "non-first activation repeated upkeep or skipped continuation");
}

void test_activation_events() {
    using enum c6::TurnReport::Type;
    using Reports = std::vector<c6::TurnReport>;
    Fixture f;
    auto& s = f.state;
    auto& p = s.players[1];
    p.turn_complete = true;
    p.first_activation = true;
    p.automation_processed = true;
    check(!p.IsGameTurnComplete() && p.SetGameTurnComplete(true) && p.SetGameTurnComplete(true) &&
              p.IsGameTurnComplete() && p.SetGameTurnComplete(false) && p.IsTurnComplete() &&
              p.HasProcessedAutomation(), "completion flags not independent");
    const auto inactive = p;
    s.UpdatePlayer(1, f);
    check(p == inactive && f.reports.empty() && f.trace == std::vector<std::string>{"inactive 1"},
          "inactive player update must only run AI control");
    s.SetTurnActive(1, true, f);
    s.SetTurnActive(1, true, f);
    check(f.reports == Reports{{local_active, 1}} && s.local_player == 1 &&
          s.active_count == 1 && s.human_first_activated && !p.HasProcessedAutomation() &&
          !p.IsTurnComplete() && p.needs_activation_event, "hotseat activation and repeated set");
    s.DoTurnActivate(1, f);
    s.DoTurnActivate(1, f);
    check(f.reports == Reports{{local_active, 1}, {activated, 1, true}} &&
          !p.first_activation && !p.needs_activation_event, "first activation report count");
    s.DoTurn(1, f);
    check(p.GetTurnUpdateCount() == 1 && p.GetPhaseUpdateCount() == 1 &&
          p.GetAITurnUpdateCount() == 0, "human update counters");
    f.reports.clear();
    f.unready = 1;
    s.DeactivatePlayer(1, f);
    check(s.active_count == 1 && p.active && !p.needs_activation_event &&
          f.reports == Reports{{local_inactive, 1}, {local_active, 1},
                              {activated, 1, false, 0x07085d90}}, "reactivation reports");
    f.unready = -1;
    f.reports.clear();
    s.DeactivatePlayer(1, f);
    s.SetTurnActive(1, false, f);
    check(s.active_count == 0 && f.reports == Reports{{local_inactive, 1}, {deactivated, 1}},
          "ordinary deactivation reports");
    s.hotseat = false;
    f.reports.clear();
    s.SetTurnActive(0, true, f);
    s.SetTurnActive(0, false, f);
    check(f.reports == Reports{{other_active, 0}, {other_inactive, 0}} && s.local_player == 1,
          "non-hotseat local player changed");

    auto& ai = s.players[62];
    ai.phase_updates = 7;
    ai.turn_updates = 13;
    ai.ai_updates = std::numeric_limits<std::uint32_t>::max();
    s.SetTurnActive(62, true, f);
    s.UpdatePlayer(62, f);
    check(ai.GetPhaseUpdateCount() == 8 && ai.GetTurnUpdateCount() == 14 &&
          ai.GetAITurnUpdateCount() == 0 && f.reports.back() == c6::TurnReport{activated, 62, false},
          "NPC continuation and counter wrap");
}

void test_completion_delivery() {
    using namespace c6;
    struct Delivery final : Fixture {
        Activation a;
        CityBuildQueue idle, busy;
        CityBuildQueue* queues[2] = {&busy, &idle};
        PlayerCities cities{state.players[0], queues};
        unsigned calls = 0;
        bool kill_sender = false;

        void DoSetTurnComplete(Id owner, std::uint32_t subtype) override {
            check(owner == 0 && state.players[owner].IsTurnComplete(), "wrong completion owner");
            ++calls;
            a.manager.DoSetTurnComplete(cities, subtype);
            if (kill_sender) state.players[owner].alive = false;
        }
    } f;
    auto& s = f.state;
    constexpr std::uint32_t forced = 0x720b6468, timer = 0x4601eac9;
    const auto& busy = f.busy;
    check(!f.busy.Front() && !busy.Front(), "empty production front");
    f.busy.entries.push_back({{ProductionKind::building, 2}});
    check(f.busy.Front() == &f.busy.entries[0] && f.busy.Front() == busy.Front(),
          "front must refer to the queued node");
    f.idle.overflow_q8 = 41;
    f.busy.overflow_q8 = 13;
    f.cities.RemoveUnassignedProductionOverflow();
    check(!f.idle.overflow_q8 && f.busy.overflow_q8 == 13, "clear only idle queues");
    f.idle.overflow_q8 = 77;
    f.cities.DoSetTurnComplete(reason);
    s.players[0].human = false;
    f.cities.DoSetTurnComplete(forced);
    check(f.idle.overflow_q8 == 77, "NPC or ordinary completion cleared overflow");
    s.players[0].human = true;
    f.a.manager.DoSetTurnComplete(f.cities, timer);
    check(!f.idle.overflow_q8, "human timer did not discard idle overflow");
    f.idle.overflow_q8 = 89;
    f.kill_sender = true;
    check(s.SetTurnComplete(0, true, forced, f) && f.calls == 1 && !f.idle.overflow_q8,
          "completion should retest the sender after each hook");
    check(s.SetTurnComplete(0, false, forced, f) && !s.players[0].turn_complete && f.calls == 1,
          "clearing completion must skip city hooks");
    f.kill_sender = false;
    s.players[0].alive = true;
    const auto initial = s;
    for (int id : {-1, 64}) {
        PlayerTurnComplete{id, forced}.Execute(s, false, f);
        GameTurnComplete{id}.Execute(s, f);
    }
    check(s == initial && f.reports.empty() && f.trace.empty(), "invalid encoded player");
    s.GameUpdate(f);
    check(f.trace.back() == "diplomacy" && !s.NeedsTurnAdvance(), "game update tail");
    s.GameUpdate(f);
    f.trace.clear();
    f.reports.clear();
    f.idle.overflow_q8 = 89;
    PlayerTurnComplete{0, forced}.Execute(s, true, f);
    check(f.reports == std::vector<TurnReport>{{TurnReport::Type::paused_completion, 0}} &&
          f.trace.empty() && f.calls == 1 && f.idle.overflow_q8 == 89, "paused completion");
    PlayerTurnComplete{0, forced}.Execute(s, false, f);
    check(f.calls == 5 && !f.idle.overflow_q8 && f.busy.overflow_q8 == 13 &&
          s.ActivePlayer() == 1, "forced request multiplicity");
    const auto after = s;
    f.trace.clear();
    PlayerTurnComplete{0, timer}.Execute(s, false, f);
    check(s == after && f.trace.empty() && f.calls == 5, "duplicate completion");

    Fixture g;
    g.state.Update(g);
    g.state.Update(g);
    g.trace.clear();
    GameTurnComplete{1}.Execute(g.state, g);
    check(g.state.players[1].IsGameTurnComplete() && !g.state.players[1].IsTurnComplete() &&
          g.state.ActivePlayer() == 0 && g.trace.back() == "diplomacy",
          "game completion of an inactive sender");
    g.state.advance_turn = true;
    g.trace.clear();
    GameTurnComplete{0}.Execute(g.state, g);
    check(g.state.NeedsTurnAdvance() && !g.state.players[0].game_turn_complete &&
          g.trace.empty(), "game completion ignored when already advancing");
}

void test_managed_upkeep() {
    using namespace c6;
    using Kind = ResourceOwnership;
    struct Host final : Activation {
        BuildingResourceCost building{0, 1, false};
        void Run(Step step) override {
            Activation::Run(step);
            auto& u = *manager.upkeep;
            if (step == Step::deals) {
                check(u.techs.progress_q8[0] == 300 && u.treasury.GetGoldBalance() == 512,
                      "research and tax must run before deals");
                check(u.culture.progress_q8[0] == 0, "culture preceded deals");
                u.culture_q8 = 275;
            }
            if (step == Step::religion) {
                check(u.culture.progress_q8[0] == 275 && u.influence.points_earned_q8 == 0,
                      "expected new culture and old influence");
            }
            if (step == Step::resource_notifications) {
                check(u.resources.GetResourceAmount(0, Kind::Owned) == 1,
                      "notifications must see paid maintenance");
            }
        }
        void ActivateCity(Id id) override {
            auto& u = *manager.upkeep;
            check(id == 5 && u.resources.GetResourceAmount(0, Kind::Owned) == 2,
                  "city must see extracted resources before maintenance");
            building.present = true;
        }
    } host;

    research::GameTechs science;
    science.definitions = {{5}};
    science.nodes = {{0}};
    research::PlayerTechs techs{science};
    techs.queue = {0};
    techs.overflow_q8 = 44;
    civics::GameCulture civics;
    civics.definitions = {{6}};
    civics.nodes = {{0}};
    c6::civics::PlayerCulture culture{civics};
    culture.queue = {0};
    Treasury treasury{0};
    CityGold gold[]{{.yield_q8 = 512}};
    influence::PlayerInfluence influence;
    influence.base_points_per_turn_q8 = 256;
    PlayerResources resources{Economic{100}, {ResourceConsumption{true, 0, 2, 50}}};
    const ResourcePlot mine[]{{.visible_resource = 0, .compatible_improvement = true}};
    const ResourceCity cities[]{{mine}};
    PlayerUpkeep upkeep{science, techs, treasury, civics, culture, influence, resources};
    upkeep.science_q8 = 256;
    upkeep.gold.cities = gold;
    upkeep.influence_context.owner = {0, true, influence::CivilizationLevel{true, false}};
    upkeep.influence_context.cities = 1;
    upkeep.resource_cities = cities;
    upkeep.building_costs = {&host.building, 1};
    host.manager.upkeep = &upkeep;
    host.city_order = {5};
    host.cities = {{5, {0, -1}}};

    Fixture f;
    f.activation = &host.manager;
    f.state.Update(f);
    check(techs.overflow_q8 == 44 && treasury.GetGoldBalance() == 0,
          "first scheduler yield ran player upkeep");
    f.state.Update(f);
    f.state.Update(f);
    host.manager.DoTurnActivate(false);
    check(techs.progress_q8[0] == 300 && techs.overflow_q8 == 0 &&
          treasury.GetGoldBalance() == 512 && culture.progress_q8[0] == 275 &&
          influence.points_earned_q8 == 256 &&
          resources.GetResourceAccumulationPerTurn(0) == 256 &&
          resources.GetResourceAmount(0, Kind::Owned) == 1,
          "first activation should run each manager exactly once");
    check(host.random.calls == 0 && host.visits == std::vector<std::string>{"end"},
          "managed steps should not replay their external callbacks");
}

void test_barbarian_activation() {
    using enum c6::ActivationStep;
    for (bool change : {false, true}) {
        Activation a;
        a.change_level = change;
        a.player.civilization_level = 0xd959ec24;
        a.city_order = {5};
        a.cities = {{5, {63, -1}}};
        a.unit_order = {1};
        a.processed = {{1, true}};
        a.player.units[1].eligible_to_heal = true;
        check(a.manager.IsBarbarian(), "barbarian level");
        a.manager.DoTurnActivate(true);
        std::vector<c6::ActivationStep> expected{
            begin_signal, eras, forced_unit_rebase, improvement_captures};
        if (change) {
            expected.insert(expected.end(), {resource_maintenance, resource_notifications,
                                               trade_capacity_notification});
        }
        expected.insert(expected.end(), {end_signal, activation_signal, update_influence_map});
        check(a.steps == expected && a.scores == 1 && a.random.calls == 0 &&
                  a.ai_activations == 1 && !a.visits.empty() && a.visits.front() == "city 5" &&
                  !a.processed.at(1) && a.player.units.at(1).eligible_to_heal == change &&
                  a.manager.IsBarbarian() != change, "barbarian gates or common upkeep");
    }
}

void test_unit_resets() {
    Activation a;
    auto& unit = a.player.units[4];
    a.processed[4] = false;
    a.manager.SetProcessedTurn(4, true);
    a.manager.SetProcessedTurn(4, true);
    a.manager.SetProcessedTurn(4, false);
    a.manager.SetAttacksRemaining(4, -4);
    a.manager.SetAttacksRemaining(4, -4);
    unit.base_attacks = 0;
    unit.bonus_attacks = std::numeric_limits<std::int32_t>::max();
    a.manager.RestoreAttacksRemaining(4);
    a.manager.RestoreAttacksRemaining(4);
    check(a.visits == std::vector<std::string>{"processed 4", "attacks 4 -4",
                                                "attacks 4 -2147483648"} &&
              !a.processed[4] && unit.attacks_remaining == std::numeric_limits<std::int32_t>::min(),
          "conditional unit reports or signed attack wrap");
}

void test_player_predicates() {
    for (unsigned mask = 0; mask < 16; ++mask) {
        PlayerTurn p;
        p.alive = mask & 1;
        p.active = mask & 2;
        p.needs_activation = mask & 4;
        p.needs_activation_event = mask & 8;
        check(p.NeedsTurnActivate() == (mask == 5 || mask == 13), "activation candidate");
        const auto before = p;
        check(p.NeedsSequentialActivate(false) == (mask == 5 || mask == 13),
              "sequential activation candidate");
        check(!p.NeedsSequentialActivate(true), "simultaneous player selected for sequential turn");
        check(p == before, "sequential activation query mutated player state");
        check(p.NeedsTurnActivateUpdate() == (mask == 11 || mask == 15), "activation update");
        check(p.IsTurnActiveComplete() == ((mask & 2) != 0 && mask != 11 && mask != 15),
              "instance completion predicate");
        check(p.IsTurnActiveAndUpdated() == (mask == 3 || mask == 7), "active and updated");
        check(p.PreviouslyActiveThisTurn() == ((mask & 10) == 0), "previously active");
    }
}

void test_handoffs() {
    Fixture f;
    auto& state = f.state;
    const auto snapshot = f.snapshot();
    state.needs_update = true;
    state.Update(f);
    check(state.turn == 1 && state.ActivePlayer() == 0 && state.human_first_activated &&
              !state.needs_update && !state.new_game && state.players[0].NeedsTurnActivateUpdate(),
          "initial update must activate without advancing or updating the human");
    state.Update(f);
    check(state.PlayerDecisionReady(0, false, false), "initial human decision");
    check(!state.PlayerDecisionReady(0, true, false) &&
              !state.PlayerDecisionReady(0, false, true) &&
              !state.PlayerDecisionReady(1, false, false) &&
              !state.PlayerDecisionReady(-1, false, false),
          "decision readiness ignored the host or owner");
    for (auto flag : {&Processor::new_game, &Processor::needs_update,
                      &Processor::turn_complete, &Processor::advance_turn}) {
        state.*flag = true;
        check(!state.PlayerDecisionReady(0, false, false), "pending work allowed a decision");
        state.*flag = false;
    }
    f.trace.clear();

    // Expected phase, owner and status values from both round-1 observations.
    auto boundary = [&](Id turn, Id phase, Id local, Id active, Id target, bool ready,
                        bool pending, bool ai, bool advancing) {
        check(state.turn == turn && state.phase == phase && state.local_player == local &&
                  state.ActivePlayer() == active, "unexpected turn, phase or owner");
        check((f.pending != -1) == pending && f.ai_processing == ai && !state.needs_update &&
                  state.advance_turn == advancing && state.turn_complete == advancing &&
                  state.IsNewTurn() == advancing, "unexpected processing flags");
        const auto& p = state.players[target];
        check(p.human && p.active == (active == target) && p.IsTurnActiveComplete() == ready &&
                  state.PlayerDecisionReady(target, pending, ai) == ready,
              "unexpected decision boundary");
        check(f.snapshot() == snapshot, "control-only hooks changed cities or RNG streams");
    };

    f.complete(0);
    boundary(1, 0, 1, 1, 1, false, false, false, false);
    check(f.trace == std::vector<std::string>{"complete 0", "complete 0", "complete 0",
              "complete 0", "update 0", "automation 0", "deactivate 0", "diplomacy"},
          "completion callback count or update order");
    check(state.players[0].PreviouslyActiveThisTurn() && state.players[0].turn_updates == 2 &&
              state.players[0].automation_processed && state.players[1].turn_updates == 0,
          "same-round handoff updated the wrong player");
    state.Update(f);
    boundary(1, 0, 1, 1, 1, true, false, false, false);
    check(state.players[1].blocking_state == 17, "blocker result lost");

    f.complete(1);
    boundary(1, 0, 1, 62, 0, false, false, false, false);
    state.Update(f);
    boundary(1, 0, 1, 62, 0, false, true, true, false);
    check(f.pending == 62 && f.waiting == 99 && state.players[62].ai_updates == 100,
          "first NPC message must remain queued through the update limit");
    f.process_message();
    boundary(1, 0, 1, 63, 0, false, false, false, false);
    check(state.players[62].turn_updates == 101, "completion skipped the last NPC update");
    state.Update(f);
    boundary(1, 0, 1, 63, 0, false, true, true, false);
    check(f.pending == 63 && f.waiting == 198 && state.players[63].ai_updates == 100,
          "second NPC message must remain queued through the update limit");
    f.trace.clear();
    f.process_message();
    boundary(1, -1, 1, -1, 0, false, false, false, true);
    check(f.trace == std::vector<std::string>{"complete 63", "complete 63", "complete 63",
              "complete 63", "update 63", "automation 63", "deactivate 63", "end phase",
              "end 0", "end 1", "end 62", "end 63", "end world 1", "diplomacy"},
          "round end callback order");

    f.trace.clear();
    state.Update(f);
    boundary(2, 0, 0, 0, 0, false, false, false, false);
    check(f.trace == std::vector<std::string>{"begin 0 on 1", "begin 1 on 1", "begin 62 on 1",
              "begin 63 on 1", "world 2", "begin phase"}, "round start callback order");
    state.Update(f);
    boundary(2, 0, 0, 0, 0, true, false, false, false);
    check(state.players[0].turn_updates == 1 && state.players[0].ai_updates == 0,
          "first update of next human turn");
}

void test_unready_and_npc_done() {
    Fixture f;
    auto& state = f.state;
    state.players[5].valid = true; // Eliminated slot remains valid.
    state.BeginTurn(f);
    state.Update(f);
    f.trace.clear();
    f.unready = 0;
    f.complete(0);
    check(f.trace == std::vector<std::string>{"complete 0", "complete 0", "complete 0",
              "complete 0", "complete 0", "update 0", "automation 0", "diplomacy",
              "update 0", "diplomacy"}, "unready must request a second update");
    const auto& p = state.players[0];
    check(p.IsTurnActiveAndUpdated() && !p.turn_complete && !p.automation_processed &&
              p.turn_updates == 3, "automation did not restore the player");

    f.unready = -1;
    state.players[0].turn_updates = std::numeric_limits<std::uint32_t>::max();
    state.players[0].game_turn_complete = true;
    state.Update(f);
    check(p.turn_updates == 0 && state.ActivePlayer() == 1, "game completion flag or wrap");
    f.complete(1);
    f.npc_done = true;
    state.Update(f);
    check(state.ActivePlayer() == 63 && !state.players[62].turn_complete &&
              state.players[62].automation_processed, "done NPC must yield");
    f.complete(63, true);
    check(state.IsNewTurn(), "human pause gate should not apply to NPCs");
}

void test_phase_automation_and_upkeep() {
    Fixture f;
    auto& state = f.state;
    state.players[1] = {};
    state.players[62] = {};
    state.players[5].valid = true;
    state.Update(f);
    state.Update(f);
    state.players[0].game_turn_complete = true;
    state.Update(f);
    check(!state.players[0].automation_processed && state.ActivePlayer() == 63,
          "game completion alone left automation outstanding");
    f.npc_done = true;
    f.unready = 0;
    state.Update(f);
    check(state.ActivePlayer() == 0 && state.phase == 0 && !state.IsNewTurn() &&
              state.players[0].NeedsTurnActivateUpdate() && !state.players[0].first_activation,
          "phase automation must be able to resume a human turn");
    f.unready = -1;
    state.Update(f);
    check(state.IsNewTurn() && state.phase == -1, "phase did not finish after reactivation");

    f.exercise_world_hook = true;
    const auto before = f.snapshot();
    state.Update(f);
    check(before != f.snapshot() && f.game.gameplay.calls == 1 && f.game.map.calls == 0 &&
              f.game.policy.calls == 0 && f.game.cities.at(9).growth.food_q8 == 3840,
          "world hook effects duplicated or lost");
    const auto after = f.snapshot();
    state.Update(f);
    check(after == f.snapshot(), "first activation repeated world upkeep");

    Fixture first_npc;
    first_npc.state.players[0] = npc;
    first_npc.state.Update(first_npc);
    check(first_npc.pending == 0 && first_npc.state.players[0].ai_updates == 100 &&
              !first_npc.state.human_first_activated,
          "new turn must immediately process an initial NPC");
}

void test_rejections_and_direct_end() {
    Fixture f;
    auto& state = f.state;
    auto reject = [&](auto call) {
        const auto before = state;
        const auto log_size = f.trace.size();
        try {
            call();
        } catch (const std::invalid_argument&) {
            check(state == before && f.trace.size() == log_size, "rejected turn mutated state");
            return;
        }
        throw std::runtime_error("invalid turn request accepted");
    };
    reject([&] { f.complete(-1); });
    reject([&] { f.complete(64); });
    reject([&] { f.complete(7); });
    state.BeginTurn(f);
    reject([&] { f.complete(0, true); });
    reject([&] { f.complete(1); });
    reject([&] { state.EndTurn(f); });
    reject([&] { state.BeginTurn(f); });
    state.Update(f);
    f.complete(0);
    reject([&] { f.complete(0); });
    state.players[62].active = true;
    reject([&] { state.Update(f); });
    state.players[62].active = false;
    state.players[62].valid = false;
    reject([&] { state.Update(f); });

    state = Processor{};
    reject([&] { state.Update(f); });
    state.new_game = false;
    state.phase = 0;
    state.players[1] = human;
    state.turn = std::numeric_limits<std::int32_t>::max();
    state.EndTurn(f);
    check(state.IsNewTurn() && state.phase == -1 && state.local_player == -1,
          "EndTurn must yield before increment");
    reject([&] { state.BeginTurn(f); });
    reject([&] { state.Update(f); });
}

void trace_handoffs() {
    Fixture f;
    auto& state = f.state;
    state.Update(f);
    state.Update(f);
    for (int round = 1; round <= 6; ++round) {
        for (Id owner : {0, 1}) {
            check(state.PlayerDecisionReady(owner, f.pending != -1, f.ai_processing),
                  "human turn did not become ready");
            f.complete(owner);
            const Id target = 1 - owner;
            const auto& player = state.players[target];
            for (int pass = 0;; ++pass) {
                check(pass <= 32, "fixture did not progress");
                const bool pending = f.pending != -1;
                const bool ready = state.PlayerDecisionReady(target, pending, f.ai_processing);
                std::cout << pass << ' ' << state.turn << ' ' << state.phase << ' '
                          << state.local_player << ' ' << pending << ' ' << state.needs_update
                          << ' ' << state.advance_turn << ' ' << f.ai_processing << ' '
                          << state.turn_complete << ' ' << state.IsNewTurn() << ' '
                          << target << ' ' << player.human << ' ' << player.active << ' '
                          << player.IsTurnActiveComplete() << ' ' << ready << ' '
                          << f.pending << ' ' << (pending ? state.players[f.pending].ai_updates : 0)
                          << '\n';
                if (ready) {
                    break;
                }
                if (pending) {
                    f.process_message();
                } else {
                    state.Update(f);
                }
            }
        }
    }
}

} // namespace

int main(int argc, char** argv) {
    try {
        if (argc == 2 && std::string_view(argv[1]) == "--trace") {
            trace_handoffs();
            return 0;
        }
        check(argc == 1, "expected no arguments or --trace");
        test_player_activation();
        test_activation_events();
        test_completion_delivery();
        test_managed_upkeep();
        test_barbarian_activation();
        test_unit_resets();
        test_player_predicates();
        test_handoffs();
        test_unready_and_npc_done();
        test_phase_automation_and_upkeep();
        test_rejections_and_direct_end();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
