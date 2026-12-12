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

namespace world = c6::world;

struct World final : world::Effects {
    using Step = world::Step;
    Fixture f;
    c6::WorldTurnManager manager{f.game.gameplay, *this};
    std::vector<Id> majors{1, 0};
    std::uint32_t components = 0;
    bool resize_map = false;
    bool interrupt = false;
    std::optional<Id> target;
    world::EventChoices candidates;
    std::vector<world::PossibleEvent> applied;
    bool discussions = false;
    mutable unsigned discussion_checks = 0;
    std::vector<std::pair<Id, Id>> favor;
    std::vector<std::uint32_t> notices;
    std::vector<Id> reports;

    World() { f.world = &manager; }

    void Run(Step step) override {
        using enum Step;
        switch (step) {
        case climate: f.trace.emplace_back("climate"); break;
        case temp_routes_cleared:
            check(manager.temp_routes.empty(), "trade signal before route destruction");
            f.trace.emplace_back("trade signal");
            break;
        case initialize_timeline:
            check(!manager.timeline_initialized, "timeline initialized before callback");
            f.trace.emplace_back("timeline");
            if (interrupt) {
                throw std::runtime_error("timeline interrupted");
            }
            break;
        case check_lapsed_claims: f.trace.emplace_back("claims"); break;
        case continue_events: f.trace.emplace_back("continue"); break;
        case climate_notifications: f.trace.emplace_back("notifications"); break;
        case update_fallout: f.trace.emplace_back("fallout"); break;
        case update_reactor_status: f.trace.emplace_back("reactors"); break;
        case diplomatic_relations: f.trace.emplace_back("relations"); break;
        case eras: f.trace.emplace_back("eras"); break;
        case emergency: f.trace.emplace_back("emergency"); break;
        case recalculate_values: f.trace.emplace_back("economy"); break;
        case heroes: f.trace.emplace_back("heroes"); break;
        }
    }
    std::uint32_t MapComponentCount() const override { return components; }
    void MapComponentTurn(std::uint32_t i) override {
        f.trace.push_back("map " + std::to_string(i));
        if (resize_map) {
            components = i == 0 ? 3 : 1;
        }
    }
    void CheckGuarantees(Id era, Id player) override {
        check(manager.timeline_initialized && era == -1 && player == -1, "timeline or filters");
        f.trace.emplace_back("guarantees");
    }
    std::span<const Id> AliveMajors() const override { return majors; }
    std::optional<Id> PercentVolcanoesActive(Id setting) const override {
        check(setting == 3, "volcano realism");
        return target;
    }
    void ReportVolcano(Id plot, bool flag) override {
        check(flag, "both transitions use the same true report flag");
        reports.push_back(plot);
    }
    bool IsRevealed(Id player, Id plot) const override {
        check(reports.back() == plot, "visibility before report");
        return player == 0;
    }
    void NotifyVolcano(Id player, Id plot, std::uint32_t type) override {
        check(player == 0 && reports.back() == plot, "volcano notice without visibility");
        notices.push_back(type);
    }
    void CompilePossibleEvents(Id realism, world::EventChoices& choices) override {
        check(realism == 3, "event realism");
        f.trace.emplace_back("compile");
        choices = candidates;
    }
    void LogPossibleEvents(Id realism) override {
        check(realism == 3, "logging realism");
        f.trace.emplace_back("log");
    }
    void ApplyEvent(const world::PossibleEvent& selected) override {
        applied.push_back(selected);
        f.trace.emplace_back("apply");
    }
    Id DiplomaticFavorPerTurnQ8(Id player, bool detailed) const override {
        check(!detailed, "favor breakdown requested");
        return player == 1 ? -257 : 255;
    }
    void ChangeDiplomaticFavor(Id player, Id amount, Id why) override {
        check(why == -1, "unexpected favor reason");
        favor.emplace_back(player, amount);
        f.trace.push_back("favor " + std::to_string(player));
    }
    bool HasDiscussions() const override {
        ++discussion_checks;
        return discussions;
    }
};

void test_world_dispatch() {
    World w;
    auto& m = w.manager;
    auto& trace = w.f.trace;
    m.temp_routes = {4, 5};
    m.BaseDoBeginTurn();
    m.MapDoTurn();
    check(trace.empty() && m.temp_routes.size() == 2 && !m.timeline_initialized,
          "base begin and empty map are inert");
    w.components = 1;
    w.resize_map = true;
    m.MapDoTurn();
    check(trace == std::vector<std::string>{"map 0", "map 1"}, "world map count was cached");

    trace.clear();
    check(m.ClearTempRoutes() == 2 && m.ClearTempRoutes() == 0, "temporary route count");
    m.TradeDoTurn();
    m.temp_routes = {4};
    m.TradeDoTurn();
    m.GreatPeopleDoTurn();
    m.GreatPeopleDoTurn();
    m.FalloutDoTurn();
    m.EconomicDoTurn();
    check(trace == std::vector<std::string>{"trade signal", "timeline", "guarantees", "claims",
              "guarantees", "claims", "fallout", "reactors", "economy"},
          "world manager callbacks, one-time timeline and route signal");

    trace.clear();
    w.resize_map = false;
    m.random_events.enabled = true;
    m.random_events.configured_realism = 3;
    m.random_events.start_turn = 2;
    m.congress.enabled = true;
    m.DoBeginTurn(1);
    check(trace == std::vector<std::string>{"map 0", "climate", "guarantees", "claims",
              "fallout", "reactors", "relations", "eras", "emergency", "favor 1", "favor 0",
              "economy", "heroes"} && m.religion.pantheon_player == 1, "world dispatch order");

    trace.clear();
    m.temp_routes = {17};
    m.quests.current = {{2, 0, 1, 3, 4, 5, 6, 7, 8}};
    auto& state = w.f.state;
    state.new_game = false;
    state.advance_turn = state.turn_complete = true;
    state.Update(w.f);
    check(state.turn == 2 && state.ActivePlayer() == 0 && m.religion.pantheon_player == 0 &&
              m.quests.completed.size() == 1 && m.temp_routes.empty(), "world begin integration");
    check(trace == std::vector<std::string>{"begin 0 on 1", "begin 1 on 1", "begin 62 on 1",
              "begin 63 on 1", "map 0", "climate", "trade signal", "guarantees", "claims",
              "continue", "compile", "log", "notifications", "fallout", "reactors",
              "relations", "eras", "emergency", "favor 1", "favor 0", "economy", "heroes",
              "world 2", "begin phase"}, "world dispatch must use advanced turn before signal");
    state.Update(w.f);
    check(m.religion.pantheon_player == 0 && w.f.game.gameplay.calls == 0,
          "player update repeated world work or drew without candidates");

    World interrupted;
    interrupted.manager.temp_routes = {3};
    interrupted.interrupt = true;
    try {
        interrupted.f.state.BeginTurn(interrupted.f);
        check(false, "timeline error swallowed");
    } catch (const std::runtime_error& e) {
        check(std::string_view(e.what()) == "timeline interrupted", "wrong callback error");
    }
    check(interrupted.manager.temp_routes.empty() && !interrupted.manager.timeline_initialized &&
              interrupted.f.state.phase == -1 && interrupted.f.state.new_game &&
              interrupted.f.trace.back() == "timeline", "callback failure rolled back or continued");
}

void test_pantheon_rotation() {
    world::Religion r;
    const std::array<Id, 3> order{4, 2, 1};
    r.players[4] = {-1, -512};
    r.players[2] = {-1, -512};
    r.players[1] = {7, 1000};
    check(r.players[1].HasCreatedPantheon() && r.players[1].GetPantheon() == 7 &&
              !r.players[2].HasCreatedPantheon() && r.players[2].GetFaithBalance() == -512,
          "pantheon and faith state");
    r.DoTurn(order);
    check(r.CanFoundPantheonThisTurn(4) && !r.CanFoundPantheonThisTurn(1),
          "negative balances and first tie");
    r.players[4].faith_q8 = 500;
    r.DoTurn(order);
    check(r.pantheon_player == 2, "previous winner must sit out");
    r.pantheon_player = -1;
    r.players[2].faith_q8 = 501;
    r.DoTurn(order);
    check(r.pantheon_player == 2, "single Q8 unit should break a tie");
    r.DoTurn({});
    check(r.pantheon_player == 2, "previous player fallback outside alive roster");
    r.players[2].pantheon = 0;
    r.DoTurn({});
    check(r.CanFoundPantheonThisTurn(-1), "previous pantheon holder retained");
}

void test_world_quests() {
    world::Quests q;
    const world::Quest done{2, 0, 1, 2, 3, 4, 5, 6, 7}, other{2, 7, 6, 5, 4, 3, 2, 1, 0};
    const world::Quest dropped{3, 0, 1, 9, 8, 1, 3, 2, 5}, live{1, 0, 1, 3, 6, 0, -1, 6, 9};
    auto unknown = live;
    unknown.state = 7;
    q.completed = {other};
    q.current = {live, done, dropped, other, unknown, dropped};
    q.CleanupFinishedQuests();
    check(q.current == std::vector{live, unknown} && q.completed == std::vector{other, done, other},
          "quest cleanup, archive order, or consecutive erases");
    q.current = {done};
    q.DoTurn();
    q.DoTurn();
    check(q.current.empty() && q.completed == std::vector{other, done, other, done},
          "quest manager duplicated cleanup");
}

void test_event_choice() {
    c6::Random rng;
    world::EventChoices choices;
    check(choices.GetTotalWeight() == 0 && choices.ChooseByWeight(rng) == 0 &&
              rng.calls == 1 && rng.seed == 0x3039, "empty weight vector still draws");
    choices.weights = {{4, 82}, {3, 18}};
    check(choices.GetTotalWeight() == 100 && choices.ChooseByWeight(rng) == 3,
          "exact weighted boundary must advance");
    choices.weights = {{6, 1}, {2, 65535}};
    check(choices.ChooseByWeight(rng) == 6 && rng.seed == 0xa70427df && rng.calls == 3,
          "bound must narrow to zero and consume a draw");
    choices.weights = {{7, 0}, {3, 0}};
    check(choices.ChooseByWeight(rng) == 3, "zero weights must fall back to final index");
    choices.weights = {{2, std::numeric_limits<Id>::max()}, {1, 1}};
    check(choices.GetTotalWeight() == std::numeric_limits<Id>::min(), "weight sum wrap");

    choices.events = {{7, 2, 3, 4, 5, 6}, {9, 6, 5, 4, 3, 2}};
    choices.weights = {{1, 10}};
    auto copy = choices.ChooseEvent(rng);
    choices.events.clear();
    check(copy == world::PossibleEvent{9, 6, 5, 4, 3, 2}, "selection must copy all six fields");
    const auto calls = rng.calls;
    try {
        (void)choices.ChooseEvent(rng);
        check(false, "invalid provider index accepted");
    } catch (const std::out_of_range&) {
        check(rng.calls == calls + 1, "invalid provider index must fail after selection");
    }
}

void test_volcanoes() {
    World w;
    auto& rng = w.f.game.gameplay;
    auto& events = w.manager.random_events;
    auto& v = events.volcanoes;
    check(v.GetPercentVolcanoesActive() == 100, "empty volcano percentage");
    v.normal = {{-1, 4, 0}, {1, 5, -1}, {2, 6, 2}};
    v.wonders = {{1}};
    check(!v.normal[0].IsActive() && v.normal[2].IsActive() && v.wonders[0].IsActive() &&
              v.GetNumNormalVolcanoes(false) == 3 && v.GetNumNormalVolcanoes(true) == 2 &&
              v.GetNumActiveVolcanoes() == 1 && v.GetPercentVolcanoesActive() == 50,
          "normal, named and natural wonder counts");
    v.SetVolcanoActive(true, 42, rng, w);
    check(v.normal[1].active_since == 42 && v.normal[0].active_since == 0 &&
              w.reports == std::vector<Id>{5} && w.notices == std::vector{0x83a55269u},
          "activation selection or visibility");
    v.SetVolcanoActive(true, 43, rng, w);
    check(rng.calls == 1, "no named volcano available");
    v.SetVolcanoInactive(true, rng, w);
    check(v.normal[1].active_since == -1 && w.reports == std::vector<Id>{5, 5} &&
              w.notices == std::vector{0x83a55269u, 0xd387ec4du}, "deactivation reports");

    v.wonders.clear();
    v.normal = {{-1, 7, 9}, {1, 8, 3}};
    rng.Initialize(11);
    v.SetVolcanoInactive(true, rng, w);
    check(v.GetNumActiveVolcanoes() == 2 && rng.calls == 1 && w.reports.size() == 2,
          "unnamed active volcano affects bound but cannot be selected");
    v.SetVolcanoInactive(false, rng, w);
    check(v.normal[0].active_since == -1, "unnamed inactive target");
    v.SetVolcanoActive(false, 3, rng, w);
    check(v.normal[0].active_since == 3, "unnamed active target");

    v.normal = {{-1, 1}};
    rng.Initialize(1);
    check(!events.ChangeVolcanoStatus(3, 5, rng, w), "unnamed volcano only");
    v.normal = {{2, 2}, {3, 3}, {4, 4}};
    check(!events.ChangeVolcanoStatus(3, 5, rng, w), "missing realism");
    w.target = 0;
    check(!events.ChangeVolcanoStatus(3, 5, rng, w) && rng.calls == 0, "no active volcano");
    w.target = 100;
    events.game_end = 31;
    // 30 / (2 * 3) is 5, reduced to 1 for a deficit of three. Seed 1
    // would give a nonzero roll at 5. The next draw picks index 1.
    check(events.ChangeVolcanoStatus(3, 5, rng, w) && v.normal[1].active_since == 5 &&
              rng.calls == 2 && rng.seed == 0x967eb0e7, "volcano catch-up and selection draws");
    w.target = 33;
    check(v.GetPercentVolcanoesActive() == 33, "integer volcano percentage");
    events.game_end = 501;
    check(!events.ChangeVolcanoStatus(3, 6, rng, w) && rng.calls == 3,
          "failed status roll must skip selection");
    events.game_end = 2;
    check(events.ChangeVolcanoStatus(3, 7, rng, w) && v.normal[1].active_since == -1 &&
              rng.calls == 5, "equal percentage deactivates, zero-bound draw");
}

void test_random_events() {
    World w;
    auto& events = w.manager.random_events;
    auto& rng = w.f.game.gameplay;
    auto& trace = w.f.trace;
    events.game_start = 10;
    events.start_turn = 3;
    events.configured_realism = 3;
    check(events.GetExpectedGameTurns() == 500 && events.GetRealism() == 3, "event defaults");
    events.speed_turns = {10, std::nullopt, 20};
    events.realism = 0;
    check(events.GetExpectedGameTurns() == 30 && events.GetRealism() == 0, "event overrides");
    events.realism = -1;
    events.game_end = 40;
    events.speed_turns = {-1};
    check(events.GetExpectedGameTurns() == 30, "game length overrides speed");
    events.DoTurn(15, rng, w);
    events.enabled = true;
    events.DoTurn(11, rng, w);
    check(trace.empty() && rng.calls == 0, "early or disabled events");
    events.DoTurn(12, rng, w);
    const std::vector<std::string> no_event{"continue", "compile", "log", "notifications"};
    check(trace == no_event && rng.calls == 0, "empty candidates still notify");
    trace.clear();
    w.candidates.events = {{}};
    w.candidates.weights = {{0, 5}};
    events.DoTurn(13, rng, w);
    check(trace == no_event && rng.calls == 1 && w.applied.empty(), "sentinel event draw");
    trace.clear();
    rng.Initialize(0);
    w.target = 80;
    events.volcanoes.normal = {{1, 19}};
    w.candidates.events = {{}, {9, 3, -1, 1, 4, 19}};
    w.candidates.weights = {{0, 60}, {1, 40}};
    events.DoTurn(14, rng, w);
    check(trace == std::vector<std::string>{"continue", "compile", "log", "apply", "notifications"}
              && w.applied == std::vector{w.candidates.events[1]} &&
              events.volcanoes.normal[0].active_since == 14 && rng.calls == 3 &&
              rng.seed == 0xa70427df && w.f.game.map.calls == 0 && w.f.game.policy.calls == 0,
          "event selection after volcano transition, game RNG only");
}

void test_congress() {
    World w;
    using C = world::Congress;
    auto& c = w.manager.congress;
    auto& segments = c.segments;
    segments.indices = {{C::regular, 1}, {C::special, 2}, {C::resolution, 3}, {11, 0},
                        {12, -1}, {13, 4}};
    segments.disabled = {false, false, false, false};
    for (const auto type : {11u, 12u, 13u, 14u}) {
        segments.SetTurnSegmentDisabled(type, true);
        check(segments.IsTurnSegmentDisabled(type) == (type != 11),
              "segment read accepts index zero, write rejects it, invalid reads disabled");
    }
    segments.SetTurnSegmentDisabled(C::regular, true);
    check(segments.IsTurnSegmentDisabled(C::regular), "valid segment disable");
    segments.SetTurnSegmentDisabled(C::regular, false);
    check(!segments.IsTurnSegmentDisabled(C::regular), "valid segment enable");
    c.AwardFavor(w);
    check(w.favor == std::vector<std::pair<Id, Id>>{{1, -2}, {0, 0}},
          "alive order, signed Q8 shift and zero award");
    w.favor.clear();
    c.DoTurn(w);
    check(w.favor.empty() && c.session_counter == 0 && c.elapsed == 0 &&
              segments.disabled == std::vector<bool>{false, true, true, true},
          "disabled congress must disable every segment");
    c.enabled = true;
    c.era = 1;
    c.initial_era = 2;
    c.turns_between_sessions = 2;
    c.DoTurn(w);
    check(c.session_counter == 1 && c.elapsed == 1 && w.favor.size() == 2 &&
              w.discussion_checks == 0, "favor and counters before congress era");
    c.era = 2;
    w.discussions = true;
    c.DoTurn(w);
    check(c.session_counter == 2 && c.elapsed == 2 &&
              segments.disabled == std::vector<bool>{false, true, false, true},
          "special session defers due normal session");
    w.discussions = false;
    c.DoTurn(w);
    check(c.session_counter == 0 && c.elapsed == 3 &&
              segments.disabled == std::vector<bool>{false, false, true, true},
          "only normal counter resets");
    c.DoTurn(w);
    check(c.session_counter == 1 && segments.disabled == std::vector<bool>{false, true, true, true},
          "disable stale segments");
    c.DoTurn(w);
    check(c.session_counter == 0 && c.elapsed == 5 && !segments.IsTurnSegmentDisabled(C::regular),
          "regular session threshold is inclusive");
    c.session_counter = c.elapsed = std::numeric_limits<Id>::max();
    c.DoTurn(w);
    check(c.session_counter == std::numeric_limits<Id>::min() && c.elapsed == c.session_counter,
          "congress counter wrap");
}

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
    techs.SetScienceRateChange(256);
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
        test_world_dispatch();
        test_pantheon_rotation();
        test_world_quests();
        test_event_choice();
        test_volcanoes();
        test_random_events();
        test_congress();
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
