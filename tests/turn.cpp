#include "c6/messages.hpp"
#include "c6/message_stream.hpp"
#include "c6/unit_commands.hpp"
#include "unit_owner_fixture.hpp"
#include "c6/player_operations.hpp"
#include "c6/decision_expiry.hpp"
#include "c6/city_command_requests.hpp"
#include "c6/turn.hpp"
#include "c6/initialization.hpp"
#include "c6/player_events.hpp"
#include "c6/improvement_entry.hpp"
#include "construction_fixture.hpp"
#include "c6/npc.hpp"
#include "c6/quests.hpp"
#include "c6/eras.hpp"
#include "c6/espionage.hpp"
#include "c6/stats.hpp"

#include "c6/game.hpp"
#include "c6/hotseat.hpp"
#include "c6/deals.hpp"
#include "c6/diplomacy.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/war_declaration.hpp"
#include "c6/gossip.hpp"
#include "c6/congress.hpp"
#include "c6/capabilities.hpp"
#include "c6/emergency.hpp"
#include "c6/climate.hpp"
#include "c6/random_events.hpp"
#include "c6/weather.hpp"
#include "c6/monopolies.hpp"
#include "c6/plot_yield.hpp"
#include "c6/fallout.hpp"
#include "c6/relations.hpp"
#include "c6/fortify.hpp"
#include "c6/heroes.hpp"
#include "c6/city_transfer.hpp"
#include "c6/upkeep.hpp"
#include "c6/power.hpp"
#include "c6/city_yield.hpp"
#include "c6/trade.hpp"
#include "c6/unit_activation.hpp"
#include "c6/production.hpp"

#include <algorithm>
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
    std::vector<c6::RoundReport> rounds;
    std::vector<c6::GameTurnComplete> outbox;
    bool timer_started = false;
    double seconds = 0;
    int autoplay_calls = 0;
    bool stop_autoplay = false;
    Id pending = -1;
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
        global_ai.work_count = !state.players[id].human;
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
        check(state.GetPlayerProcessingAutomation() == id, "host automation sees its owner");
        check(!state.players[id].active && !state.players[id].automation_processed,
              "automation before deactivation");
        trace.push_back("automation " + std::to_string(id));
        return unready == id;
    }

    void DoTurnDeactivate(Id id) override {
        global_ai.work_count = 0;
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

    void StartEndTurnTimer() override { timer_started = true; }
    double EndTurnSeconds() const override {
        check(timer_started, "round timer was never started");
        return seconds;
    }
    void ReportRound(c6::RoundReport report) override { rounds.push_back(report); }
    void BroadcastGameTurnComplete(c6::GameTurnComplete message) override { outbox.push_back(message); }
    bool TestAutoPlayEndTurn() override {
        ++autoplay_calls;
        return stop_autoplay;
    }

    void EndWorldTurn(Id turn) override {
        check(state.phase == -1 && turn == state.turn, "end signal phase or turn mismatch");
        trace.push_back("end world " + std::to_string(turn));
    }

    void ProcessPendingDiplomacy() override { trace.emplace_back("diplomacy"); }

    void complete(Id id, bool paused = false) {
        state.ExecutePlayerTurnComplete(id, reason, paused, *this);
    }
};

// The externally supplied choices use the same queue as other game commands.
struct QueuedTurns final : Fixture {
    c6::messages::Manager manager;
    c6::messages::Context context{manager, state, *this};
    QueuedTurns() {
        manager.Initialize();
        manager.BindTurns(state, *this);
        context.broadcast = [&](std::string_view bytes) { context.QueueMessage(state.local_player, bytes); };
    }

    void DoTurn(Id id) override {
        const bool first = pending == -1;
        Fixture::DoTurn(id);
        if (first && pending != -1)
            context.QueueMessage(id, c6::messages::Encode(c6::PlayerTurnComplete{id, reason}));
    }

    void complete(Id id) {
        check(context.RequestEndTurnIfReady(id), "human completion must begin at a decision");
        context.ProcessMessages();
    }

    void process_message() {
        check(pending >= 0 && context.HasPendingMessages(), "expected queued completion");
        pending = -1;
        context.ProcessMessages();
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

void test_world_great_people() {
    World w;
    auto& world = w.manager;
    world.gameplay.Initialize(3);
    c6::great_people::GreatPeople people;
    people.eras = {{0, 50}};
    people.start_era = people.current_era = 0;
    people.classes.resize(1);
    people.individuals = {{0, 0}, {0, 0}};
    people.present = {{0}};
    people.report_timeline = [&] {
        check(!world.timeline_initialized && people.GetAvailablePersonByClass(0) == 1,
              "report follows selection and precedes initialization flag");
        w.f.trace.push_back("rolled");
    };
    world.great_people = &people;
    world.GreatPeopleDoTurn();
    world.GreatPeopleDoTurn();
    check(world.gameplay.calls == 1 && world.gameplay.seed == 0xc5531b80 &&
          w.f.trace == std::vector<std::string>{"rolled", "guarantees", "guarantees"},
          "one timeline draw, per-turn guarantees and managed claim checks");
}

void test_live_map_turn() {
    using namespace c6;
    World w;
    Map map{5, 4, true, false};
    plot_yield::Definitions definitions;
    plot_yield::Rules rules{map, definitions};
    map_turn::FeatureManager features{rules};
    map_turn::RiverManager rivers{rules};
    plot_yield::River river{7, {3}, {{7, 1, 2, true}}};
    rivers.rivers = {&river};
    w.manager.random_events.volcanoes.normal = {{2, 6, 5, {1}, {{6, 2, 1}}}};
    w.components = 3;
    w.manager.rivers = {0, &rivers};
    w.manager.features = {2, &features};
    auto& trace = w.f.trace;
    features.reports.revealed_state = [](int, int) { return 2; };
    features.reports.send = [&](const map_turn::Report& report) {
        check(!report.active, "expiry reports clear activity");
        trace.emplace_back(report.type == map_turn::Report::Type::eruption ? "eruption" : "flood");
    };
    rivers.reports = features.reports;
    monopolies::Manager economy;
    economy.capability = [&](unsigned key) {
        check(key == 0x10c40410 && trace.back() == "emergency", "economic capability and order");
        trace.emplace_back("monopolies");
        return false;
    };
    w.manager.economy = &economy;
    w.manager.DoBeginTurn(8);
    check(trace == std::vector<std::string>{"flood", "map 1", "eruption", "eruption",
              "climate", "timeline", "guarantees", "claims", "fallout", "reactors",
              "relations", "eras", "emergency", "monopolies", "heroes"} &&
          features.susceptible == std::vector<int>{1} && rivers.GetNumFloods() == 1,
          "bound map slots, retained flood and rebuilt eruption cache");
    trace.clear();
    w.manager.MapDoTurn(9);
    check(trace == std::vector<std::string>{"map 1"} && !w.manager.gameplay.calls,
          "expiry does not repeat or consume gameplay draws");
}

void test_world_heroes() {
    World w;
    c6::identity::Context context;
    c6::heroes::Manager heroes{context};
    w.manager.hero_manager = &heroes;
    heroes.track = [&](int turn, auto players, auto classes) {
        check(turn == 8 && players.size() == 2 && players.front().id == 1 && classes.empty() &&
              w.f.trace.back() == "economy", "bound heroes after economics in alive-major order");
        w.f.trace.emplace_back("heroes tracked");
    };
    w.manager.DoBeginTurn(8);
    check(w.f.trace.back() == "heroes tracked", "bound heroes replace fallback");
}

void test_world_dispatch() {
    World w;
    auto& m = w.manager;
    auto& trace = w.f.trace;
    m.temp_routes = {4, 5};
    m.BaseDoBeginTurn();
    m.MapDoTurn(1);
    check(trace.empty() && m.temp_routes.size() == 2 && !m.timeline_initialized,
          "base begin and empty map are inert");
    w.components = 1;
    w.resize_map = true;
    m.MapDoTurn(1);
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

void test_reactor_timing() {
    using namespace c6;
    World w;
    Map map{5, 5, false, false};
    world::Fallout fallout{map};
    fallout.OnMapInitialized();
    fallout.buildings = {{true, 0}};
    fallout.AddNuclearReactor(12, 1);
    fallout.reactors[0].age = 3;
    fallout.district_type = [](int) { return 7; };
    fallout.is_city = [](int) { return false; };
    w.manager.fallout = &fallout;
    ResourceClimate resources;
    climate::Manager atmosphere{resources};
    random_events::Manager events{atmosphere};
    CityBuildings buildings{{{12}}};
    events.buildings_at = [&](int) { return &buildings; };
    events.definitions = {{.type=9, .effect_operator=random_events::nuclear_accident,
        .frequencies={{3, 26}}, .damage={{1, 0}}, .min_turn_at_risk=4}};
    auto& state = w.manager.random_events;
    state.manager = &events;
    state.enabled = true;
    state.configured_realism = 3;
    state.game_end = 11;
    w.manager.DoBeginTurn(4);
    check(fallout.GetReactorAge(12) == 4 && events.history.empty() && !w.manager.gameplay.calls,
          "event selection sees age before increment");
    w.manager.DoBeginTurn(5);
    check(fallout.GetReactorAge(12) == 5 && fallout.reactors[0].last_accident == 5 &&
          events.history.size() == 1 && events.history[0].start_plot == 12 &&
          buildings.IsPillaged(0) && w.manager.gameplay.calls == 2,
          "weighted selection, building update and zero-percent center draw");
    w.manager.DoBeginTurn(6);
    check(events.history.size() == 1 && w.manager.gameplay.calls == 2 &&
          fallout.GetReactorAge(12) == 6, "pillage stops selection without pausing age");
}

void test_bound_sea_level() {
    using namespace c6;
    World w;
    auto& state = w.manager.random_events;
    state.enabled = true;
    state.configured_realism = 3;
    state.game_end = 101;
    Map grid{5, 4, true, false};
    plot_yield::Definitions definitions;
    plot_yield::Rules tiles{grid, definitions};
    auto& coast = tiles.plots[3];
    coast.owner = 0;
    coast.improvement = 1;
    ResourceClimate resources;
    resources.definitions[0] = {4, 500};
    climate::Manager atmosphere{resources};
    atmosphere.map = &tiles;
    atmosphere.ever_alive_majors = w.majors;
    atmosphere.co2_per_degree = 2000;
    atmosphere.lowlands = {{1, 3}};
    atmosphere.coastal_types = {{1, 99, 100}};
    atmosphere.events = {{5, 99, 2, 0, 2, 11, true}};
    random_events::Manager events{atmosphere};
    events.definitions = {{.type=5, .effect_operator=climate::sea_level, .severity=2,
                           .climate_points=2, .frequencies={{3, 1}}}};
    state.manager = &events;
    w.manager.DoBeginTurn(1);
    check(events.history.empty() && !coast.pillaged && !w.manager.gameplay.calls,
          "no event at the initial temperature");
    resources.ConsumeResource(0, 0, 2, 3, true);
    w.manager.DoBeginTurn(2);
    check(atmosphere.IsFlooded(3) && coast.pillaged && atmosphere.last_sea_level_points == 2 &&
          events.history.size() == 1 && events.history[0].type == 5 &&
          events.history[0].start_turn == 2 && events.history[0].end_turn == 2 &&
          w.manager.gameplay.calls == 1 && w.applied.empty(),
          "fuel consumption triggers a single weighted sea level event and floods a worked improvement");
    w.manager.DoBeginTurn(3);
    check(events.history.size() == 1 && w.manager.gameplay.calls == 1 &&
          state.choices.events.empty(), "sea level threshold cannot fire twice");
}

void test_weather_turn() {
    using namespace c6;
    World w;
    auto& state = w.manager.random_events;
    auto& rng = w.manager.gameplay;
    rng.Initialize(0);
    Map grid{5, 5, false, false};
    plot_yield::Definitions defs;
    plot_yield::Rules tiles{grid, defs};
    for (auto& tile : tiles.plots) tile.terrain = 0;
    ResourceClimate resources;
    climate::Manager atmosphere{resources, &tiles};
    random_events::Manager events{atmosphere};
    weather::Manager weather{events};
    events.weather = &weather;
    state.manager = &events;
    state.enabled = true;
    state.start_turn = 6;
    state.configured_realism = 3;
    state.game_start = 0;
    events.definitions = {
        {.type=0, .effect_operator=random_events::storm, .severity=2, .duration=3,
         .hexes=3, .movement=1, .terrains={0}},
        {.type=1, .effect_operator=random_events::one_off, .duration=2, .hexes=1}
    };
    weather.winds = {{1, -90, 90, 1}};
    weather.alive_majors = {0, 1};
    weather.notices = {{1, 88}};
    weather.effects.revealed = [](Id id, Id) { return id == 1; };
    std::vector<std::uint32_t> messages;
    weather.effects.notify = [&](Id player, const weather::Notice& notice) {
        check(player == 1, "unrevealed event notice");
        messages.push_back(notice.notification);
    };
    events.ApplyEvent(state, {.type=0, .plot=11}, 4, rng);
    events.ApplyEvent(state, {.type=1, .plot=12}, 4, rng);
    state.DoTurn(4, rng, w);
    check(weather.pending.size() == 1 && messages.size() == 1 && rng.calls == 1 &&
          events.history[0].current_plot == 11, "early turn preserves pending notice and storm");
    messages.clear();
    state.DoTurn(5, rng, w);
    check(weather.pending.empty() && state.choices.events.empty() &&
          messages == std::vector<std::uint32_t>{0x64ef5109, 88} &&
          events.history[0].current_plot == 12 && rng.calls == 4,
          "move before grouped delivery, even with no new events");
    state.DoTurn(6, rng, w);
    check(weather.active_one_offs.empty() && !weather.HaveActiveStorm() &&
          weather.storms.at(0).endpoints == std::vector<Id>{11, 12, 13} &&
          events.history[0].current_plot == 13 && rng.calls == 7 &&
          w.f.trace == std::vector<std::string>{"log", "log"},
          "storm expires after final move and skips external continuations");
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

void test_world_capabilities() {
    World w;
    auto& congress = w.manager.congress;
    auto& events = w.manager.random_events;
    c6::capabilities::Manager rules;
    congress.capabilities = events.capabilities = &rules;
    events.configured_realism = 3;
    events.enabled = congress.enabled = true;
    congress.DoTurn(w);
    events.DoTurn(1, w.manager.gameplay, w);
    check(!congress.elapsed && w.f.trace.empty(), "absent capabilities disable supplied defaults");
    events.enabled = congress.enabled = false;
    rules.Initialize(c6::capabilities::Rules{{0x72ce2afb}});
    events.DoTurn(2, w.manager.gameplay, w);
    congress.DoTurn(w);
    check(!congress.elapsed && w.f.trace == std::vector<std::string>{
              "continue", "compile", "log", "notifications"}, "random events only");
    rules.Initialize(c6::capabilities::Rules{{0x7237dec9}});
    w.f.trace.clear();
    events.DoTurn(3, w.manager.gameplay, w);
    congress.DoTurn(w);
    check(congress.elapsed == 1 && w.favor.size() == 2 && w.f.trace.size() == 2 &&
          !w.manager.gameplay.calls, "reloaded world congress only");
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
    c6::components::Context parent;
    c6::components::XP2Game components{parent, [](auto, auto) -> c6::components::Factory {
        return [] { return std::make_unique<c6::components::Component>(); };
    }};
    components.RegisterComponents();
    c6::diplomacy::DiplomaticRelations::RegisterComponent(components, "DiplomaticRelations",
        c6::diplomacy::DiplomaticRelations::CreateComponent);
    components.rules.Register("DIPLOMACY", [] {
        auto rules = std::make_unique<c6::diplomacy::DiplomacyRules>();
        rules->max_time_between_meetings = 4;
        rules->speed.cost_percent = 50;
        return rules;
    });
    components.CreateComponents();
    c6::diplomacy::Manager sessions;
    c6::diplomacy::MessageRegistry registry;
    c6::diplomacy::SessionSetup setup{sessions, registry, w.f};
    c6::test::ConstructionFixture host;
    host.game.diplomacy_setup = &setup;
    host.game.components = &components;
    check(host.game.InitializeGame() && w.f.diplomacy == &sessions &&
          w.manager.relations == c6::diplomacy::DiplomaticRelations::Edit(components) &&
          c.diplomacy_rules && w.manager.relations && w.manager.relations->rules == c.diplomacy_rules &&
          c.SessionInterval() == 2, "session setup binds the registered relations and scaled Congress interval");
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

void test_turn_manager_constructor() {
    Activation host;
    c6::movement::Player owner;
    c6::PlayerTurnManager manager{owner, host};
    check(&manager.player == &owner && &manager.effects == &host && !manager.upkeep &&
          host.steps.empty() && !host.ai_activations, "constructor binds owner without activation");
}

void test_influence_map() {
    Activation a;
    a.manager.UpdateInfluenceMap();
    check(a.steps == std::vector{c6::ActivationStep::update_influence_map} &&
          a.ai_activations == 0 && !a.random.calls, "only the external influence map is called");
}

void test_visibility_deactivation() {
    using namespace c6;
    using Step = ActivationStep;
    test::ConstructionFixture f;
    f.game.grants = &f.grants;
    f.game.InitializePlayerManager();
    diplomacy::Manager sessions;
    diplomacy::DiplomaticRelations relations{5};
    contact::Manager contacts{f.game, relations, sessions, 0};
    gossip::Manager records{contacts};
    diplomacy::PlayerDiplomacy players[5];
    for (int i : {0, 2, 4, 1, 3}) {
        f.config.slots[i].level = i == 3 ? contact::minor : initialization::major;
        f.game.ManagerInitializePlayer(i, 0);
        players[i].player = i;
        relations.players[i] = &players[i];
    }
    f.game.SetCurrentGameTurn(65540);
    f.gameplay.Initialize(591941);
    auto& owner = f.grants.State(0);
    owner.names = {{false, false}, {true, false}};
    owner.name_counts = {0, 0};
    owner.movement.civilization_level = initialization::major;
    auto& a = players[0];
    a.alive_majors = {1, 0, 2, 3, 4}; // The manager's ordered list is authoritative.
    for (int i : {1, 2, 3}) a.SetHasMet(i, contacts);
    a.SetVisibilityOn(2, 1, relations);
    Activation host;
    PlayerTurnManager manager{owner.movement, host};
    influence::PlayerInfluence influence;
    PlayerResources stock{Economic{100}, {}};
    PlayerUpkeep upkeep{f.techs, owner.techs, owner.treasury, f.culture, owner.culture, influence, stock};
    manager.upkeep = &upkeep;
    manager.gossip = &records;
    upkeep.diplomacy = &a;
    records.changed = [&](const auto* viewer, const auto* viewed) {
        const auto& row = records.history.back();
        check(viewer == &f.game.players[0] && viewed == &f.game.players[row.GetViewedPlayer()] &&
              row.GetViewingPlayer() == 0 && host.steps.empty() &&
              records.history.size() == f.gameplay.calls, "write and draw precede signal and AI shutdown");
        if (records.history.size() == 1) {
            f.game.SetCurrentGameTurn(7);
            a.SetVisibilityOn(1, 3, relations);
        }
    };
    manager.DoTurnDeactivate(f.processor.players[0]);
    check(host.steps == std::vector{Step::deactivate_ai_control, Step::deactivate_cities} &&
          records.history.size() == 2 && records.history[0].GetViewedPlayer() == 2 &&
          records.history[0].GetTurn() == 4 && records.history[0].GetSourceNameIndex() == 1 &&
          records.history[1].GetViewedPlayer() == 1 && records.history[1].GetTurn() == 7 &&
          records.history[1].GetSourceNameIndex() == 0 && records.history[1].GetVisibility() == 3 &&
          f.gameplay.seed == 3425959115u && f.gameplay.calls == 2 && !f.map_rng.calls,
          "met living majors in allocation order with fresh turn and level");
    f.game.SetCurrentGameTurn(9);
    a.RecordVisibilityLevels(records);
    check(records.history.size() == 2 && f.gameplay.calls == 2, "unchanged pairs skip selection");
    a.SetVisibilityOn(2, 0, relations);
    owner.movement.civilization_level = contact::minor;
    manager.DoTurnDeactivate(f.processor.players[0]);
    check(records.history.size() == 2 && f.gameplay.calls == 2, "minor bypasses recording");
    f.game.InitializeAliveState(2, false);
    f.game.InitializeLists();
    a.RecordVisibilityLevels(records);
    check(records.history.size() == 2 && f.gameplay.calls == 2, "eliminated major excluded");
}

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

void test_defeated_active_player() {
    Fixture f;
    auto& state = f.state;
    state.GameUpdate(f);
    state.GameUpdate(f);
    auto& defeated = state.players[0];
    check(defeated.active && defeated.turn_updates == 1, "active before defeat");
    defeated.alive = false;
    try {
        state.GameUpdate(f);
        throw std::runtime_error("active dead player without a completion flag");
    } catch (const std::invalid_argument&) {}
    state.SetTurnComplete(0, true, 0xb6fa1284, f);
    f.trace.clear();
    state.GameUpdate(f);
    check(!defeated.active && defeated.automation_processed && defeated.turn_updates == 1 &&
          state.ActivePlayer() == 1 && state.active_count == 1 &&
          std::ranges::count(f.trace, "deactivate 0") == 1 &&
          std::ranges::count(f.trace, "automation 0") == 0 && f.trace.back() == "diplomacy",
          "defeat hands off without a dead player's update or movement");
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
    f.idle.overflow_q8 = 53;
    f.a.manager.completion_cities = &f.cities;
    f.managers[0] = &f.a.manager;
    check(s.SetTurnComplete(0, true, timer, f) && !f.idle.overflow_q8 && !f.calls,
          "scheduler delivers the forced completion directly to the bound city manager");
    f.managers[0] = nullptr;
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
    c6::messages::Manager delivery;
    delivery.Initialize();
    messages::PauseState pause;
    delivery.BindPause(pause);
    delivery.BindTurns(s, f, [&] { return pause.IsPaused(); });
    delivery.QueueMessage(0, messages::Encode(messages::GamePaused{true}));
    delivery.QueueMessage(0, messages::Encode(PlayerTurnComplete{0, forced}));
    delivery.ProcessMessages();
    check(f.reports == std::vector<TurnReport>{{TurnReport::Type::paused_completion, 0}} &&
          f.trace.empty() && f.calls == 1 && f.idle.overflow_q8 == 89, "paused completion");
    delivery.QueueMessage(0, messages::Encode(messages::GamePaused{false}));
    delivery.QueueMessage(0, messages::Encode(PlayerTurnComplete{0, forced}));
    delivery.ProcessMessages();
    check(f.calls == 5 && !f.idle.overflow_q8 && f.busy.overflow_q8 == 13 &&
          s.ActivePlayer() == 1, "forced request multiplicity");
    const auto after = s;
    f.trace.clear();
    PlayerTurnComplete{0, timer}.Execute(s, false, f);
    check(s == after && f.trace.empty() && f.calls == 5, "duplicate completion");

    Fixture g;
    delivery.BindTurns(g.state, g);
    std::vector<std::uint32_t> signals;
    delivery.signal = [&](auto type) { signals.push_back(type); };
    delivery.QueueMessage(0, messages::Encode(messages::GameUpdate{0, false, 2}));
    delivery.ProcessMessages();
    check(std::ranges::count(g.trace, "diplomacy") == 2 &&
          signals == std::vector<std::uint32_t>{0xb186b9fb, 0x9ea4c222}, "requested game updates and signals");
    g.trace.clear();
    delivery.QueueMessage(1, messages::Encode(GameTurnComplete{1}));
    delivery.ProcessMessages();
    check(g.state.players[1].IsGameTurnComplete() && !g.state.players[1].IsTurnComplete() &&
          g.state.ActivePlayer() == 0 && g.trace.back() == "diplomacy",
          "game completion of an inactive sender");
    g.state.advance_turn = true;
    g.trace.clear();
    GameTurnComplete{0}.Execute(g.state, g);
    signals.clear();
    messages::GameUpdate{0, false, 1}.Execute(g.state, g, delivery.signal);
    check(signals == std::vector<std::uint32_t>{0xb186b9fb}, "skipped game update still signals");
    check(g.state.NeedsTurnAdvance() && !g.state.players[0].game_turn_complete &&
          g.trace.empty(), "game completion ignored when already advancing");
}

void test_player_end_manager() {
    using enum c6::ActivationStep;
    using Steps = std::vector<c6::ActivationStep>;
    Activation a;
    a.player.civilization_level = 0x253718b0;
    check(a.manager.IsMajor(), "major civilization level");
    a.manager.DoBeginTurn();
    a.manager.DoTurn(human);
    check(a.steps == Steps{begin_ai_turn}, "human ran AI control");
    a.manager.DoTurn(npc);
    a.manager.DoTurnDeactivate(human);
    a.manager.DoEndTurn(13);
    check(a.steps == Steps{begin_ai_turn, ai_turn, record_visibility, deactivate_ai_control,
                           deactivate_cities, deactivate_resources, end_units, end_cities, end_culture},
          "ordered player managers");
    a.steps.clear();
    a.player.civilization_level = 0xd959ec24;
    check(!a.manager.IsMajor(), "barbarian considered major");
    a.manager.DoTurnDeactivate(npc);
    a.manager.DoEndTurn(13);
    check(a.steps == Steps{deactivate_ai_control, deactivate_cities, deactivate_resources,
                           end_units, end_cities, end_culture}, "barbarian end path");

    struct Bound final : Fixture {
        void ReportTurn(c6::TurnReport report) override { reports.push_back(report); }
    } f;
    f.state.players.fill({});
    f.state.players[1] = human;
    f.managers[1] = &a.manager;
    a.steps.clear();
    f.state.Update(f);
    f.state.Update(f);
    f.unready = 1;
    f.complete(1);
    check(a.steps.front() == begin_ai_turn && a.steps.back() == update_influence_map &&
          a.ai_activations == 1 && f.outbox.empty(), "reactivation must skip deactivation");
    f.unready = -1;
    a.steps.clear();
    f.complete(1);
    check(a.steps == Steps{deactivate_ai_control, deactivate_cities, deactivate_resources,
                           end_units, end_cities, end_culture} && f.outbox.size() == 1,
          "bound scheduler end managers missing or duplicated");
    f.state.players[1].human = false;
    f.state.DoTurn(1, f);
    check(a.steps.back() == ai_turn, "bound AI turn");
}

struct EndCities final : c6::CityEndEffects {
    Activation roster;
    c6::CityEndTurn manager{roster, *this};
    std::map<Id, c6::TurnDistrict> districts;
    std::map<Id, std::int32_t> damage, outer;
    c6::TurnDistrict& add(Id id, std::int32_t current = 0) {
        damage[id] = current;
        return districts.emplace(id, c6::TurnDistrict{.id = id, .garrison_damage = damage[id],
                                 .outer_damage = outer[id],
                                 .garrison_max = 100}).first->second;
    }
    std::map<Id, std::vector<Id>> orders;
    std::vector<std::string> log;
    bool can_raze = false;
    void StartDestroy(Id city, std::int32_t directive) override {
        check(directive == 2, "unexpected city directive");
        log.push_back("command " + std::to_string(city));
        if (city == 9) {
            roster.cities.erase(1);
            roster.cities.at(2).just_rebelled_from = -1;
            roster.cities.at(3).just_conquered_from = 4;
        }
    }
    std::span<const Id> DistrictOrder(Id city) const override { return orders.at(city); }
    c6::TurnDistrict* FindDistrict(std::int32_t owner, Id id) override {
        check(owner == 4, "district owner");
        return districts.contains(id) ? &districts.at(id) : nullptr;
    }
    void SignalBesieged(Id city) override {
        log.push_back("siege " + std::to_string(city));
        orders.at(city).push_back(5);
    }
    void NotifyBesieged(std::int32_t owner, Id city, std::uint32_t type) override {
        check(owner == 4 && city == 2 && type == 0x17ca2d2f, "siege notification");
        log.emplace_back("notify");
    }
    std::int32_t GarrisonHeal() const override { return 15; }
    bool IsMajor(std::int32_t player) const override { return player == 3; }
    bool CanRaze(Id, std::int32_t) const override { return can_raze; }
    void ReportDamage(Id district, std::uint32_t defense, std::int32_t current,
                      std::int32_t previous) override {
        check(districts.at(district).GetDamage(defense) == current && current != previous,
              "district report must follow a change");
        log.push_back("damage " + std::to_string(district) + " " +
                      std::to_string(previous) + " " + std::to_string(current));
    }
};

void test_city_decisions() {
    EndCities c;
    auto& a = c.roster;
    a.cities = {{9, {4, -1}}, {1, {4, -1, 1}}, {2, {4, -1, -1, 5}}, {3, {4, -1}}};
    a.city_order = {9, 1, 2, 3};
    auto& city = a.cities.at(9);
    city.SetJustConqueredFrom(7);
    city.SetJustRebelledFrom(8);
    check(city.GetJustConqueredFrom() == 7 && city.GetJustRebelledFrom() == 8, "city origins");
    c.manager.CheckUnhandledCityDecisions(human);
    check(c.log == std::vector<std::string>{"command 9", "command 2"} &&
          city.GetJustConqueredFrom() == 7, "deferred human decisions and live lookup");
    a.city_order = {9, 2, 3};
    c.manager.DoTurnDeactivate(npc);
    check(city.GetJustConqueredFrom() == -1 && city.GetJustRebelledFrom() == -1 &&
          a.cities.at(3).GetJustConqueredFrom() == -1 && c.log.size() == 2,
          "NPC must clear both origins without commands");
    a.city_order.push_back(1);
    try {
        c.manager.DoTurnDeactivate(human);
        throw std::runtime_error("missing first-pass city accepted");
    } catch (const std::invalid_argument&) {}
}

void test_district_damage() {
    using D = c6::TurnDistrict;
    EndCities c;
    auto& d = c.add(4);
    d.city_center = true;
    d.outer_max = 30;
    d.SetDamage(D::outer, 45, c);
    d.SetDamage(D::outer, 30, c);
    d.SetDamage(D::garrison, -20, c);
    d.SetDamage(9, 40, c);
    check(d.GetDamage(D::outer) == 30 && d.GetDamage(9) == 0 && d.GetDamage(D::garrison) == 0 &&
          c.log == std::vector<std::string>{"damage 4 0 30"}, "district damage clamp and silence");
    d.SetLastTurnDamaged(3);
    d.ChangeDamage(D::garrison, 120, 9, 7, c);
    check(d.garrison_damage == 99 && d.last_turn_damaged == 7, "minor non-raze damage limit");
    d.ChangeDamage(D::garrison, 10, 9, 8, c);
    check(d.last_turn_damaged == 7, "zero capped delta marked as damage");
    d.ChangeDamage(D::garrison, 5, 3, 9, c);
    d.ChangeDamage(D::garrison, 5, -1, 10, c);
    check(d.garrison_damage == 100 && d.last_turn_damaged == 10,
          "positive applied delta marks even when already capped");
    d.ChangeDamage(D::garrison, -105, -1, 11, c);
    check(d.garrison_damage == 0 && d.last_turn_damaged == 10, "healing changed damage turn");
    c.can_raze = true;
    d.ChangeDamage(D::garrison, 100, 9, 12, c);
    check(d.garrison_damage == 100, "raze allowed");
}

void test_city_healing() {
    EndCities c;
    auto& a = c.roster;
    a.cities = {{2, {4, -1}}, {3, {4, -1}}};
    a.city_order = {2, 3};
    c.orders = {{2, {99, 1, 2, 3, 4}}, {3, {6}}};
    for (unsigned i = 1; i <= 6; ++i) {
        auto& d = c.add(i, 20);
        d.besieged = i <= 2;
        d.city_center = i == 2;
        d.contaminated = i == 3;
        d.pillaged = i == 4;
        d.outer_max = 60;
        d.outer_damage = 18;
    }
    c.manager.Heal(2, a.cities.at(2), 9);
    check(c.log == std::vector<std::string>{"siege 2", "notify", "damage 5 20 5"} &&
          c.outer[5] == 18, "siege order and appended district");
    c.orders.at(2) = {5};
    c.log.clear();
    c.manager.DoEndTurn(10);
    check(c.log == std::vector<std::string>{"damage 5 5 0", "damage 6 20 5"},
          "garrison-only healing in current city order");
    a.city_order = {42};
    try {
        c.manager.DoEndTurn(11);
        throw std::runtime_error("missing city accepted during healing");
    } catch (const std::invalid_argument&) {}
}

struct EndUnits final : c6::UnitEndEffects {
    using Health = c6::combat::MeleeUnit;
    Activation roster;
    Activation* owner = &roster;
    std::map<Id, Health> health;
    std::map<Id, c6::skip_turn::Operations> operations;
    std::map<Id, c6::TurnUnit> units;
    std::vector<std::string> log;
    std::vector<std::uint32_t> reports;
    std::vector<c6::UnitLoss> losses;
    mutable unsigned water_reads = 0;
    bool mark_movement = false;
    std::int32_t water = 0;
    c6::UnitEndPlot land{41};

    c6::TurnUnit& add(Id id) {
        owner->unit_order.push_back(id);
        health[id].id = id;
        auto& u = units.emplace(id, c6::TurnUnit{owner->player.units[id], health[id],
                                                 operations[id]}).first->second;
        u.plot = &land;
        u.type = 25;
        u.health.owner = 4;
        u.location = {7, 9};
        u.movement.eligible_to_heal = true;
        u.healing.territory = c6::combat::Territory::neutral;
        return u;
    }
    std::int32_t WaterDamage() const override { ++water_reads; return water; }
    std::int32_t FalloutDamage() const override { return 30; }
    c6::TurnUnit& FindUnit(Id id) override { return units.at(id); }
    void ReportUnit(Id id, std::uint32_t type, std::optional<std::int32_t> value) override {
        check(type == 0x705fc8ec ? value == 25 : !value, "unit report type payload");
        reports.push_back(type);
        log.push_back("report " + std::to_string(id));
    }
    void NotifyLoss(c6::UnitLossNotification notification) override {
        const auto [id, cause, type, recipient, location, hero_class] = notification;
        check(recipient == 4 && location == c6::PlotCoord{7, 9}, "loss notification recipient");
        check(cause == c6::UnitLoss::hero_expired ? hero_class == 6 : !hero_class,
              "hero notification payload");
        check(type == (cause == c6::UnitLoss::hero_expired ? 0xd1b78a2b : 0x3f11d594),
              "unit loss notification");
        losses.push_back(cause);
        log.push_back("notify " + std::to_string(id));
    }
    void SignalProperty(Id id, std::uint32_t key) override {
        check(key == 0xb16c65f9, "lifespan signal hash");
        log.push_back("life " + std::to_string(*units.at(id).lifespan));
        if (id == 4) units.at(id).lifespan = 2;
    }
    void UnitTakeMovementDamage(Id id, std::int32_t plot) override {
        check(plot == units.at(id).plot->index, "stale movement plot");
        log.push_back("move " + std::to_string(id));
        if (mark_movement) units.at(id).movement_plot = plot;
    }
    void EndHeroTurn(Id id) override { log.push_back("hero " + std::to_string(id)); }
    void ReportActivity(Id id, std::uint32_t value) override {
        check(units.at(id).movement.activity == value, "activity reported before assignment");
        log.push_back("awake " + std::to_string(id));
    }
    void Destroy(Id id) override { log.push_back("destroy " + std::to_string(id)); }
    void DamageChanged(const Health& unit, std::int32_t value, std::int32_t,
                       std::int32_t) override {
        log.push_back("damage " + std::to_string(unit.id) + " " + std::to_string(value));
    }
    bool HealOperationAtFront(const Health&) override { return false; }
    void ClearOperations(Health&) override { throw std::runtime_error("unexpected clear"); }
    void UnitHealed(const Health& unit, std::int32_t, std::int32_t) override {
        log.push_back("heal " + std::to_string(unit.id));
    }
    void Kill(Health& unit, bool delay, std::int32_t player) override {
        check(delay && player == -1, "expected unattributed delayed death");
        unit.delayed_death = true;
        log.push_back("kill " + std::to_string(unit.id));
    }
};

void test_end_unit() {
    using namespace c6;
    EndUnits e;
    auto& u = e.add(7);
    u.health.damage = 12;
    u.fallout_resistance = -21;
    u.water_resistance = 12;
    check(!u.IsDelayedDeath() && !u.IsAutomated() && u.GetWMDFalloutResistance() == -21 &&
          u.GetWaterDamageResistance() == 12, "unit end inputs");
    u.operations.automation = 0;
    u.health.delayed_death = true;
    check(u.IsAutomated() && u.IsDelayedDeath(), "automation and death flags");
    u.health.delayed_death = false;
    u.SetEligibleToHeal(false);
    u.Heal(e);
    check(!u.movement.eligible_to_heal && !u.health.eligible_to_heal && u.health.damage == 12,
          "ineligible unit healed");
    u.SetEligibleToHeal(true);
    u.Heal(e);
    e.roster.manager.SetActivityType(u, skip_turn::awake, e);
    e.roster.manager.SetActivityType(u, skip_turn::awake, e);
    check(u.GetActivityType() == 0x6b25012e && u.health.damage == 2 &&
          e.log == std::vector<std::string>{"damage 7 2", "heal 7", "awake 7"},
          "unit manager healing and change-only activity report");
}

void test_end_improvement_damage() {
    using namespace c6;
    EndUnits e;
    c6::test::ConstructionFixture f;
    auto& actor = e.add(7);
    actor.location = f.p->location;
    actor.movement.owner = actor.health.owner = 0;
    actor.healing.has_plot = true;
    e.land.index = f.p->index;
    f.plot.improvement = 0;
    f.cities.plots.at(f.p->index).improvement_owner = 1;
    f.game.lists.alive = {0, 1};
    f.processor.players[1].valid = f.processor.players[1].alive = true;
    f.builder.definitions.resize(1);
    f.builder.definitions[0].damage = 8;
    movement::Relations relations{2, {0}};
    improvement_entry::Rules entry{f.builder, relations, e};
    auto& manager = e.roster.manager;
    manager.entry = &entry;
    manager.UnitsDoEndTurn(4, e);
    check(actor.health.damage == 8 && !actor.movement.eligible_to_heal &&
          actor.movement_plot == -1 && e.log == std::vector<std::string>{"damage 7 8"},
          "standing improvement damage charges once and blocks healing");
    actor.SetEligibleToHeal(true);
    entry.UnitTakeMovementDamage(&actor, {0, 0});
    check(actor.movement_plot == f.p->index, "movement stores destination on the unit");
    manager.UnitsDoEndTurn(5, e);
    check(actor.health.damage == 16 && !actor.movement.eligible_to_heal && actor.movement_plot == -1 &&
          e.log.size() == 2, "already charged on entry, no repeat or healing");
}

void test_unit_environment() {
    using namespace c6;
    EndUnits e;
    auto& m = e.roster.manager;
    m.UnitsDoEndTurn(4, e);
    check(!e.water_reads, "empty unit manager read its water parameter");
    e.water = 10;
    UnitEndPlot sea{14, true, 1, 3};
    UnitEndPlot recent{16, true, 1, 4};
    auto& u = e.add(1);
    u.plot = &sea;
    u.fallout_resistance = 20; // 51/256 * 30 floors to 5
    u.water_resistance = 50;
    auto& v = e.add(2);
    v.plot = &recent;
    v.health.damage = 98;
    auto& w = e.add(3);
    w.plot = &sea;
    w.health.damage = 99;
    m.UnitsDoEndTurn(4, e);
    check(e.water_reads == 1 && u.health.damage == 30 && !u.movement.eligible_to_heal &&
          !v.movement.eligible_to_heal && v.health.delayed_death && w.health.delayed_death,
          "Q8 resistance, fallout age and water damage");
    check(e.reports == std::vector<std::uint32_t>{0x754cbd1b, 0x705fc8ec, 0x754cbd1b, 0x754cbd1b} &&
          e.losses == std::vector<UnitLoss>{UnitLoss::water, UnitLoss::fallout, UnitLoss::water} &&
          e.log.back() == "move 3", "damage ordering, repeated water check or early destruction");
    e.log.clear();
    e.roster.player.civilization_level = 0xd959ec24;
    m.UnitsDoEndTurn(5, e);
    check(e.log == std::vector<std::string>{"destroy 2", "destroy 3"} && u.health.damage == 30,
          "barbarian upkeep must only collect delayed deaths");

    EndUnits immune;
    immune.land.fallout_turns = 1;
    auto& safe = immune.add(7);
    safe.health.damage = 30;
    safe.fallout_resistance = 100;
    immune.roster.manager.UnitsDoEndTurn(2, immune);
    check(safe.health.damage == 30 && !safe.movement.eligible_to_heal,
          "zero damage must still prevent healing when the plot property is absent");
}

void test_bound_fallout() {
    using namespace c6;
    World w;
    Map map{8, 6, false, false};
    world::Fallout fallout{map};
    w.manager.fallout = &fallout;
    fallout.OnMapInitialized();
    fallout.SetFalloutDamageOverride(13);
    fallout.AddNuclearReactor(3, 0);
    fallout.AddFallout(41, 2);
    int age = -1;
    fallout.signal = [&](PlotCoord, int, bool) { age = fallout.GetReactorAge(3); };
    EndUnits e;
    auto& unit = e.add(3);
    auto& manager = e.roster.manager;
    manager.unit_end = &e;
    w.f.managers[0] = &manager;
    auto& state = w.f.state;
    state.players.fill({});
    state.players[0].valid = state.players[0].alive = true;
    e.land.fallout_turn = state.turn = 4;
    state.EndPlayerTurns(w.f);
    check(!unit.health.damage, "no exposure on the event turn");
    ++state.turn;
    w.manager.FalloutDoTurn();
    state.EndPlayerTurns(w.f);
    check(age == 0 && fallout.GetReactorAge(3) == 1 && unit.health.damage == 13,
          "plot update precedes reactor ageing and live unit damage");
    ++state.turn;
    e.land.fallout_turns = 2;
    w.manager.FalloutDoTurn();
    state.EndPlayerTurns(w.f);
    check(age == 1 && !fallout.HasFallout(41) && unit.health.damage == 13,
          "expired plot supersedes stale unit plot state");
}

void test_live_hero() {
    using namespace c6;
    test::ConstructionFixture f;
    city_transfer::World transfer{f.cities};
    heroes::Manager manager{transfer.pressure};
    manager.world = &transfer;
    auto& state = f.grants.State(0);
    auto& hero = *state.CreateAt(2);
    hero.health.owner = 0;
    hero.health.id = 2;
    hero.health.hero = true;
    hero.hero_class = 3;
    hero.hero_ranged_modifier = 5;
    hero.properties[0xb16c65f9].Set(4);
    hero.properties[0xa5429035].Set(2);
    auto& moves = state.movement.units.at(2);
    moves.ranged_combat = 7;
    EndUnits e;
    e.roster.manager.hero_manager = &manager;
    e.roster.unit_order = {2};
    auto& view = e.units.emplace(2, TurnUnit{moves, hero.health, hero.operations}).first->second;
    e.roster.manager.UnitsDoEndTurn(3, e);
    e.roster.manager.UnitsDoEndTurn(4, e);
    check(view.hero_class == 3 && hero.lifespan == 2 &&
          hero.properties.at(0xb16c65f9).AsInt() == 2 && hero.hero_ranged_modifier == 9 &&
          hero.health.combat_modifier == 4 && e.log == std::vector<std::string>{"life 3", "life 2"},
          "live hero lifespan and strength across turns");
    manager.enabled = true;
    auto& final_hero = *f.grants.State(4).CreateAt(6);
    final_hero.health.hero = true;
    final_hero.hero_class = 6;
    final_hero.properties[0xb16c65f9].Set(1);
    auto& final_move = f.grants.State(4).movement.units.at(6);
    auto& final_view = e.units.emplace(6,
        TurnUnit{final_move, final_hero.health, final_hero.operations}).first->second;
    final_view.location = {7, 9};
    e.roster.unit_order = {6};
    int expired = 0;
    f.game.GetSignals().hero_expired.Subscribe([&](auto* unit, int hero_class) {
        check(unit == &final_hero && hero_class == 6 && unit->lifespan == 0 &&
              !unit->health.delayed_death && e.losses.empty(), "expiry precedes delayed death");
        ++expired;
    });
    e.roster.manager.UnitsDoEndTurn(5, e);
    check(expired == 1 && final_hero.health.delayed_death, "live expiry signal");
}

void test_bound_hero() {
    using namespace c6;
    EndUnits e;
    auto& unit = e.add(1);
    unit.health.hero = true;
    unit.hero_strength_per_turn = 3;
    unit.hero_fortify = true;
    unit.movement.ranged_combat = 10;
    identity::Context no_cities;
    heroes::Manager manager{no_cities};
    manager.fortify_max = 4;
    e.roster.manager.hero_manager = &manager;
    e.roster.manager.UnitsDoEndTurn(3, e);
    check(unit.health.combat_modifier == 3 && unit.ranged_modifier == 3 &&
          unit.operations.fortify_turns == 4 && std::ranges::count(e.log, "hero 1") == 0,
          "hero unit uses bound dynamic properties and shared operations");
}

void test_unit_lifetime() {
    using namespace c6;
    EndUnits e;
    e.mark_movement = true;
    e.add(6).health.delayed_death = true;
    auto& hero = e.add(4);
    hero.health.hero = true;
    hero.hero_class = 6;
    hero.lifespan = 1;
    hero.plot = nullptr;
    auto& ordinary = e.add(7);
    ordinary.lifespan = 0;
    ordinary.movement_plot = 41;
    auto& moved = e.add(5);
    moved.lifespan = 2;
    moved.health.damage = 18;
    e.add(8).health.delayed_death = true;
    e.roster.manager.UnitsDoEndTurn(10, e);
    check(hero.lifespan == 2 && hero.health.delayed_death && ordinary.health.delayed_death &&
          moved.lifespan == 1 && !moved.movement.eligible_to_heal && moved.health.damage == 18 &&
          moved.movement_plot == -1 && hero.movement_plot == -1 && ordinary.movement_plot == -1,
          "expiry must use original lifespan and movement must reread property");
    check(e.reports == std::vector<std::uint32_t>{0x35c46e9e, 0x35c46e9e} &&
          e.losses == std::vector<UnitLoss>{UnitLoss::hero_expired, UnitLoss::expired} &&
          e.log == std::vector<std::string>{"life 0", "report 4", "notify 4", "kill 4", "hero 4",
              "report 7", "notify 7", "kill 7", "life 1", "move 5", "destroy 6", "destroy 8"},
          "lifespan signal, hero callback and deferred destruction order");
}

void test_unit_waking() {
    using namespace c6;
    EndUnits e;
    for (unsigned id = 0; id < 7; ++id) {
        auto& u = e.add(id);
        u.human = id == 0 || id >= 4;
        u.movement.activity = id < 3 ? skip_turn::hold : fortify::heal;
        u.operations.fortify_turns = id == 2 ? 0 : 1;
        if (id == 5) u.operations.automation = 0;
        u.health.damage = id == 6 ? 10 : 20;
    }
    e.roster.manager.UnitsDoEndTurn(10, e);
    for (unsigned id = 0; id < 7; ++id) {
        auto& u = e.units.at(id);
        const auto expected = id == 1 ? skip_turn::hold : id == 4 ? fortify::heal : skip_turn::awake;
        check(u.GetActivityType() == expected && u.health.damage == (id == 6 ? 0 : 10),
              "post-healing human, automated or fortified wake condition");
    }
}

void test_unit_automation() {
    using namespace c6;
    struct Bound final : Fixture, skip_turn::Effects {
        std::vector<unsigned> requests;
        bool accept = true, engine = false, pending_session = false;
        int engine_queries = 0;
        void ReportTurn(TurnReport report) override { reports.push_back(report); }
        bool ApproveTurnUnready(Id id, unsigned reason) override {
            check(id == 0 && state.GetPlayerProcessingAutomation() == -1, "approval after all unit operations");
            requests.push_back(reason);
            return accept;
        }
        bool EngineWantsUnready(Id) override { ++engine_queries; return engine; }
        bool HasOpenSession(Id, Id) override { return pending_session; }
        std::optional<bool> CanStartOperation(Id id, Id, Id) override {
            check(state.GetPlayerProcessingAutomation() == id, "automation owner during script");
            return false;
        }
        void Send(Id, movement::Id, skip_turn::Event) override {}
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(Id) override {}
    } f;
    auto& s = f.state;
    s.phase = 0;
    auto& p = s.players[0];
    p.SetNeedsTurnActivate(true);
    check(p.needs_activation, "pending activation");
    s.SetPlayerRevived(0, f);
    check(!p.needs_activation && p.automation_processed && p.turn_complete && f.trace.size() == 4,
          "revival completes and skips this round");
    Map map{6,4,false,false};
    movement::Unit unit;
    unit.base_moves = 2;
    unit.remaining_q8 = 512;
    unit.activity = skip_turn::awake;
    unit.formation = 1;
    movement::Formation formation;
    formation.members = {9};
    skip_turn::FormationState group{formation,{2,2}, {}};
    skip_turn::PathCache cache;
    skip_turn::Context ctx{0,9,0,-1,1,17,8,true,false,true,false,false,true,true,1,1};
    ctx.map = &map;
    ctx.adjacent_cost = [](const Map::Plot&) { return 1; };
    skip_turn::Operations ops;
    ops.location = group.location;
    ops.queue.emplace_back(skip_turn::Operation{17});
    skip_turn::Manager manager{unit, ops, &cache, ctx, f, &group};
    std::vector roster{&manager};
    f.automation[0] = &roster;
    s.DoAutomation(0, f);
    check(!ops.queue.empty() && !f.engine_queries, "revived player skips automation");
    p.automation_processed = false;
    s.phases[0].segment->tactical = false;
    s.DoAutomation(0, f);
    check(p.automation_processed && !ops.queue.empty() && !f.engine_queries, "phase disallows units");
    s.phases[0].segment->tactical = true;
    s.SetTurnActive(0, true, f);
    p.turn_complete = true;
    s.DeactivatePlayer(0, f);
    check(ops.queue.empty() && unit.NeedsAttention() && p.active && !p.turn_complete &&
          !p.automation_processed && !p.needs_activation_event && f.requests == std::vector{0x05006ddau},
          "rejected queued order requests attention and reopens the turn");
    f.accept = false;
    p.turn_complete = true;
    f.engine = true;
    f.pending_session = true;
    s.any_multiplayer = false;
    s.DeactivatePlayer(0, f);
    check(f.requests.back() == 0xfc731e25 && p.automation_processed && !p.active && p.turn_complete,
          "single player diplomacy has priority and denied automation stays complete");
    p.automation_processed = false;
    s.any_multiplayer = true;
    s.DoAutomation(0, f);
    check(f.requests.back() == 0xd60b7e54 && f.engine_queries == 3, "engine request in hotseat");
    p.automation_processed = false;
    s.network_multiplayer = true;
    s.DoAutomation(0, f);
    check(f.requests.size() == 3 && f.engine_queries == 3, "network gate and no prior orders");
    p.automation_processed = false;
    p.alive = false;
    ops.timer = 3;
    s.DoAutomation(0, f);
    check(p.automation_processed && ops.timer == 3, "dead player bypass");
}

void test_live_unit_orders() {
    using namespace c6;
    namespace ops = skip_turn;
    struct Host final : Fixture, ops::Effects, NotificationEffects {
        owner_tests::Fixture units;
        std::vector<unsigned> attempts, starts;
        unsigned veto = UINT32_MAX;
        int unready_count = 0, notices = 0;
        std::function<void()> on_add;
        void ReportTurn(TurnReport report) override { reports.push_back(report); }
        bool ApproveTurnUnready(Id owner, unsigned why) override {
            check(owner == 0 && why == 0x05006ddau && units.processor.GetPlayerProcessingAutomation() == -1,
                  "interrupted orders request unready after processing all units");
            ++unready_count;
            return true;
        }
        std::optional<bool> CanStartOperation(Id owner, Id unit, Id runtime) override {
            check(units.processor.GetPlayerProcessingAutomation() == owner && !runtime,
                  "admission during automation");
            attempts.push_back(unit);
            return static_cast<unsigned>(unit) != veto;
        }
        void Send(Id, unsigned unit, ops::Event event) override {
            if (event.type == ops::EventType::started) starts.push_back(unit);
        }
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(Id) override {}
        void Added(Id, const Notification& record) override {
            if (!record.promotion) return;
            check(record.added_turn == 9 && !record.automatic && record.promotion->units.size() == 1,
                  "first manual promotion attached after adding the unit");
            ++notices;
            on_add();
        }
        void Activated(Id, const Notification&, bool) override {}
        void Dismissed(Id, const Notification&) override {}
        void LocalBlockingChanged(Id, Id) override {}
    } host;
    auto& f = host.units;
    auto& turns = f.processor;
    turns.phase = 0;
    turns.turn = 9;
    auto& player = turns.players[0];
    player = human;
    city_transfer::World world{f.cities};
    city_transfer::Player owner{world, 0};
    city_transfer::Roster roster{owner};
    f.grants.experience = f.transfer.experience;
    NotificationManager notices;
    TurnNotifications pending{notices, host};
    const AutoDecision definitions[]{{DecisionType::PromoteUnit, 2, false, false, false},
                                     {DecisionType::CommandUnits, 3, false}};
    pending.update.configured_human = true;
    pending.update.automatic = definitions;
    host.notifications[0] = &pending;
    UnitStart live;
    live.Bind(roster, host);
    const unit_operations::Definitions operations({{ops::skip_hash}});
    unit_operations::Registry registry(operations);
    registry.Initialize();
    check(ops::SkipTurn::Register(registry), "register queued operation");
    struct Member {
        initialization::StartingUnit& unit;
        TurnUnit record;
        ops::Context context;
        ops::FormationState formation;
        ops::Manager manager;
        Member(Host& host, UnitStart& live, const unit_operations::Registry& registry, PlotCoord plot)
            : unit(*host.units.grants.InitUnit(0, owner_tests::warrior, plot)),
              record{host.units.moving(unit), unit.health, unit.operations},
              context{0,unit.id,0,-1,8,-1,-1,true,true,true,false,false,true,true,1,1},
              formation{live.roster->movement.formations.at(*record.movement.formation), plot, {}},
              manager{record.movement, unit.operations, &formation.formation.cache, context, host, &formation} {
            registry.Bind(context);
            context.map = &host.units.map;
            context.adjacent_cost = [](const Map::Plot&) { return 1; };
            unit.processed_turn = true;
            record.movement.activity = ops::awake;
            record.movement.remaining_q8 = 0;
            record.movement.attacks_remaining = 0;
            live.actors.emplace(unit.id, UnitStartActor{record, manager});
            host.units.xp(unit).ChangeExperience(15);
        }
    };
    Member first{host, live, registry, {0,4}}, second{host, live, registry, {2,4}};
    auto& a = first.unit;
    auto& b = second.unit;
    host.veto = b.id;
    unit_operations::Cache cache{registry, {}, {}, [&](Id owner, unsigned id) -> ops::Manager* {
        return owner == 0 && live.roster->units.contains(id) ? &live.Actor(id).operations : nullptr;
    }};
    messages::Manager messages;
    messages.Initialize();
    messages.BindUnitOperations(cache, [](Id id) { return id == 0; });
    const auto enqueue = [&](const Member& target) {
        const auto request = ops::SkipTurn::MakeRequest(target.context);
        const ops::UnitOperation message{0, target.unit.id, request, ops::InsertMode::append};
        std::ostringstream packet;
        message_stream::PutInBuffer(packet, unit_operations::Codec{registry}, message);
        messages.QueueMessage(0, packet.str());
    };
    enqueue(second);
    enqueue(first);
    check(a.operations.queue.empty() && b.operations.queue.empty(), "wire messages deferred");
    messages.ProcessMessages();
    check(a.operations.queue.size() == 1 && b.operations.queue.size() == 1 && host.attempts.empty(),
          "external append preserves orders until automation");
    a.operations.timer = b.operations.timer = 7;
    host.on_add = [&] {
        check(a.processed_turn && !a.operations.timer && b.operations.timer == 7 &&
              first.record.movement.remaining_q8 == 512 && first.record.movement.attacks_remaining == 1 &&
              !f.xp(a).notify_needed && f.xp(b).notify_needed, "promotion during first actor visit");
        (void)f.gameplay.Get(10);
    };
    player.first_activation = true;
    turns.SetTurnActive(0, true, host);
    f.unchanged_rng();
    turns.DoTurnActivate(0, host);
    const auto type = static_cast<unsigned>(DecisionType::PromoteUnit);
    auto* promotion = notices.FindType(type, 0);
    check(promotion && promotion->promotion->units == std::vector<NotificationTarget>{{0,1,a.id},{0,1,b.id}} &&
          !a.processed_turn && !b.processed_turn && !b.operations.timer && !f.xp(b).notify_needed &&
          !live.actors.at(a.id).can_promote && f.xp(a).can_promote && host.notices == 1 &&
          f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u && !f.map_rng.calls,
          "live experience grouped once with the subscriber's only RNG draw");
    turns.UpdateEndTurnBlockingState(0, host);
    check(!player.blocking_state && host.attempts.empty(), "queued units excluded from command count");
    player.turn_complete = true;
    turns.DeactivatePlayer(0, host);
    check(host.attempts == std::vector{a.id, b.id} && host.starts == std::vector{a.id} &&
          a.operations.queue.empty() && b.operations.queue.empty() && first.record.movement.activity == ops::hold &&
          second.record.movement.NeedsAttention() && player.active && !player.turn_complete &&
          !player.needs_activation_event && host.unready_count == 1, "slot order, script veto and reactivation");
    turns.UpdateEndTurnBlockingState(0, host);
    check(player.blocking_state == 0x0169297f && host.notices == 1 && f.gameplay.calls == 1 &&
          f.gameplay.seed == 2588401304u && !f.map_rng.calls, "only interrupted unit blocks completion");

    unit_commands::Manager commands;
    commands.Initialize();
    ops::MoveServices moves{roster.grants.movement, roster};
    second.manager.moves = &moves;
    unit_commands::Promotions award{f.xp(b), f, 50, live.find_promotion};
    unit_commands::Actor recipient{second.manager, b, &award, &turns};
    unit_commands::Cache command_cache{commands, [&](Id owner, unsigned id) {
        return owner == 0 && id == b.id ? &recipient : nullptr;
    }, {}, {}, {}};
    const std::array<unsigned, 1> promotions{initialization::MakeHash("PROMOTION_BATTLECRY")};
    unit_commands::Codec codec{commands, promotions};
    messages.BindUnitCommands(codec, command_cache);
    unit_commands::Request choice;
    check(unit_commands::Promote::MakeRequests(commands, 0, choice), "external promotion request");
    unit_commands::UnitCommand order;
    order.Init(0, b.id, choice);
    messages.QueueMessage(0, messages::Encode(order, codec));
    messages.QueueMessage(0, messages::Encode(order, codec));
    check(!f.xp(b).HasPromotion(0) && promotion->promotion->units.size() == 2,
          "selection deferred until message delivery");
    messages.ProcessMessages();
    check(f.xp(b).HasPromotion(0) && f.xp(b).GetLevel() == 2 && !f.xp(b).can_promote &&
          !second.record.movement.CanMove() && f.xp(a).can_promote &&
          promotion->promotion->units == std::vector<NotificationTarget>{{0,1,a.id}} &&
          f.gameplay.calls == 1 && f.gameplay.seed == 2588401304u && !f.map_rng.calls,
          "selected unit removed from live group, duplicate rejected without RNG");
    turns.UpdateEndTurnBlockingState(0, host);
    check(!player.blocking_state, "promotion expenditure clears live command blocker");

    notices.players[0].records.clear();
    pending.update.game_uninitializing = true;
    f.xp(a).notify_needed = true;
    live.CheckPromoteNotification(a.id);
    check(!f.xp(a).notify_needed && !notices.FindType(type, 0), "teardown rejects creation after flag clear");
    pending.update.game_uninitializing = false;
    pending.update.configured_human = false;
    f.xp(a).notify_needed = true;
    live.CheckPromoteNotification(a.id);
    check(!f.xp(a).notify_needed && !notices.FindType(type, 0) && f.gameplay.calls == 1,
          "configured owner rejects send without a subscriber draw");
    pending.update.configured_human = true;
    f.config.slots[0].status = 1;
    f.xp(a).notify_needed = true;
    live.CheckPromoteNotification(a.id);
    check(!f.xp(a).notify_needed && !notices.FindType(type, 0) && f.gameplay.calls == 1,
          "live control change clears the request without creating a notification");
}

void test_unit_and_trade_upkeep() {
    using namespace c6;
    struct OperationsHost final : skip_turn::Effects {
        std::optional<bool> CanStartOperation(Id, Id, Id) override { return {}; }
        void Send(Id, movement::Id, skip_turn::Event) override {}
        void ProcessPending() override {}
        void UpdateEndTurnBlockingState(Id) override {}
    } signals;
    const Map map{6, 4, false, false};
    trade::Manager trade{map};
    trade.temporary.resize(2);
    World world;
    world.manager.trade = &trade;
    world.manager.DoBeginTurn(13);
    check(trade.turn == 13 && trade.temporary.empty() &&
          std::ranges::count(world.f.trace, "trade signal") == 1, "world clears the trade preview cache");

    EndUnits roster;
    auto& host = roster.roster;
    host.player.civilization_level = 0x253718b0;
    auto& unit = roster.add(3);
    unit.movement.type = unit.type;
    unit.movement.base_moves = 2;
    unit.operations.timer = 8;
    unit.human = true;
    host.processed[3] = true;
    skip_turn::Context context{};
    skip_turn::Manager operations{unit.movement, unit.operations, nullptr, context, signals};
    UnitStart start;
    start.actors.emplace(3, UnitStartActor{unit, operations, true, true});
    host.manager.unit_start = &start;
    PromoteUnit notice;
    start.find_promotion = [](Id) -> PromoteUnit* { return nullptr; };
    start.create_promotion = [&](Id) { return &notice; };
    start.send_promotion = [&](Id id, auto& record) {
        check(id == 4 && record.GetTarget().id == 3 && unit.operations.timer == 0 &&
              unit.movement.remaining_q8 == 512 && host.processed.at(3),
              "promotion follows restoration and operation checks before clearing processed");
        host.visits.emplace_back("promotion");
    };

    research::GameTechs science;
    research::PlayerTechs techs{science};
    civics::GameCulture civic_rules;
    civics::PlayerCulture culture{civic_rules};
    influence::PlayerInfluence influence;
    Treasury treasury{4};
    PlayerResources stock{Economic{100}, {ResourceConsumption{true, 0, 0, 100}}};
    stock.Stock()[0].amounts[0] = 1;
    PlayerUpkeep upkeep{science, techs, treasury, civic_rules, culture, influence, stock};
    host.manager.upkeep = &upkeep;
    upkeep.turn = 13;
    ResourceClimate climate;
    climate.definitions[0] = {4, 3};
    climate.ConsumeResource(4, 0, 2, 3, true);
    UnitActivation maintenance{4, climate};
    maintenance.units.emplace(3, UnitMaintenance{unit});
    maintenance.definitions[unit.type] = {0, 2};
    upkeep.unit_activation = &maintenance;
    upkeep.resource_effects.advisor_negative_rate = [&](Id owner, Id resource) {
        check(owner == 4 && resource == 0 && stock.Stock()[0].amounts[0] == 0,
              "advisor sees unit fuel demand after the partial payment");
        host.visits.emplace_back("resource");
    };
    upkeep.trade.emplace(trade, 4);
    trade.players[4].capacity = 1;
    trade.effects.available_capacity = [&](Id owner) {
        check(owner == 4 && unit.operations.timer == 8 && unit.health.fuel_reduction != 0 &&
              host.visits == std::vector<std::string>{"resource"},
              "capacity check between resource notification and unit start");
        host.visits.emplace_back("capacity");
    };
    host.manager.DoTurnActivate(true);
    check(maintenance.GetResourceDemandPerTurn(0) == 2 && stock.Stock()[0].amounts[0] == 0 &&
          climate.consumed[0].turn_amount_q8 == 256 && climate.consumed[0].amount_q8 == 768,
          "reset turn consumption before charging available fuel");
    check(!host.processed.at(3) && host.visits.at(1) == "capacity" &&
          std::ranges::count(host.visits, "promotion") == 1 && trade.players[4].last_capacity == 1,
          "bound trade and unit activation");
    host.manager.DoTurnActivate(false);
    check(climate.consumed[0].turn_amount_q8 == 256 &&
          std::ranges::count(host.visits, "capacity") == 1, "reactivation skips upkeep");
}

void test_ai_scheduler() {
    using namespace c6;
    struct Bound final : Fixture {
        void ReportTurn(TurnReport report) override { reports.push_back(report); }
    } f;
    World world;
    f.world = &world.manager;
    Activation host;
    host.player.civilization_level = 0xd959ec24;
    AIControl ai;
    host.manager.ai_control = &ai;
    f.managers[63] = &host.manager;
    auto& s = f.state;
    auto& p = s.players[63];
    ai.begin_signal = [](int) { return true; };
    host.manager.DoBeginTurn();
    check(s.GetPlayersToProcess(f) == std::vector{63}, "select live inactive AI");
    int inactive = 0;
    ai.off_turn_signal = [&] { ++inactive; return false; };
    s.UpdatePlayer(63, f);
    check(s.GetPlayersToProcess(f).empty() && inactive == 1 && p.turn_updates == 0 &&
          host.steps.empty(), "inactive processing consumes the flag without a player update");
    p.active = p.needs_activation_event = p.first_activation = true;
    FreeCitiesManager cities;
    std::vector<int> priorities;
    ai.listeners = {AIControl::Listener{[&](int priority, bool first, Random& stream) {
        check(first && ai.GetPlayer() == 63 && !ai.human && &stream == &world.manager.gameplay &&
              host.steps.back() == ActivationStep::update_influence_map, "AI binding and order");
        priorities.push_back(priority);
        if (priority == 4) stream.Get(7);
    }}, &cities};
    check(s.GetPlayersToDeactivate(f).empty(), "unfinished active AI");
    s.UpdatePlayer(63, f);
    check(priorities == std::vector{4,3,2,1,0} && ai.IsDoneTurn() && !host.ai_activations &&
          p.ai_updates == 1 && world.manager.gameplay.calls == 1 &&
          s.GetPlayersToDeactivate(f) == std::vector{63} && !f.npc_done,
          "bound activation and completion use world RNG and controller state");
    f.TurnComplete(0.0025);
    ai.elapsed_seconds = [] { return 0.01775; };
    host.manager.DoTurnDeactivate(p);
    check(f.GetAccumulatedTurnTime() == 19 && f.ai_turns == 2, "truncate each AI timer reading");
    f.ResetAccumulatedTurnTime();
    check(!f.GetAccumulatedTurnTime() && f.ai_turns == 2, "count survives time reset");
}

struct EraHost : c6::initialization::Effects, c6::influence::EnvoyEffects {
    Id received = 0;
    std::vector<Id> eras;
    void Run(c6::initialization::Step step, Id player, Id arg) override {
        if (step == c6::initialization::Step::player_era_signal && !player) eras.push_back(arg);
    }
    bool AIActive() const override { return false; }
    unsigned ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return -1; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const c6::initialization::RandomAgenda&, Id) override {}
    c6::initialization::Script ResolveScriptPath() override { return c6::initialization::Script::missing; }
    bool GenerateRandomMap() override { return false; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(c6::initialization::Error, unsigned) override {}
    Id GetSuzerain(Id) const override { return -1; }
    Id GetTokensReceived(Id, Id) const override { return received; }
    Id GetVirtualTokensReceived(Id, Id) const override { return 0; }
    Id GetCurrentGovernment(Id) const override { return -1; }
    bool HasAnyRoute(Id, Id) const override { return false; }
    Id GetReligionInMajorityOfCities(Id) const override { return -1; }
    void ChangeTokensReceived(Id to, Id from, Id delta) override {
        check(to == 1 && from == 0, "quest envoy recipient");
        received += delta;
    }
    void LogTokenGiven(Id, Id, bool) override {}
};

void test_era_quest_trade() {
    using namespace c6;
    World w;
    auto& m = w.manager;
    EraHost effects;
    initialization::Configuration config;
    config.start_era = 0x3000;
    config.eras = {{0x3000, 0}, {0x4000, 1}};
    config.start_eras = {{0x3000, -4000}};
    config.turn_from_date = [](auto...) { return 1; };
    initialization::Initializer game{config, w.f.state, m.gameplay, w.f.game.map, effects};
    game.lists.majors = {0};
    great_people::GreatPeople people;
    people.eras = {{0,0}, {1,0}};
    research::GameTechs science;
    civics::GameCulture culture;
    score::Eras scores;
    eras::GameEras ages{game, people, science, culture, scores};
    ages.durations = {{2,2}, {2,2}};
    ages.rules.countdown = 1;
    ages.Reset();
    m.game_eras = &ages;
    m.congress.enabled = true;
    m.congress.initial_era = 1;
    m.congress.turns_between_sessions = 1;
    m.congress.segments = {{{world::Congress::regular, 1}}, {false, true}};
    m.DoBeginTurn(1);
    check(m.congress.era == 0 && m.congress.segments.disabled[1] &&
          std::ranges::find(w.f.trace, "eras") == w.f.trace.end(), "initial era before Congress");
    scores.ChangeEraScore(0, 35, 0);
    influence::PlayerInfluence influence;
    influence::Player major{0, true, influence::CivilizationLevel{true, false}};
    influence::Player minor{1, true, influence::CivilizationLevel{false, true}};
    quests::Manager missions{m.quests, m.gameplay, effects};
    m.quest_manager = &missions;
    missions.players[0].quests.Initialize(major, true);
    missions.players[1].quests.Initialize(minor, true);
    missions.players[0].influence = &influence;
    missions.players[0].met.set(1);
    missions.players[1].met.set(0);
    missions.ever_alive = {1, 0};
    missions.Initialize({quests::Kind::trade_route});
    ages.effects.era_changed = [&](Id previous, Id next) {
        check(previous == 0 && next == 1 && missions.era_signal == quests::EraSignal::game &&
              ages.HasGoldenAge(0), "ages calculated before quest signal");
        missions.OnGameEraChanged(previous, next);
    };
    m.DoBeginTurn(2);
    check(ages.countdown == 0 && m.quests.current.empty(), "countdown should postpone quests");
    m.DoBeginTurn(3);
    check(m.congress.era == 1 && !m.congress.segments.disabled[1] &&
          culture.current_era == 1 && science.current_era == 1 && m.gameplay.calls == 1 &&
          m.quests.current.size() == 1 && m.quests.current[0].started == 3,
          "single era change shares gameplay stream and opens Congress");
    Map map{8, 6, false, false};
    trade::Manager routes{map};
    m.trade = &routes;
    routes.turn = 3;
    trade::CityID from{0,1}, to{1,2};
    routes.cities = {{from,0}, {to,2}};
    routes.players[0].capacity = 1;
    routes.players[0].met.insert(1);
    routes.players[0].revealed = {0,2};
    routes.players[1].met.insert(0);
    routes.effects.has_new_path = [](auto,auto) { return true; };
    routes.effects.find_path = [](auto,auto) { return trade::Path{0,1,2}; };
    routes.effects.started = [&](const trade::Route& r) {
        missions.OnTradeRouteStarted(r.origin.owner, r.destination.owner);
    };
    trade::Unit trader{{0,7},0};
    check(!routes.StartRoute(trader, from, to, 4) && effects.received == 0 &&
          routes.StartRoute(trader, from, to, -1) && effects.received == 1 &&
          m.quests.current[0].completed == 3 && m.quests.completed.empty(),
          "accepted trade route grants a free envoy before quest archival");
    m.DoBeginTurn(4);
    check(m.quests.current.empty() && m.quests.completed.size() == 1 &&
          missions.turn == 4 && routes.turn == 4 && m.gameplay.calls == 1,
          "next world turn archives the quest without another draw");
}

void test_power_upkeep() {
    using namespace c6;
    research::GameTechs science;
    research::PlayerTechs techs{science};
    civics::GameCulture civic_rules;
    civics::PlayerCulture culture{civic_rules};
    Treasury treasury{0};
    influence::PlayerInfluence influence;
    PlayerResources stock{Economic{100}, {ResourceConsumption{true, 0, 2, 50}}};
    PlayerUpkeep upkeep{science, techs, treasury, civic_rules, culture, influence, stock};
    ResourceClimate climate;
    climate.definitions[0] = {4, 3};
    CityPower city{.required_q8=256, .required_from_modifiers_q8=256};
    CityBuildings buildings{{{0}}};
    CityBuildQueue queue;
    PowerRules rules;
    PowerCity cities[]{{{0, 7}, 0, city, {buildings, queue, rules}}};
    PowerPlant plants[]{{0, 0, 0}};
    Map map{6, 4, false, false};
    PowerNetwork power{0, climate, cities, plants, &map};
    RegionalDistrict district;
    power.district = [&](int) { return &district; };
    upkeep.power = &power;
    BuildingResourceCost cost{0, 1, true};
    upkeep.building_costs = {&cost, 1};
    stock.Stock()[0].amounts[0] = 2;
    Activation host;
    host.manager.upkeep = &upkeep;
    host.manager.DoTurnActivate(true);
    check(city.GetTemporaryPower() == 256 && stock.GetPowerResourceDemandPerTurn(0) == 256 &&
          !stock.GetResourceAmount(0, ResourceOwnership::Owned) && climate.consumed.size() == 1 &&
          climate.consumed.front().amount_q8 == 512, "maintenance and power share stock and emissions");
}

void test_managed_upkeep() {
    using namespace c6;
    using Kind = ResourceOwnership;
    struct Host final : Activation {
        BuildingResourceCost building{0, 1, false};
        void Run(Step step) override {
            Activation::Run(step);
            auto& u = *manager.upkeep;
            check(step != Step::stats, "bound statistics called externally");
            check(step != Step::espionage, "bound spies called externally");
            check(step != Step::quests, "bound quests called externally");
            check(step != Step::deals, "bound deal manager also called externally");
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
    CityGold gold[]{{.yield_q8 = 768}};
    influence::PlayerInfluence influence;
    influence.base_points_per_turn_q8 = 256;
    PlayerResources resources{Economic{100}, {ResourceConsumption{true, 0, 2, 50}}};
    const ResourcePlot mine[]{{.visible_resource = 0, .compatible_improvement = true}};
    const ResourceCity cities[]{{mine}};
    PlayerUpkeep upkeep{science, techs, treasury, civics, culture, influence, resources};
    techs.SetScienceRateChange(256);
    upkeep.gold.cities = gold;
    Treasury partner{1};
    TreasuryInputs partner_gold;
    PlayerResources partner_stock{Economic{100}, {}};
    deals::Context context;
    context.players.emplace(0, deals::Player{treasury, upkeep.gold, resources});
    context.players.emplace(1, deals::Player{partner, partner_gold, partner_stock});
    deals::Manager manager{context};
    auto deal = manager.CreateDeal(0, 1);
    deal->id = 17;
    deal->Append<deals::Gold>(0, 1, 1, 1);
    deal->Enact();
    manager.AddDeal(std::move(deal));
    context.turn = 1;
    context.report_expired = [&](int from, int to, unsigned id) {
        check(from == 0 && to == 1 && id == 17 && techs.progress_q8[0] == 300 &&
              treasury.GetGoldBalance() == 512, "tax must include the final payment before expiry");
        check(culture.progress_q8[0] == 0, "culture preceded deals");
        upkeep.culture_turn.yield.tokens_q8 = 19;
    };
    quests::PlayerQuests quests;
    upkeep.quests = &quests;
    upkeep.deals.emplace(manager, 0);
    const int city_culture[] = {256};
    upkeep.turn = -1;
    upkeep.culture_turn.yield.cities_q8 = city_culture;
    std::vector<civics::Report> culture_reports;
    upkeep.culture_turn.report = [&](auto report, int) { culture_reports.push_back(report); };
    upkeep.influence_context.owner = {0, true, influence::CivilizationLevel{true, false}};
    upkeep.influence_context.cities = 1;
    upkeep.resource_cities = cities;
    upkeep.building_costs = {&host.building, 1};
    host.manager.upkeep = &upkeep;
    host.city_order = {5};
    host.cities = {{5, {0, -1}}};

    struct Bound final : Fixture {
        void ReportTurn(TurnReport report) override { reports.push_back(report); }
    } f;
    f.state.turn = 17;
    EraHost era_effects;
    initialization::Configuration config;
    config.eras = {{0x3000, 0}, {0x4000, 1}};
    initialization::Initializer game{config, f.state, f.game.gameplay, f.game.map, era_effects};
    great_people::GreatPeople people;
    people.eras = {{0,0}, {1,0}};
    score::Eras scores;
    eras::GameEras ages{game, people, science, civics, scores};
    ages.Reset();
    ages.players[0].techs = &techs;
    ages.players[0].culture = &culture;
    ages.SetCurrentEra(1, 17);
    ages.SetGoldenAge(0, true);
    eras::PlayerEras era{ages, 0};
    host.manager.player_eras = &era;
    diplomacy::Manager sessions;
    f.diplomacy = &sessions;
    diplomacy::PlayerDiplomacy relations{.player = 0, .manager = &sessions, .alive_majors = {0, 1}};
    diplomacy::WarContext wars{context};
    sessions.wars = &wars;
    relations.promises[1][123].turn = 10;
    relations.AddIncursionData(1, 123, -34);
    wars.promise_kept = [&](int owner, int other, unsigned type) {
        check(owner == 0 && other == 1 && type == 123 && techs.overflow_q8 == 44 &&
              relations.GetIncursionsSince(1, 123, -35) == 1, "turn-start promise before research and expiry");
    };
    relations.denounced_turn[1] = 6;
    relations.denounce_limit = 10;
    relations.at_war[1] = relations.met[1] = true;
    relations.decay_war = 2;
    relations.weariness[1] = 7;
    upkeep.diplomacy = &relations;
    congress::Player delegate{};
    delegate.id = 0;
    delegate.victory_points_q8 = 767;
    upkeep.congress = &delegate;
    delegate.favor = 5;
    stats::Stats statistics{treasury, delegate};
    statistics.ChangeScienceVictoryPointsPerTurn(128);
    upkeep.stats = &statistics;
    PlayerEspionage spies{.owner = 0};
    spies.sources = {{{1,2},17}, {{1,3},18}};
    std::vector<unsigned> notices;
    spies.notify = [&](Id id, const Notification& event) {
        check(!id && delegate.reported_points == 2 && spies.sources.size() == 1 &&
              resources.GetResourceAmount(0, Kind::Owned) == 0, "spy checks between Congress and resource extraction");
        notices.push_back(event.type);
    };
    upkeep.espionage = &spies;
    f.managers[0] = &host.manager;
    f.state.Update(f);
    check(!f.state.players[0].simultaneous && f.state.players[1].simultaneous &&
          relations.IsAtWarWithHumans(std::array{0, 1}, sessions) &&
          !relations.IsAtWarWithHumans(std::array{0, 62}, sessions),
          "human war affects the dynamic eligibility flag");
    check(techs.overflow_q8 == 44 && treasury.GetGoldBalance() == 0,
          "first scheduler yield ran player upkeep");
    f.state.Update(f);
    f.state.Update(f);
    check(!relations.IsPromiseMade(1, 123) && relations.blackboard.kept_promises[1] == 1 &&
          relations.GetIncursionsSince(1, 123, -35) == 0, "first activation processes promises");
    relations.promises[1][123].turn = 10;
    host.manager.DoTurnActivate(false);
    check(relations.IsPromiseMade(1, 123), "repeat activation skips turn-start promise processing");
    check(era_effects.eras == std::vector{0} && era.GetEra() == 0 && era.GetGameEra() == 1 &&
          upkeep.culture_turn.era_start_turn == 17 && upkeep.culture_turn.golden,
          "culture receives live age and activation records personal and game era separately");
    check(statistics.GetNewFavor() == 5 && statistics.GetScienceVictoryPoints() == 128,
          "first activation updates statistics once");
    check(spies.sources.front().city.id == 3 &&
          notices == std::vector{spies.escape_route, spies.dragnet_priority}, "spy source expiry and notices once");
    check(delegate.reported_points == 2, "Congress reports whole victory points during activation");
    check(!relations.HasDenounced(1) && relations.GetWarWearinessFrom(1) == 5,
          "denouncement expires and war weariness falls once");
    check(upkeep.turn == 17 && techs.progress_q8[0] == 300 && techs.overflow_q8 == 0 &&
          treasury.GetGoldBalance() == 512 && culture.progress_q8[0] == 275 &&
          influence.points_earned_q8 == 256 &&
          resources.GetResourceAccumulationPerTurn(0) == 256 &&
          resources.GetResourceAmount(0, Kind::Owned) == 1,
          "first activation should run each manager exactly once");
    check(culture.completed_this_turn && culture_reports.size() >= 2 &&
          culture_reports[culture_reports.size()-2] == civics::Report::choose_civic &&
          culture_reports.back() == civics::Report::culture_turn,
          "activation applies the new golden age and delivers civic reports");
    check(!manager.PlayersHaveDeal(0, 1) && upkeep.gold.deal_items.empty() &&
          partner_gold.deal_items.empty(), "expired payments must leave both ledgers");
    check(host.random.calls == 0 && host.visits == std::vector<std::string>{"end"},
          "managed steps should not replay their external callbacks");

    EndCities city_end;
    EndUnits units;
    units.owner = &host;
    auto& unit = units.add(5);
    unit.health.damage = 30;
    unit.movement.activity = skip_turn::hold;
    host.manager.unit_end = &units;
    host.manager.city_end = &city_end;
    host.cities.at(5).just_conquered_from = 7;
    host.cities.at(5).owner = 4;
    city_end.orders[5] = {2};
    city_end.add(2, 19);
    culture.completed_this_turn = true;
    culture.completed_civic = 0;
    resources.ChangeResourceAmount(0, Kind::Owned, 59);
    upkeep.resource_effects.amount_changed = [&](Id, Kind kind, Id amount) {
        check(kind == Kind::Owned && amount == -10 &&
              city_end.log == std::vector<std::string>{"command 5"},
              "resource cap must follow city commands");
    };
    host.steps.clear();
    host.manager.DoTurnDeactivate(human);
    check(resources.GetResourceAmount(0, Kind::Owned) == 50 && culture.completed_this_turn &&
          unit.health.damage == 30, "upkeep ran at the wrong boundary");
    host.manager.DoEndTurn(1);
    check(host.steps == std::vector<ActivationStep>{ActivationStep::deactivate_ai_control} &&
          unit.health.damage == 20 && unit.movement.activity == skip_turn::awake &&
          city_end.damage[2] == 4 && !culture.completed_this_turn &&
          culture.completed_civic == 0, "bound unit, city and culture end path");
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

void test_player_processor_stream() {
    Processor source;
    source.players[63].needs_activation_event = true;
    source.players[4].first_activation = true;
    source.players[9].needs_activation = true;
    source.players[19].automation_processed = true;
    source.players[25].turn_complete = true;
    source.players[1].game_turn_complete = true;
    source.players[63].phase_updates = 0xabcdef12;
    source.players[0].turn_updates = 42;
    source.players[60].ai_updates = UINT32_MAX;
    source.human_first_activated = true;
    source.active_count = 2;
    std::ostringstream out;
    source.WritePlayerProcessor(out);
    std::string bytes(1161, '\0');
    bytes[0] = 2;
    bytes[4 + 63] = bytes[68 + 4] = bytes[132 + 9] = 1;
    bytes[196 + 19] = bytes[260 + 25] = bytes[324 + 1] = 1;
    bytes.replace(388 + 63 * 4, 4, "\x12\xef\xcd\xab");
    bytes[644] = 42;
    bytes.replace(900 + 60 * 4, 4, "\xff\xff\xff\xff");
    bytes[1156] = 2;
    bytes[1160] = 1;
    check(out.str() == bytes, "player version, column order, widths and unallocated slots");

    Processor loaded;
    loaded.players[5] = human;
    loaded.players[5].active = true;
    loaded.players[5].simultaneous = true;
    loaded.players[5].blocking_state = 4;
    loaded.processing_automation = 17;
    source.players[5] = loaded.players[5];
    source.processing_automation = 17;
    std::istringstream current(bytes + "!");
    loaded.ReadPlayerProcessor(current);
    check(current.get() == '!' && source == loaded, "player load changed unsaved instance fields");
    bytes[0] = 1;
    bytes.erase(324, 64);
    std::istringstream old(bytes + "!");
    loaded.players[1].game_turn_complete = false;
    loaded.players[7].game_turn_complete = true;
    loaded.players[0].turn_updates = 0;
    loaded.ReadPlayerProcessor(old);
    check(old.get() == '!' && loaded.players[0].turn_updates == 42 &&
          !loaded.players[1].game_turn_complete && loaded.players[7].game_turn_complete,
          "v1 preserves existing game completion and reads counters immediately");
}

void test_segment_stream() {
    using world::TurnSegments;
    constexpr std::uint32_t a = 0xff443322, b = 0x01020304, c = 0x22334455;
    TurnSegments saved{{{a, 0}, {b, 1}}, {true, false}};
    check(saved.HashToIndex(b) == 1 && saved.HashToIndex(c) == -1 &&
          saved.IndexToHash(0) == a && saved.IndexToHash(b) == b &&
          saved.IndexToHash(c) == UINT32_MAX, "segment index, hash and unknown conversions");
    const std::string first("\x22\x33\x44\xff"), second("\x04\x03\x02\x01");
    std::ostringstream hashes;
    saved.WriteIndexToHash(hashes, 0);
    check(&saved.WriteSegment(hashes, 1) == &hashes && hashes.str() == first + second,
          "index serialization resolves through the turn segment catalog");
    TurnSegments loaded{{{c, 0}, {a, 1}}, {true, false}};
    std::istringstream ids(hashes.str());
    std::uint32_t id = 42;
    check(&loaded.ReadSegment(ids, id) == &ids && id == 1, "segment maps to the new index");
    loaded.ReadSegment(ids, id);
    check(id == UINT32_MAX, "unknown last segment becomes the invalid index");

    const std::string pairs = std::string("\2\0\0\0", 4) + first + '\1' + second + '\0';
    std::ostringstream array;
    check(saved.WriteIndexHashArray(array) && array.str() == pairs,
          "disabled flags use index order and explicit one-byte values");
    std::ostringstream list;
    check(&saved.Write(list) == &list && list.str() == pairs, "index list framing");
    std::istringstream raw(pairs + '!');
    check(loaded.ReadIndexHashArray(raw) && loaded.disabled == std::vector<bool>{true, true} &&
          raw.get() == '!', "array overlay consumes removed hashes and writes to new indices");
    std::istringstream input(pairs + '!');
    check(&loaded.Read(input) == &input && loaded.disabled == std::vector<bool>{false, true} &&
          input.get() == '!', "index list resets missing flags before loading");
    std::istringstream repeated(std::string("\2\0\0\0", 4) + first + '\1' + first + '\0');
    saved.Read(repeated);
    check(saved.disabled == std::vector<bool>{false, false}, "last duplicate wins at index zero");
    std::istringstream empty(std::string(4, '\0') + '!');
    loaded.Read(empty);
    check(loaded.disabled == std::vector<bool>{false, false} && empty.get() == '!',
          "empty list still resets the full catalog");
}

void test_phase_processor_stream() {
    using namespace c6;
    constexpr auto a = TurnSegment::single_player, b = world::Congress::regular;
    Processor saved;
    saved.phase = 1;
    saved.phase_time_limit = -2;
    saved.last_valid_phase = a;
    saved.segments = {{{a, 0}, {b, 1}}, {false, false}};
    World live;
    live.manager.congress.segments = {{{b, 1}}, {false, true}};
    std::ostringstream out;
    saved.WritePhaseProcessor(out, &live.manager);
    const std::string bytes("\3\0\0\0\1\0\0\0\xfe\xff\xff\xff\2\0\0\0"
                            "\x7b\x65\x80\xf9\0\x7b\x66\x2a\xb5\1\x7b\x65\x80\xf9", 30);
    check(out.str() == bytes && !saved.segments.disabled[1], "phase v3 writes live flags and last hash");
    initialization::Configuration config;
    config.game_mode = 0xe75806e8;
    config.network_phase_type = 42;
    TurnPhase later{TurnPhase::simultaneous, b, TurnSegment{b}, 42, 9};
    TurnPhase earlier{TurnPhase::dynamic, a, TurnSegment{a}, 42, -1};
    config.phase_definitions = std::vector<TurnPhase>{later, {}, earlier};
    Processor loaded;
    loaded.segments = {{{a, 1}, {b, 0}}, {}};
    live.manager.congress.segments.disabled[1] = false;
    std::istringstream current(bytes + '!');
    loaded.ReadPhaseProcessor(current, config, &live.manager);
    check(current.get() == '!' && loaded.phase == 1 && loaded.phase_time_limit == -2 &&
          loaded.GetPhaseTurnMode() == TurnPhase::simultaneous &&
          loaded.phases == std::vector<TurnPhase>{earlier, later} && loaded.last_valid_phase == 1 &&
          loaded.segments.disabled == std::vector<bool>{true, false} &&
          live.manager.congress.segments.disabled[1], "reload resolves the new catalog and live flags");
    std::ostringstream remapped;
    loaded.WritePhaseProcessor(remapped);
    check(remapped.str().substr(26) == bytes.substr(26), "loaded last index still writes the same hash");

    auto older = bytes.substr(0, 26);
    older[0] = 2;
    std::istringstream v2(older + '!');
    loaded.last_valid_phase = 30;
    loaded.segments.disabled[0] = false;
    loaded.ReadPhaseProcessor(v2, config);
    check(v2.get() == '!' && loaded.last_valid_phase == 30 && loaded.segments.disabled[0],
          "phase v2 ends after flags and preserves last segment");
    older.resize(12);
    older[0] = 1;
    std::istringstream v1(older + '!');
    loaded.segments.disabled[0] = false;
    config.game_mode = 0x0c67cee3;
    loaded.ReadPhaseProcessor(v1, config, &live.manager);
    check(v1.get() == '!' && loaded.last_valid_phase == 30 && !loaded.segments.disabled[0] &&
          live.manager.congress.segments.disabled[1] && loaded.phases == std::vector<TurnPhase>{{}},
          "phase v1 preserves both flag stores but rebuilds definitions");
}

void test_processor_stream() {
    c6::initialization::Configuration config;
    Processor saved;
    saved.last_initial_ai[0] = 0x12345678;
    saved.last_initial_ai[63] = 15;
    std::swap(saved.turn_order[1], saved.turn_order[63]);
    saved.last_ai_turn = 71;
    saved.turn_complete = true;
    saved.advance_turn = false;
    saved.players[4].ai_updates = 77;
    saved.phase_time_limit = 101;
    std::ostringstream out, nested;
    saved.Write(out);
    saved.WritePlayerProcessor(nested);
    saved.WritePhaseProcessor(nested);
    auto bytes = out.str();
    check(bytes.size() == 523 + nested.str().size() && bytes.substr(523) == nested.str() &&
          bytes.substr(0, 8) == std::string("\2\0\0\0\x78\x56\x34\x12", 8) && bytes[256] == 15 &&
          bytes[264] == 63 && bytes[512] == 1 &&
          bytes.substr(516, 7) == std::string("\x47\0\0\0\1\0\1", 7),
          "game v2 timestamps, order, flags and nested records");
    Processor loaded;
    loaded.new_game = false;
    loaded.needs_update = true;
    loaded.local_player = 8;
    loaded.turn = 42;
    saved.needs_update = true;
    saved.local_player = 8;
    saved.turn = 42;
    std::istringstream current(bytes + '!');
    loaded.Read(current, config);
    check(current.get() == '!' && loaded == saved, "game read leaves external state intact");
    bytes[0] = 1;
    bytes.erase(522, 1);
    std::istringstream v1(bytes + '!');
    loaded.players[4].ai_updates = 0;
    saved.new_game = false;
    loaded.Read(v1, config);
    check(v1.get() == '!' && loaded == saved, "game v1 forces new game false before player record");
    loaded = {};
    std::istringstream truncated(bytes.substr(0, 521));
    bool failed = false;
    try {
        loaded.Read(truncated, config);
    } catch (const std::runtime_error&) {
        failed = true;
    }
    check(failed && loaded.last_ai_turn == 71 && loaded.turn_complete && loaded.new_game,
          "short read reports failure and preserves earlier writes");
}

void test_initialize_post_load() {
    using namespace c6;
    using enum TurnReport::Type;
    struct Load : Fixture {
        std::size_t reports_at_change = 0;
        unsigned changes = 0;
        void ReportLastTurnPhaseType(std::uint32_t event, initialization::Configuration& config) override {
            check(event == 0x2e6f8494 && config.GetLastTurnPhaseType() == config.GetTurnPhaseType(),
                  "configuration event follows last phase assignment");
            reports_at_change = reports.size();
            ++changes;
        }
    } f;
    initialization::Configuration config;
    check(config.GetLastTurnPhaseType() == UINT32_MAX, "absent last phase type");
    config.SetLastTurnPhaseType(TurnPhase::local);
    check(config.GetLastTurnPhaseType() == TurnPhase::local, "stored last phase type");
    auto& p = f.state;
    p.phase = 0;
    p.new_game = false;
    p.phases[0].mode = TurnPhase::dynamic;
    p.alive_order = {5, 6, 3, 1, 0, 2, 62, 63};
    for (Id id : {2, 3, 5, 6}) p.players[id] = human;
    for (Id id : {5, 3, 1, 62}) p.players[id].active = true;
    p.active_count = 4;
    p.players[0].simultaneous = p.players[6].simultaneous = true;
    p.players[0].needs_activation = p.players[6].needs_activation = true;
    p.players[5].automation_processed = true;
    const auto snapshot = p;
    p.InitializePostLoad(config, f);
    check(!f.changes && f.reports.empty() && p == snapshot, "matching phase type bypasses migration");

    config.SetLastTurnPhaseType(77);
    p.InitializePostLoad(config, f);
    check(f.changes == 1 && f.reports_at_change == 4 && p.active_count == 4 &&
          p.players[1].active && p.players[62].active && p.players[3].NeedsTurnActivate() &&
          p.players[5].NeedsTurnActivate() && !p.players[5].automation_processed &&
          !p.players[2].needs_activation && p.players[0].NeedsTurnActivateUpdate() &&
          p.players[6].NeedsTurnActivateUpdate(), "keep lowest sequential human and activate simultaneous");
    check(f.reports == std::vector<TurnReport>{{other_inactive, 5}, {other_inactive, 3},
              {local_active, 6}, {local_active, 0}} && p.local_player == 0,
          "migration reports deactivations then activations in living order");

    config.game_mode = 0x10ff95a6;
    config.SetLastTurnPhaseType(9);
    p.players[0].simultaneous = false;
    p.players[0].active = false;
    p.active_count--;
    p.InitializePostLoad(config, f);
    check(f.changes == 2 && f.reports.size() == 4 && p.players[2].NeedsTurnActivate() &&
          !p.players[0].needs_activation && p.players[6].active && !p.players[62].needs_activation,
          "cloud adds only later inactive sequential humans and preserves simultaneous players");
    p.players[1].active = false;
    p.players[2].needs_activation = false;
    p.active_count--;
    config.SetLastTurnPhaseType(9);
    p.InitializePostLoad(config, f);
    check(!p.players[2].needs_activation && f.changes == 3, "cloud requires a sequential anchor");

    for (auto flag : {&Processor::new_game, &Processor::advance_turn, &Processor::turn_complete}) {
        Load blocked;
        auto& state = blocked.state;
        state.new_game = false;
        state.*flag = true;
        state.phase = 0;
        state.phases[0].mode = TurnPhase::simultaneous;
        state.players[1].needs_activation = true;
        config.SetLastTurnPhaseType(9);
        state.InitializePostLoad(config, blocked);
        check(blocked.changes == 1 && blocked.reports.empty() && state.players[1].NeedsTurnActivate(),
              "each round flag prevents simultaneous activation independently");
        state.*flag = false;
        config.SetLastTurnPhaseType(9);
        state.InitializePostLoad(config, blocked);
        check(state.active_count == 1 && state.players[1].active && !state.players[0].active &&
              blocked.changes == 2, "simultaneous activation works without a sequential anchor");
    }
}

void restore_decision(const Processor& before, QueuedTurns& after) {
    std::stringstream data;
    before.Write(data);
    c6::initialization::Configuration config;
    config.SetLastTurnPhaseType(c6::TurnPhase::local);
    config.phase_definitions = std::vector<c6::TurnPhase>{{}};
    // Instance state, local configuration and the game turn have their own owners.
    after.state = Processor{};
    after.state.turn = before.turn;
    after.state.local_player = before.local_player;
    for (std::size_t id = 0; id < before.players.size(); ++id) {
        auto& to = after.state.players[id];
        const auto& from = before.players[id];
        to.valid = from.valid;
        to.alive = from.alive;
        to.human = from.human;
        to.major = from.major;
        to.active = from.active;
        to.blocking_state = from.blocking_state;
        to.simultaneous = from.simultaneous;
    }
    after.state.Read(data, config);
    after.state.InitializePostLoad(config, after);
}

void test_restored_handoff() {
    QueuedTurns before, after;
    before.state.Update(before);
    before.state.Update(before);
    check(before.state.PlayerDecisionReady(0, false, false), "save at first human decision");
    const auto snapshot = after.snapshot();
    restore_decision(before.state, after);
    check(before.state == after.state && after.reports.empty() && after.trace.empty(),
          "ordinary load preserves active human without rerunning activation");
    before.trace.clear();
    before.reports.clear();
    before.complete(0);
    after.complete(0);
    check(before.state == after.state && after.state.ActivePlayer() == 1 &&
          after.state.local_player == 1 && !after.state.PlayerDecisionReady(1, false, false),
          "restored queued completion leaves the second human waiting for activation");
    before.state.Update(before);
    after.state.Update(after);
    check(before.state == after.state && before.trace == after.trace && before.reports == after.reports &&
          after.state.PlayerDecisionReady(1, false, false) && after.snapshot() == snapshot,
          "restored decision matches uninterrupted schedule and preserves inert fixture RNGs");
}

void test_external_work() {
    c6::GlobalAi work;
    check(!work.IsProcessingAi(), "zero external work");
    work.work_count = -1;
    check(!work.IsProcessingAi(), "signed negative work count");
    work.work_count = 1;
    check(work.IsProcessingAi(), "one pending job");
    work.work_count = std::numeric_limits<Id>::max();
    check(work.IsProcessingAi(), "positive multi-job count");
}

void test_busy_diplomacy() {
    struct Host final : Fixture {
        std::string calls;
        char stop = 'd';
        bool HasPendingControlStatements(Id control, Id direction) override {
            check(control == 1 && direction == 2, "query for either direction on control 1");
            calls += 's';
            return stop == 's';
        }
        bool HasOpenControlSession(Id control) override {
            check(control == 1, "open sessions by control");
            calls += 'o';
            return stop == 'o';
        }
        bool HasPendingAction(Id id, Id direction) override {
            check(id == 62 && direction == 2, "action for active NPC");
            calls += 'a';
            return stop == 'a';
        }
        bool HasPendingDeal(Id id, Id direction) override {
            check(id == 62 && direction == 2, "deal for active NPC");
            calls += 'd';
            return true;
        }
    } f;
    auto& s = f.state;
    s.players[0].active = true;
    s.players[62].active = true;
    check(!s.IsAiProcessing(f) && f.calls.empty(), "zero work bypasses all diplomacy");
    f.global_ai.work_count = 2;
    check(s.IsAiProcessing(f) && f.calls.empty(), "multiplayer skips diplomacy");
    s.any_multiplayer = s.hotseat = false;
    s.players[62].active = false;
    check(s.IsAiProcessing(f) && f.calls.empty(), "work with only an active human still counts");
    s.players[62].active = true;
    for (const std::string prefix : {"s", "so", "soa", "soad"}) {
        f.stop = prefix.back();
        f.calls.clear();
        check(!s.IsAiProcessing(f) && f.calls == prefix, "diplomatic check order and early exit");
    }

    c6::diplomacy::Manager d;
    f.diplomacy = &d;
    d.players[0].ai = d.players[1].ai = false;
    d.players[62].ai = d.players[63].ai = true;
    d.open.emplace_back(63, 0);
    d.ever_alive = {0, 63};
    check(s.IsAiProcessing(f), "active slot absent from ever-alive roster");
    d.ever_alive.push_back(62);
    check(!s.IsAiProcessing(f), "even an idle session with a different NPC yields");
    d.open.front().pending.push_back({0, 63, 77});
    check(!s.IsAiProcessing(f) && d.open.front().pending.size() == 1,
          "query does not process the statement");
    d.open.clear();
    d.open.emplace_back(1, 0);
    d.open.front().pending.push_back({0, 1, 77});
    check(s.IsAiProcessing(f), "human-only diplomacy does not yield");
    d.actions.emplace_back(77, 0, 62);
    check(!s.IsAiProcessing(f), "incoming action suppresses work");
    d.actions = {{77, 62, 0}};
    check(!s.IsAiProcessing(f), "outgoing action suppresses work");
    d.actions = {{77, 63, 0}};
    d.pending_deals.emplace_back(0, 62);
    check(s.IsAiProcessing(f), "unrelated action and incoming deal ignored");
    d.pending_deals.emplace_back(62, 1);
    s.players[62].alive = false;
    check(!s.IsAiProcessing(f) && f.calls == "soad",
          "active eliminated slot still checks its outgoing deal through the live manager");
    s.any_multiplayer = true;
    check(s.IsAiProcessing(f), "multiplayer ignores live pending diplomacy");
    s.any_multiplayer = false;
    auto scratch = npc;
    scratch.active = true;
    f.scratch_turn = &scratch;
    d.ever_alive = {64};
    d.actions.emplace_back(77, 64, 0);
    check(!s.IsAiProcessing(f), "scratch slot in the bound ever-alive roster");
}

void test_action_configuration() {
    c6::initialization::Configuration config;
    config.map_world_builder = true;
    check(!config.IsWorldBuilderEditor(), "a saved map does not enable the editor");
    check(!c6::messages::IsWorldBuilderActive(nullptr) &&
          !c6::messages::IsWorldBuilderActive(&config), "missing or non-editor configuration");
    config.world_builder = true;
    check(c6::messages::IsWorldBuilderActive(&config), "active editor");
    check(config.IsWorldBuilderEditor(), "editor configuration enabled");
    QueuedTurns f;
    f.autoplay_effects.config = &config;
    check(f.context.IsWorldBuilderActive(), "request sees live editor state");
    f.context.RequestAction(c6::messages::action::end_turn, 0);
    check(!f.context.HasPendingMessages(), "editor suppresses the broadcast");
    config.world_builder = false;
    f.context.world_builder = true;
    check(!f.context.IsWorldBuilderActive(), "live configuration takes precedence");
    f.context.RequestAction(c6::messages::action::end_turn, 0);
    check(f.context.HasPendingMessages(), "same request can now queue");
}

void test_turn_order_queries() {
    Processor s;
    std::swap(s.turn_order[0], s.turn_order[63]);
    check(s.GetPlayerIDForTurnOrder(0) == 63 && s.GetPlayerIDForTurnOrder(63) == 0,
          "turn order lookup at both bounds");
    s.phase = 0;
    s.phases[0].mode = c6::TurnPhase::dynamic;
    s.players[63] = s.players[1] = s.players[2] = s.players[3] = human;
    s.players[63].active = true;
    s.players[2].needs_activation = true;
    s.players[3].simultaneous = true;
    s.players[4] = human;
    s.players[4].alive = false;
    s.players[5] = npc;
    s.players[6] = human;
    s.players[6].valid = false;
    s.players[7] = human;
    s.players[7].needs_activation = true;
    s.players[8] = human;
    check(s.CountSeqHumanTurnsUntilPlayerTurn(7, false) == 3 &&
          s.CountSeqHumanTurnsUntilPlayerTurn(7, true) == 1,
          "only living sequential humans before the pending target");
    s.players[7].needs_activation = false;
    check(s.CountSeqHumanTurnsUntilPlayerTurn(7, false) == 4 &&
          s.CountSeqHumanTurnsUntilPlayerTurn(7, true) == 2 &&
          s.CountSeqHumanTurnsUntilPlayerTurn(-1, false) == 5,
          "already activated or absent target scans through later humans");
    s.players[4].needs_activation = true;
    check(s.CountSeqHumanTurnsUntilPlayerTurn(4, false) == 3,
          "target uses the raw activation flag before the life test");
}

void test_player_time_limit() {
    Processor s;
    s.phase_time_limit = 60;
    s.phase = 0;
    check(!s.GetPhaseTimeLimitForPlayer(0, false), "no living roster");
    s.players[0] = s.players[1] = s.players[2] = human;
    s.alive_order = {2, 0, 1};
    s.players[2].needs_activation = true;
    s.players[0].active = true;
    check(s.GetPhaseTimeLimitForPlayer(0, true) == 120 &&
          s.GetPhaseTimeLimitForPlayer(-1, true) == 120 &&
          s.GetPhaseTimeLimitForPlayer(2, false) == 60,
          "timer uses first living ID even for a different requested player");
    s.players[2].active = true;
    check(s.GetPhaseTimeLimitForPlayer(1, true) == 60, "active first player uses base time");
    s.players[2].active = false;
    s.phase_time_limit = std::numeric_limits<Id>::max();
    check(s.GetPhaseTimeLimitForPlayer(2, true) == -2, "signed timer product wraps at 32 bits");
    s.alive_order = {0, 1, 2};
    s.players[0].active = false;
    s.players[0].needs_activation = true;
    check(s.GetPhaseTimeLimitForPlayer(1, true) == s.phase_time_limit,
          "no prior humans still gives one base limit");
    s.turn_complete = true;
    check(!s.GetPhaseTimeLimitForPlayer(1, true), "turn processing suppresses timer");
    s.turn_complete = false;
    s.phase = -1;
    check(!s.GetPhaseTimeLimitForPlayer(1, false), "no phase suppresses timer");
}

void test_first_active_human() {
    Fixture f;
    auto& s = f.state;
    s.alive_order = {63, 62, 1, 0};
    s.players[62].major = s.players[63].human = true;
    s.players[62].active = s.players[63].active = true;
    check(s.GetFirstTurnActiveHuman() == -1, "exclude nonhuman majors and human minors");
    s.players[0].active = s.players[1].active = true;
    s.players[1].needs_activation_event = true;
    check(s.GetFirstTurnActiveHuman() == 1, "uses living major order even before first update");
    s.players[1].active = false;
    check(s.GetFirstTurnActiveHuman() == 0, "first remaining active human major");
}

void test_queued_readiness() {
    using namespace c6;
    QueuedTurns f;
    auto& s = f.state;
    auto& context = f.context;
    const auto snapshot = f.snapshot();
    s.any_multiplayer = s.hotseat = false;
    s.local_player = 0;
    std::swap(s.turn_order[0], s.turn_order[62]);
    std::swap(s.turn_order[1], s.turn_order[62]);
    s.players[62].major = true;
    f.npc_done = true;
    diplomacy::Manager sessions;
    sessions.ever_alive = {0, 1, 62, 63};
    messages::BindDiplomacy(f.manager, sessions, s, f);
    const auto response = diplomacy::Delegation::CreateAction(0, 62, true);
    sessions.actions.push_back(response);
    s.Update(f);
    check(s.ActivePlayer() == 62 && f.global_ai.IsProcessingAi() && !s.IsAiProcessing(f) &&
          !context.RequestEndTurnIfReady(0) && !context.HasPendingMessages(),
          "NPC yields to diplomacy without admitting an inactive human completion");

    std::vector<std::string> events;
    sessions.process_action = [&](const auto& action) {
        check(action == response && sessions.actions.empty() && s.IsAiProcessing(f) &&
              f.manager.IsExecutingMessage() && context.HasPendingMessages(),
              "matching action removed before execution and scheduler update");
        events.emplace_back("response");
        context.RequestAction(messages::action::update, 0);
    };
    f.manager.signal = [&](std::uint32_t signal) {
        if (signal == messages::action::update) {
            check(f.manager.IsExecutingMessage() && !context.PlayerDecisionReady(0),
                  "the executing update still occupies the queue");
            events.emplace_back("update");
            return;
        }
        check(signal == 0x9ea4c222 && !f.manager.IsExecutingMessage(), "queue pop signal");
        if (s.ActivePlayer() == 62) {
            check(s.players[62].turn_updates == 2 && !s.IsAiProcessing(f) &&
                  sessions.actions.size() == 1, "rejected action updates without consuming response");
            events.emplace_back("rejected");
        } else {
            events.emplace_back(context.PlayerDecisionReady(0) ? "ready" : "activating");
        }
    };
    context.QueueMessage(0, messages::Encode(messages::DiplomacyAction{}));
    check(sessions.SendAction(response) && events.empty(), "both orders deferred");
    context.ProcessMessages();
    check(events == std::vector<std::string>{"rejected", "response", "activating", "update", "ready"} &&
          s.GetFirstTurnActiveHuman() == 0 && !context.HasPendingMessages(),
          "rejected and accepted orders followed by the appended activation update");
    f.manager.signal = {};

    const auto before = s;
    f.global_ai.work_count = 1;
    check(!context.RequestEndTurnIfReady(0), "busy decision rejected");
    f.global_ai.work_count = 0;
    context.world_builder = true;
    check(!context.RequestEndTurnIfReady(0), "editor decision rejected");
    context.world_builder = false;
    check(!context.RequestEndTurnIfReady(1) && !context.HasPendingMessages() && s == before,
          "rejected choices preserve the processor and queue");
    check(context.RequestEndTurnIfReady(0) && !context.RequestEndTurnIfReady(0) && s == before,
          "one pending order prevents a second request before execution");
    context.ProcessMessages();
    check(s.ActivePlayer() == 1 && !context.HasPendingMessages() && snapshot == f.snapshot(),
          "accepted completion advances once without touching RNG or cities");
}

void test_handoffs() {
    QueuedTurns f;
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
        check(f.context.HasPendingMessages() == pending && (f.pending != -1) == pending &&
                  state.IsAiProcessing(f) == ai && !state.needs_update &&
                  state.advance_turn == advancing && state.turn_complete == advancing &&
                  state.IsNewTurn() == advancing, "unexpected processing flags");
        const auto& p = state.players[target];
        check(p.human && p.active == (active == target) && p.IsTurnActiveComplete() == ready &&
                  f.context.PlayerDecisionReady(target) == ready,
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

void test_live_diplomacy() {
    using namespace c6;
    Fixture f;
    auto& s = f.state;
    s.hotseat = s.any_multiplayer = false;
    s.local_player = 0;
    s.players[62].major = true;
    std::swap(s.turn_order[0], s.turn_order[62]);
    f.npc_done = true;
    diplomacy::Manager diplomacy;
    diplomacy.ever_alive = {0, 1, 62, 63};
    f.diplomacy = &diplomacy;
    const diplomacy::Action pending_action{62, 0, 77};
    diplomacy.actions.push_back(pending_action);
    s.Update(f);
    check(s.ActivePlayer() == 62 && s.players[62].turn_updates == 1 &&
          diplomacy.players.at(62).active && diplomacy.players.at(62).ai &&
          !diplomacy.players.at(0).active, "pending action holds the active NPC");
    diplomacy.RemovePendingAction(pending_action);
    check(diplomacy.RequestSession({62, 0, 11}), "open NPC diplomacy session");
    int seen = 0;
    diplomacy.process_statement = [&](const auto& statement, auto* session) {
        check(statement.type == 11 && session && s.players[62].turn_updates == 2 &&
              s.players[62].active, "process only after the pending statement delayed NPC completion");
        ++seen;
    };
    s.GameUpdate(f);
    check(seen == 1 && !diplomacy.HasPendingControlStatements(1, 1) &&
          diplomacy.HasOpenControlSession(1) && f.global_ai.IsProcessingAi() && !s.IsAiProcessing(f),
          "pending delivery leaves an open session suppressing the busy result");
    s.GameUpdate(f);
    check(s.ActivePlayer() == 1 && !diplomacy.players.at(62).active && diplomacy.players.at(1).active,
          "NPC advances after the response");
    f.complete(1);
    f.complete(0);
    s.Update(f);
    check(s.IsNewTurn() && diplomacy.open.empty() && !diplomacy.closed.empty(),
          "game turn ended closes sessions");
}

void test_automation_queries() {
    Fixture f;
    auto& s = f.state;
    s.alive_order = {63, 1, 62, 0};
    s.players[63].automation_processed = true;
    s.players[1].game_turn_complete = true;
    s.players[62].turn_complete = true;
    s.players[62].active = s.players[0].active = true;
    s.players[3].human = s.players[3].active = true;
    check(s.GetPlayerProcessingAutomation() == -1 && s.GetActiveHumanPlayerCount() == 1 &&
          s.GetUnprocessedAutomationCount(false) == 3 && s.GetUnprocessedAutomationCount(true) == 2 &&
          s.GetUnprocessedAutomationIDList() == std::vector<Id>{1, 62, 0},
          "living order, independent completion bits and active humans");
    s.players[1].active = true;
    s.players[1].automation_processed = true;
    s.players[62].game_turn_complete = true;
    check(s.GetActiveHumanPlayerCount() == 2 && s.GetUnprocessedAutomationCount(true) == 1 &&
          s.GetUnprocessedAutomationIDList() == std::vector<Id>{62, 0},
          "automation ID list includes game-complete players");
}

void test_unready_message() {
    using namespace c6;
    struct Host final : Fixture {
        bool approve = false;
        std::vector<std::pair<Id, unsigned>> requests;
        bool ApproveTurnUnready(Id id, unsigned subtype) override {
            requests.emplace_back(id, subtype);
            return approve;
        }
    } f;
    auto& s = f.state;
    auto& p = s.players[0];
    s.hotseat = false;
    s.local_player = 0;
    s.phase = 0;
    s.new_game = false;
    s.phases[0].mode = TurnPhase::simultaneous;
    check(!p.IsTurnActive() && p.CanUnreadyTurn(TurnPhase::simultaneous, false) &&
          !p.CanUnreadyTurn(TurnPhase::sequential, false) && !p.CanUnreadyTurn(TurnPhase::simultaneous, true),
          "unready requires simultaneous mode outside turn processing");
    p.needs_activation = true;
    check(!p.CanUnreadyTurn(TurnPhase::simultaneous, false), "future activation already pending");
    p.needs_activation = false;
    p.turn_complete = true;
    PlayerTurnUnready message;
    check(message.player == -1 && !message.GetUnreadiesTurn() && PlayerTurnUnready{7}.player == 7,
          "unready is nonrecursive");
    message.Execute(s, f);
    message.Init(64);
    message.Execute(s, f);
    check(!s.RequestTurnUnready(-1, reason, f) && !s.RequestTurnUnready(64, reason, f) &&
          f.requests.empty(), "bad sender must not reach the provider");
    s.phases[0].segment->unready = false;
    PlayerTurn scratch{.valid = true};
    f.scratch_turn = &scratch;
    check(!s.RequestTurnUnready(p, reason, f) && !s.RequestTurnUnready(64, reason, f) &&
          f.requests.empty(), "phase gate before approval");
    s.phases[0].segment->unready = true;
    f.approve = true;
    message.Execute(s, f);
    check(!s.RequestTurnUnready(65, reason, f) && f.requests.empty() &&
          s.RequestTurnUnready(64, reason, f) && s.RequestTurnUnready(scratch, reason, f) &&
          f.requests == std::vector<std::pair<Id, unsigned>>{{64, reason}, {64, reason}},
          "scratch ID resolves for direct requests only");
    f.requests.clear();
    f.approve = false;
    std::vector<PlayerTurnUnready> sent;
    auto send = [&](auto m) { sent.push_back(m); };
    check(!s.HandleSendTurnUnready(false, f, send) && !s.HandleSendTurnUnready(true, f, send) &&
          sent.empty() && f.requests.size() == 1, "inert message or rejected request");
    f.approve = true;
    check(s.RequestTurnUnready(0, reason, f) && s.HandleSendTurnUnready(true, f, send) &&
          f.requests.back() == std::pair<Id, unsigned>{0, 0xd60b7e54} &&
          sent.size() == 1 && sent[0].player == 0 && p.turn_complete && !p.active,
          "sending requests approval but only queues the message");
    messages::Manager manager;
    manager.Initialize();
    manager.BindTurns(s, f);
    messages::Context context{manager, s, f};
    std::vector<std::string> outgoing, local;
    context.broadcast = [&](std::string_view packet) { outgoing.emplace_back(packet); };
    context.local = [&](std::string_view packet) { local.emplace_back(packet); };
    city_command_requests::Message city;
    check(city.GetUnreadiesTurn(), "city command triggers unready");
    context.BroadcastMessage(city);
    context.SendMessageToLocal(city);
    const std::vector<std::string> expected{messages::Encode(PlayerTurnUnready{0}), messages::Encode(city)};
    check(outgoing == expected && local == expected && p.turn_complete,
          "same transport sends unready first and leaves delivery deferred");
    f.approve = false;
    context.SendMessageToLocal(city);
    check(local.size() == 3 && local.back() == expected.back() && outgoing == expected,
          "unready rejection still sends the original message");
    context.RequestAction(messages::action::unready, -1);
    check(outgoing == expected && f.requests.back().second == 0xd60b7e54, "explicit unready rejected");
    f.approve = true;
    context.RequestAction(messages::action::unready, -1);
    check(outgoing.size() == 3 && outgoing.back() == expected.front(), "approved explicit unready");
    f.approve = false;
    sent.front().Execute(s, f);
    check(p.turn_complete && !p.active && f.requests.back().second == 0x0a99df6c,
          "delivery requests separate approval");
    f.approve = true;
    c6::messages::Manager delivery;
    delivery.Initialize();
    delivery.BindTurns(s, f);
    delivery.QueueMessage(0, messages::Encode(sent.front()));
    delivery.ProcessMessages();
    const auto accepted = f.requests.size();
    sent.front().Execute(s, f);
    check(!p.turn_complete && p.active && p.needs_activation_event && s.IsHumanFirstActivated() &&
          f.reports.back().type == TurnReport::Type::local_unready && f.requests.size() == accepted,
          "local unready restores activity once");
    PlayerTurnUnready{1}.Execute(s, f);
    check(s.GetActivePlayerCount() == 2 && !s.GetActiveAIPlayerCount() &&
          f.reports.back().type == TurnReport::Type::other_unready, "remote unready");
    s.SetTurnActive(62, true, f);
    check(s.GetActivePlayerCount() == 3 && s.GetActiveAIPlayerCount() == 1, "NPC activity count");
}

void test_session_messages() {
    using namespace c6::messages;
    Fixture f;
    auto& s = f.state;
    auto& slots = s.slot_status;
    std::vector<std::pair<Hash, Id>> log;
    Session session{s, f};
    session.slot_changed = [&](Id id) { log.emplace_back(slots[id], id); };
    session.notify = session.event = [&](Hash type, Id id) { log.emplace_back(type, id); };
    session.connection = [&](Id id, bool value) { log.emplace_back(value ? 100 : 101, id); };
    Manager manager;
    manager.Initialize();
    manager.BindSession(session);
    Context context{manager, s, f};
    context.broadcast = [&](std::string_view bytes) { context.QueueMessage(0, bytes); };
    PlayerConnectionChange{-1, true, false}.Execute(session);
    PlayerSwap{0, 64}.Execute(session);
    PlayerSwap{-1, 1}.Execute(session);
    check(log.empty() && f.trace.empty(), "invalid slots");
    context.RequestAction(action::connect, 1);
    context.ProcessMessages();
    check(log == decltype(log){{3, 1}, {0xab88859d, 1}, {0x7ecbee7d, 1}, {100, 1}} &&
          f.trace.empty(), "new turn suppresses connection update");
    log.clear();
    PlayerConnectionChange{1, false, true}.Execute(session);
    PlayerConnectionChange{1, false, false}.Execute(session);
    check(log == decltype(log){{0xabd3c7ba, 1}, {1, 1}, {0x77d72c0d, 1}, {101, 1}},
          "disconnect reports before slot change and ignores duplicate");
    log.clear();
    slots[1] = 4;
    PlayerConnectionChange{1, true, false}.Execute(session);
    PlayerConnectionChange{1, false, false}.Execute(session);
    check(log == decltype(log){{0xab88859d, 1}, {0x7ecbee7d, 1}, {100, 1}} && slots[1] == 4,
          "observer status preserved");
    log.clear();
    PlayerSnapshotStatus{1, true, 1, false}.Execute(session);
    s.network_multiplayer = true;
    s.local_player = 0;
    PlayerSnapshotStatus{0, true, 1, false}.Execute(session);
    PlayerSnapshotStatus{64, true, 1, false}.Execute(session);
    PlayerSnapshotStatus{1, true, -1, false}.Execute(session);
    PlayerSnapshotStatus{1, true, 1, true}.Execute(session);
    context.RequestAction(action::begin_snapshot, 1);
    context.RequestAction(action::end_snapshot, 1);
    context.ProcessMessages();
    check(log == decltype(log){{0x8578b1f0, 1}, {0x15d8627a, 1}, {0x32adab1e, 1}},
          "remote network snapshot notifications");
    log.clear();
    s.network_multiplayer = false;
    slots[0] = 1;
    context.RequestAction(action::swap, 0, {{action::other_player, 1u}});
    context.ProcessMessages();
    check(log == decltype(log){{3, 0}, {4, 1}, {100, 0}, {100, 1}} &&
          f.trace.back() == "diplomacy", "observer swap converts vacant slot and always updates");
    PlayerSwap{0, 1}.Execute(session);
    check(slots[0] == 4 && slots[1] == 3, "observer and human exchange");
    slots[1] = 1;
    PlayerSwap{0, 1}.Execute(session);
    check(slots[0] == 4 && slots[1] == 3, "observer in first position");
    s.new_game = false;
    s.advance_turn = false;
    f.trace.clear();
    PlayerConnectionChange{}.TriggerAIUpdate(session);
    check(!f.trace.empty() && f.trace.back() == "diplomacy", "mid-turn connection triggers game update");
}

void test_request_action() {
    using namespace c6::messages;
    Fixture f;
    f.state.local_player = 6;
    Manager manager;
    Context context{manager, f.state, f};
    std::vector<std::string> sends;
    context.broadcast = [&](std::string_view bytes) { sends.emplace_back(bytes); };
    context.world_builder = true;
    context.RequestAction(action::end_turn, 1);
    context.world_builder = false;
    context.RequestAction(0, 1);
    check(sends.empty(), "world builder and unknown actions");
    const auto expect = [&](const auto& packet) {
        check(sends.size() == 1 && sends.front() == Encode(packet), "action packet");
        sends.clear();
    };
    context.RequestAction(action::end_turn, -1);
    expect(c6::PlayerTurnComplete{6, 0xb6fa1284});
    context.RequestAction(action::end_turn, 2, {{action::subtype, 0x720b6468u}});
    expect(c6::PlayerTurnComplete{2, 0x720b6468});
    context.RequestAction(action::end_turn, 2, {{action::subtype, std::string("NONE")}});
    expect(c6::PlayerTurnComplete{2, 0xb6fa1284});
    c6::player_operations::Value empty{std::string{}}, number{0xffffffffu};
    check(!GetNumberOrHash(nullptr) && !GetNumberOrHash(&empty) && GetNumberOrHash(&number) == UINT32_MAX,
          "empty reason vs raw numeric value");
    context.RequestAction(action::retire, -1);
    expect(PlayerRetire{6});
    context.RequestAction(action::pause, 5);
    expect(GamePaused{false});
    context.RequestAction(action::pause, 5, {{action::paused, 1u}});
    expect(GamePaused{true});
    context.RequestAction(action::update, -1);
    expect(GameUpdate{6, false, 1});
    context.RequestAction(action::update, 0, {{action::force, 1u}, {action::count, 7u}});
    expect(GameUpdate{0, true, 7});
    context.RequestAction(action::connect, 4);
    expect(PlayerConnectionChange{4, true, false});
    context.RequestAction(action::disconnect, -1, {{action::disconnect_flag, 1u}});
    expect(PlayerConnectionChange{6, false, true});
    context.RequestAction(action::swap, 4);
    expect(PlayerSwap{4, -1});
    context.RequestAction(action::swap, 4, {{action::other_player, 5u}});
    expect(PlayerSwap{4, 5});
    context.RequestAction(action::begin_snapshot, 2);
    expect(PlayerSnapshotStatus{2, true, 2, false});
    context.RequestAction(action::begin_snapshot, 2, {{action::snapshot_type, 0u}, {action::snapshot_flag, 1u}});
    expect(PlayerSnapshotStatus{2, true, 0, true});
    context.RequestAction(action::end_snapshot, 2, {{action::snapshot_type, 0u}});
    expect(PlayerSnapshotStatus{2, false, -1, false});
}

void test_message_context() {
    using namespace c6;
    Fixture f;
    messages::Manager manager;
    manager.Initialize();
    messages::PauseState pause;
    manager.BindPause(pause);
    messages::Context context{manager, f.state, f};
    Id start = -1;
    manager.recording_started = [&](Id turn) { start = turn; };
    f.state.turn = 8;
    check(!context.SetMessageRecording(true) && context.IsMessageRecording() && start == 8,
          "record current turn and return previous flag");
    context.QueueMessage(1, messages::Encode(messages::GamePaused{true}));
    std::stringstream records;
    check(context.SetMessageRecording(false) && manager.WriteRecordQueue(records) && !pause.IsPaused(),
          "record precedes delivery");
    context.ProcessMessages();
    check(pause.IsPaused() && !context.HasPendingMessages(), "drain original pause");
    std::istringstream immediate(messages::Encode(messages::GamePaused{false}));
    context.ReceiveMessage(1, immediate);
    check(!pause.IsPaused() && context.LoadMessageRecorderState(records) && context.HasMessagesToPlayback(),
          "immediate delivery and restore");
    check(!context.SetMessagePlayback(true) && context.IsMessagePlayback() && context.HasPendingMessages(),
          "playback returns previous flag");
    context.ProcessMessages();
    check(pause.IsPaused() && context.SetMessagePlayback(false), "replayed pause");
    f.state.autoplay.end_turn_signaled = true;
    check(!context.Update(true) && f.state.autoplay.end_turn_signaled && !context.Update(false) &&
          !f.state.autoplay.end_turn_signaled && f.state.turn == 8, "context update does not advance turns");
}

void test_bound_notifications() {
    using namespace c6;
    struct Events final : NotificationEffects {
        std::vector<std::pair<Id, Id>> changes;
        void Added(Id owner, const Notification& n) override {
            check(owner == 0 && n.added_turn == 9, "live turn and sender for auto decisions");
        }
        void Activated(Id, const Notification&, bool) override {}
        void Dismissed(Id, const Notification&) override {}
        void LocalBlockingChanged(Id old, Id current) override { changes.emplace_back(old, current); }
    } events;
    Fixture f;
    auto& s = f.state;
    s.turn = 9;
    NotificationManager manager;
    TurnNotifications binding{manager, events};
    UnitDecision units[]{{.can_move = true, .ready_to_move = true}};
    binding.decisions.units = units;
    const AutoDecision automatic[]{{DecisionType::CommandUnits, 3, false}};
    binding.update.automatic = automatic;
    binding.update.configured_human = true;
    f.notifications[0] = &binding;
    auto& records = manager.players[0].records;
    records.push_back(Notification{.blocking = 0x57bcfe42, .added_turn = 8, .id = 1});
    s.Update(f);
    check(s.GetPhaseTimeLimit() == 60 && f.Decisions(0).size() == 1,
          "phase timer sees the current manager");
    records.clear();
    s.Update(f);
    constexpr int command = 0x0169297f;
    check(events.changes == std::vector<std::pair<Id, Id>>{{-1, command}} &&
          s.players[0].blocking_state == command && records.size() == 1, "first tactical blocker");
    s.phases[0].segment->tactical = false;
    s.Update(f);
    check(events.changes.back() == std::pair{command, 0} && records.size() == 1,
          "live phase suppresses the matching record");
    units[0].can_move = false;
    s.players[0].turn_complete = true;
    s.Update(f);
    check(records.size() == 1 && events.changes.size() == 2, "completed turn skips expiry pass");

    s.players[0].turn_complete = false;
    s.phases[0].segment->strategic = true;
    influence::PlayerInfluence account;
    influence::Player sender{0, true, influence::CivilizationLevel{true, false}};
    influence::Recipient recipients[]{{{2, true, influence::CivilizationLevel{false, true}}, {}, true}};
    DecisionSources sources{.influence = &account, .sender = &sender, .recipients = recipients};
    binding.decisions.sources = &sources;
    auto owner = binding.decisions;
    owner.player = 0;
    owner.human = true;
    owner.turn = s.turn;
    const auto calls = f.game.gameplay.calls;
    const auto signal = [&](const influence::PlayerInfluence&, influence::Signal event) {
        if (event == influence::Signal::SendTokenNotification) {
            auto n = manager.Create({DecisionType::GiveInfluenceToken, 2, false},
                                    owner, binding.update, {.automatic = false});
            manager.Send(std::move(n), true, owner, binding.update, events);
        }
        if (event == influence::Signal::UpdateEndTurnBlocking) s.UpdateEndTurnBlockingState(0, f);
    };
    account.SetTokensToGive(1, signal);
    check(records.size() == 1 && unsigned(s.players[0].blocking_state) == 0xf7228303,
          "unspent envoy blocks the strategic phase");
    account.SetGivingTokensConsidered(true, signal);
    check(records.empty() && !s.players[0].blocking_state && account.GetTokensToGive() == 1 &&
          f.game.gameplay.calls == calls, "external consideration clears blocker without spending or RNG");
}

void test_player_selection() {
    struct Host final : Fixture {
        std::vector<unsigned> requests;
        std::vector<Id> queries;
        std::vector<c6::UnitDecision> units;
        void EngineRequest(unsigned hash) override {
            if (hash == 0x4fc6296a) check(state.last_ai_turn != state.turn, "AI write order");
            if (hash == 0x91d5ac36)
                check(state.last_initial_ai.at(state.local_player) == state.turn, "local write order");
            requests.push_back(hash);
        }
        std::span<const c6::UnitDecision> Decisions(Id id) override {
            if (id == 0) return units;
            return {};
        }
        bool HasOutOfTurnProcessing(Id id) override {
            queries.push_back(id);
            return true;
        }
    } f;
    auto& s = f.state;
    s.local_player = 0;
    s.SetAIProcessed(f);
    s.SetAIProcessed(f);
    s.players[0].active = true;
    f.units = {{.can_move = true}};
    s.SetInitialAIProcessed(0, f);
    check(s.last_initial_ai[0] == -1 && f.requests == std::vector<unsigned>{0x4fc6296a},
          "active player with excluded unit");
    f.units[0].ready_to_move = true;
    s.SetInitialAIProcessed(0, f);
    s.SetInitialAIProcessed(0, f);
    check(f.requests == std::vector<unsigned>{0x4fc6296a, 0x91d5ac36}, "request once per turn");
    ++s.turn;
    f.units[0].ready_to_move = false;
    s.players[0].active = false;
    s.SetInitialAIProcessed(0, f);
    check(f.requests.size() == 3 && s.last_initial_ai[0] == s.turn, "inactive exclusions");

    s.alive_order = {63, 1, 62, 0};
    for (Id id : s.alive_order) s.players[id].active = true;
    s.slot_status[0] = 4;
    check(s.GetPlayersToProcess(f) == std::vector<Id>{63} && s.last_ai_turn != s.turn &&
          f.queries.empty() && f.requests.size() == 3, "first active NPC preempts both passes");
    s.players[63].active = s.players[62].active = false;
    check(s.GetPlayersToProcess(f) == std::vector<Id>{63, 1, 0} && f.queries == std::vector<Id>{63} &&
          s.last_initial_ai[62] == s.turn && s.last_ai_turn == s.turn && !s.auto_player_game &&
          f.requests.back() == 0x715c87d1, "all humans and one inactive in manager order");
    s.auto_player_game = true;
    check(s.GetPlayersToProcess(f) == std::vector<Id>{1, 0} && f.queries.size() == 1 &&
          f.requests.size() == 6, "observer signal repeats while auto player suppresses inactive work");

    Host g;
    g.state.alive_order = {63, 0, 1, 62};
    std::swap(g.state.turn_order[0], g.state.turn_order[1]);
    g.state.Update(g);
    check(g.state.ActivePlayer() == 1 && !g.state.players[1].turn_updates &&
          g.state.last_initial_ai[1] == 1, "turn order and initial yield");
    g.trace.clear();
    g.state.Update(g);
    check(g.trace == std::vector<std::string>{"inactive 63", "activate 1", "update 1"} &&
          g.state.players[63].turn_updates == 0, "out-of-turn work before the human update");
}

void test_deactivation_diplomacy() {
    struct Host final : Fixture {
        std::string queries;
        char pending_kind = 0;
        void ValidatePending(Id id) override {
            check(id == 62, "unexpected NPC validation");
            queries += 'v';
        }
        bool HasPendingSessionStatements(Id id, Id mode) override {
            check(id == 62 && mode == 2, "statement query");
            queries += 's';
            return pending_kind == 's';
        }
        bool HasPendingAction(Id id, Id mode) override {
            check(id == 62 && mode == 2, "action query");
            queries += 'a';
            return pending_kind == 'a';
        }
        bool HasPendingDeal(Id id, Id mode) override {
            check(id == 62 && mode == 2, "deal query");
            queries += 'd';
            return pending_kind == 'd';
        }
        bool HasPendingControlStatements(Id first, Id second) override {
            check(first == 1 && second == 1, "control type statement query");
            queries += 'g';
            return pending_kind == 'g';
        }
        bool HasOpenSession(Id id, Id other) override {
            check(id == 62 && other == -1, "open session query");
            queries += 'o';
            return pending_kind == 'o';
        }
        void WaitForJobs() override { queries += 'w'; }
    } f;
    auto& s = f.state;
    s.hotseat = s.any_multiplayer = false;
    s.auto_player_game = true;
    s.players[62].active = true;
    f.npc_done = true;
    for (std::string expected : {"vs", "vsa", "vsad", "vsadg"}) {
        f.queries.clear();
        f.pending_kind = expected.back();
        check(s.GetPlayersToDeactivate(f).empty() && f.queries == expected,
              "pending diplomacy short circuit");
    }
    s.any_multiplayer = true;
    check(s.GetPlayersToDeactivate(f) == std::vector<Id>{62} && s.auto_player_game,
          "multiplayer pending exception");
    f.queries.clear();
    s.players[62].game_turn_complete = s.players[0].active = s.players[0].turn_complete = true;
    std::swap(s.turn_order[62], s.turn_order[0]);
    check(s.GetPlayersToDeactivate(f) == std::vector<Id>{62, 0} && !s.auto_player_game &&
          f.queries.empty(), "explicit completion bypasses validation in turn order");

    Host g;
    g.state.any_multiplayer = g.state.hotseat = false;
    std::swap(g.state.turn_order[0], g.state.turn_order[62]);
    g.npc_done = true;
    g.pending_kind = 'd';
    g.state.Update(g);
    check(g.queries == "vsadwsaod" && g.state.players[62].turn_updates == 1 &&
          g.state.ActivePlayer() == 62, "pending deal yields after AI jobs");
    g.pending_kind = 'o';
    g.queries.clear();
    g.npc_done = false;
    g.state.Update(g);
    check(g.queries == "wsao" && g.state.players[62].turn_updates == 2,
          "open session yields without claiming completion");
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

struct PhaseFixture final : Fixture {
    std::vector<std::pair<unsigned, Id>> begun;
    std::vector<Id> ended, wars;
    std::vector<std::pair<Id, unsigned>> notices;
    std::vector<unsigned> blockers;
    PhaseFixture() {
        state.players[62] = state.players[63] = {};
        state.hotseat = false;
    }
    void BeginPhase(unsigned previous, Id phase) override {
        check(state.phase == phase && !state.active_count && !state.players[0].phase_updates,
              "begin signal after counters and before activations");
        begun.emplace_back(previous, phase);
    }
    void EndPhase(Id phase) override {
        check(state.last_valid_phase == state.GetCurrentTurnSegment(), "old segment before end");
        ended.push_back(phase);
    }
    void EndPlayerTurn(Id) override {}
    void DoTurnActivate(Id id, bool first) override {
        check(first == (state.players[id].turn_updates == 0), "repeat phase activation");
        trace.push_back("activate " + std::to_string(id));
    }
    bool IsAtWarWithHumans(Id id) override {
        wars.push_back(id);
        return id == 1;
    }
    void TurnModeNotification(Id id, unsigned type) override {
        notices.emplace_back(id, type);
    }
    unsigned PhaseCityCount(Id id) override { return id ? 1 : 4; }
    unsigned PhaseUnitCount(Id id) override { return id ? 7 : 2; }
    bool HasPhaseBlocker(Id id, unsigned type) override {
        blockers.push_back(type);
        return type == (id ? 0xa0064eea : 0x86bfebd1);
    }
};

void test_bound_emergency() {
    using namespace c6;
    World w;
    auto& state = w.f.state;
    state.turn = 21;
    congress::Manager session;
    w.manager.congress.manager = &session;
    diplomacy::Manager participants;
    participants.players[0] = {};
    participants.players[1] = {};
    emergency::Manager emergencies{session, participants};
    auto& definition = emergencies.definitions[7];
    definition.trigger = 0x9a428a94;
    definition.lockout = 2;
    auto& event = emergencies.add(1, 7);
    event.members = {0};
    event.start = 20;
    event.end = 25;
    std::vector<unsigned> reports;
    emergencies.effects.report = [&](unsigned kind, int target, int type, int start) {
        check(target == 1 && type == 7 && start == 20 && !state.players[0].first_activation,
              "emergency key and activation flag");
        reports.push_back(kind);
    };
    state.Update(w.f);
    check(reports.empty() && emergencies.signals.size() == 2,
          "begin turn queues emergency signals before the human update");
    state.Update(w.f);
    check(session.alive_majors == w.majors && event.goals.size() == 1 &&
          reports == std::vector<unsigned>{emergency::start_event, emergency::update_event},
          "first activation delivers the member's emergency reports");
    state.players[0].needs_activation_event = true;
    state.DoTurnActivate(0, w.f);
    check(reports.size() == 2, "secondary activation repeated the emergency");
    event.complete = true;
    w.manager.DoBeginTurn(26);
    check(emergencies.signals.empty() && !event.expired, "emergency lockout before expiry");
    w.manager.DoBeginTurn(27);
    check(event.expired, "emergency lockout boundary");
}

void test_bound_congress() {
    using namespace c6;
    using C = world::Congress;
    using enum congress::Signal;
    World w;
    PhaseFixture f;
    f.world = &w.manager;
    auto& s = f.state;
    s.turn = 121;
    auto& congress = w.manager.congress;
    congress.enabled = true;
    congress.era = congress.initial_era = 3;
    congress.turns_between_sessions = 1;
    congress.segments.indices = {{C::regular, 1}, {C::special, 2}};
    congress.segments.disabled = {false, true, false};
    congress::Manager session;
    for (auto id : w.majors) session.players[id].id = id;
    session.rules.baseline = 2;
    session.players[1].extra_favor = 3;
    ResourceClimate resources;
    resources.definitions[0] = {4, 500};
    resources.ConsumeResource(0, 0, 2, 3, true);
    climate::Manager emissions{resources};
    w.manager.climate_manager = &emissions;
    session.rules.co2 = {1, -5, 0};
    diplomacy::PlayerDiplomacy a, b;
    a.player = 0;
    b.player = 1;
    a.met[1] = b.met[0] = true;
    diplomacy::DiplomaticRelations relations;
    relations.players[0] = &a;
    relations.players[1] = &b;
    relations.ever_alive_majors = {0, 1};
    relations.grievance_decay_rate = 4;
    relations.ChangeGrievanceScore(0, 1, 11, 0);
    w.manager.relations = &relations;
    session.rules.grievances = {7, -5, 0};
    session.players[0].favor = 10;
    session.definitions = {{2, 102}, {16, 116}, {7, 107}};
    session.Initialize(&congress);
    std::vector<congress::Signal> signals;
    session.signal = [&](auto signal, int) { signals.push_back(signal); };
    s.phases.insert(s.phases.begin(), {TurnPhase::simultaneous, C::regular,
                                      TurnSegment{C::regular, false, false, false, 60, 0, 0}});
    s.Update(f);
    check(a.GetGrievancesFromPlayer(1, relations) == 7 &&
          b.GetGrievancesFromPlayer(0, relations) == -7 &&
          session.CalculateGrievancesFavor(1) == -1 && session.CalculateGrievancesFavor(0) == 0,
          "grievance decay precedes Congress and preserves direction");
    check(emissions.first_resource_turn == 120 && session.players[0].this_co2 == 2 &&
          session.players[0].last_co2 == 0 && session.average_last_co2 == 1 &&
          session.CalculateCO2Favor(0) == -1 && session.CalculateCO2Favor(1) == 0,
          "unit consumption reaches Congress before favor awards");
    check(session.current_turn == 121 && session.last_regular == 121 &&
          session.alive_majors == w.majors && session.players[0].entering_favor == 11 &&
          session.players[1].entering_favor == 4 && w.favor.empty() && !w.discussion_checks,
          "world accrues live favor before taking the ballot snapshot");
    check(signals == std::vector<congress::Signal>{regular_start, regular_ready} &&
          s.active_count == 2 && session.resolutions.size() == 2 && w.manager.gameplay.calls == 3,
          "regular session draws use world gameplay RNG");
    Activation local;
    f.managers[0] = &local.manager;
    struct Events final : NotificationEffects, player_operations::Effects {
        std::function<void(int)> refresh;
        void Added(int, const Notification&) override {}
        void Activated(int, const Notification&, bool) override {}
        void Dismissed(int, const Notification&) override {}
        void LocalBlockingChanged(int, int) override {}
        void ReportOperation(int, unsigned) override {}
        void UpdateEndTurnBlockingState(int player) override { refresh(player); }
    } events;
    events.refresh = [&](int id) { s.UpdateEndTurnBlockingState(id, f); };
    NotificationManager notices;
    DecisionSources sources{.congress = &session, .sessions = &congress};
    TurnNotifications binding{notices, events};
    binding.decisions = {.player = 0, .turn = s.turn, .human = true, .sources = &sources};
    binding.update.configured_human = true;
    f.notifications[0] = &binding;
    std::vector<unsigned> requests;
    session.notify = [&](int player, unsigned type) {
        check(player == 0 && local.steps.back() == ActivationStep::activation_signal,
              "Congress notification inside player activation");
        f.trace.push_back("activate " + std::to_string(player));
        requests.push_back(type);
        auto record = notices.Create({DecisionType(type), 3, false}, binding.decisions,
                                     binding.update, {.automatic = false});
        notices.Send(std::move(record), true, binding.decisions, binding.update, events);
    };
    s.DoTurnActivate(0, f);
    s.players[0].needs_activation_event = true;
    s.DoTurnActivate(0, f);
    check(requests == std::vector<unsigned>{0x3b627e38, 0x3b627e38} && local.scores == 1 &&
          w.manager.gameplay.calls == 3, "first and repeat Congress activations request external votes");
    f.managers[0] = nullptr;
    session.notify = {};
    s.UpdateEndTurnBlockingState(0, f);
    check(notices.players[0].records.size() == 1 && unsigned(s.players[0].blocking_state) == 0xb8251565,
          "one live decision blocks both activations");
    auto& voter = session.players.at(0);
    player_operations::Congress state{congress, s.turn, voter.last_considered, voter.completed_turn};
    player_operations::Registry registry;
    player_operations::Manager orders{registry, events, 0, true, false, true, false};
    orders.congress = &state;
    player_operations::Request request;
    using enum player_operations::Operation;
    namespace key = player_operations::key;
    check(orders.MakeRequest(resolution_vote, {{key::votes, 2u}, {key::selection, 1u},
          {key::option, 1u}, {key::resolution, unsigned(session.resolutions[0].type)}}, request),
          "external resolution vote request");
    orders.Process(request);
    check(voter.favor == 1 && session.resolutions[0].target->chosen[0] == 0 &&
          unsigned(s.players[0].blocking_state) == 0xb8251565, "vote charged before ballot completion");
    check(orders.MakeRequest(submit_turn, {}, request), "external completion request");
    orders.Process(request);
    check(voter.completed_turn == s.turn && !s.players[0].blocking_state &&
          notices.players[0].records.empty() && w.manager.gameplay.calls == 3,
          "submit operation expires the pending ballot without consuming RNG");
    f.notifications[0] = nullptr;
    f.complete(0);
    f.complete(1);
    check(s.phase == 1 && s.GetCurrentTurnSegment() == TurnSegment::single_player &&
          session.segment == s.GetCurrentTurnSegment() && s.ActivePlayer() == 0 &&
          std::ranges::count(signals, resolved) == 2 && std::ranges::count(signals, closed) == 1,
          "resolve before reporting Congress closure at the next segment");
    session.Uninitialize();
}

void test_phase_catalog() {
    using namespace c6;
    Processor s;
    TurnSegment segment{7, false, true, false, -3, 8, 11};
    check(!segment.GetName() && segment.GetTurnSegmentTypeHash() == 7 &&
          !segment.IsAllowStrategicCommands() && segment.IsAllowTacticalCommands() &&
          !segment.IsAllowTurnUnready() && segment.GetTimeLimit_Base() == -3 &&
          segment.GetTimeLimit_PerCity() == 8 && segment.GetTimeLimit_PerUnit() == 11, "segment fields");
    segment.name = "Later";
    TurnPhase later{TurnPhase::dynamic, 13, segment, 4, 1};
    TurnPhase earlier{TurnPhase::sequential, 5, TurnSegment{5}, 4, -1};
    earlier.segment->name = "";
    const TurnPhase rows[]{later, {}, earlier, {TurnPhase::simultaneous, 6, {}, 4, 0}};
    check(later.GetActiveSegmentTypeHash() == 13 && later.GetTurnPhaseTypeHash() == 4 &&
          later.GetTurnModeHash() == TurnPhase::dynamic && later.GetPhaseOrder() == 1 &&
          later.GetActiveSegment() == &*later.segment, "phase fields");
    s.InitializeTurnPhaseData(rows, 4);
    check(s.phases.size() == 3 && s.phases[0] == earlier && s.phases[2] == later &&
          !s.GetPhaseName() && s.IsCurrentTurnSegment(UINT32_MAX), "selection and signed sort");
    s.phase = 0;
    check(s.GetPhaseName() && !*s.GetPhaseName() && s.IsCurrentTurnSegment(5), "present empty name");
    s.phase = 1;
    check(!s.GetPhaseName() && s.IsCurrentTurnSegment(UINT32_MAX), "segment unresolved");
    s.phase = 2;
    check(std::string_view(s.GetPhaseName()) == "Later" && s.IsCurrentTurnSegment(7) &&
          !s.IsCurrentTurnSegment(13), "resolved segment controls identity");
    s.phase = -1;
    s.InitializeTurnPhaseData(rows, 98);
    check(s.phases.empty(), "no matching rows clears previous phases");

    PhaseFixture f;
    auto& local = f.state;
    local.hotseat = true;
    using C = world::Congress;
    auto congress = [](std::uint32_t type, Id order) {
        return TurnPhase{TurnPhase::sequential, type, TurnSegment{type, false, false, false},
                         TurnPhase::local, order};
    };
    const TurnPhase phases[]{congress(C::resolution, 3), later, congress(C::special, 2),
                             {}, congress(C::regular, 1)};
    local.InitializeTurnPhaseData(phases, TurnPhase::local);
    local.segments.indices = {{TurnSegment::single_player, 0}, {C::regular, 1},
                              {C::special, 2}, {C::resolution, 3}};
    local.segments.disabled = {false, true, false, true};
    local.Update(f);
    check(local.phases.size() == 4 && local.IsCurrentTurnSegment(TurnSegment::single_player) &&
          local.phases[1].segment_type == C::regular && local.phases[3].segment_type == C::resolution,
          "local setup puts normal play ahead of the three Congress segments");
    local.Update(f);
    f.complete(0);
    f.complete(1);
    check(local.phase == 2 && local.IsCurrentTurnSegment(C::special) && local.active_count == 1 &&
          local.local_player == 0,
          "configured local Congress skips disabled segment and retains sequential activation");
}

void test_phase_definitions() {
    using namespace c6;
    PhaseFixture f;
    auto& s = f.state;
    s.phase = 3;
    s.BeginPhaseTurn();
    check(!s.GetCurrentPhaseDefinition() && s.GetCurrentTurnSegment() == 0xffffffffu &&
          s.GetPhaseTurnMode() == TurnPhase::sequential && !s.CalcPhaseTimeLimit(f) &&
          s.IsAllowStrategicCommands(1) && s.IsAllowTacticalCommands(1) && s.IsAllowTurnUnready(1),
          "unset phase defaults");
    s.phase = 0;
    check(&s.GetTurnPhases() == &s.phases && s.GetCurrentPhaseDefinition() == &s.phases[0] &&
          s.GetCurrentTurnSegment() == TurnSegment::single_player && !s.HasDynamicTurnPhases(),
          "current segment definition");
    s.players[2] = npc;
    s.players[2].major = true;
    s.players[3] = human;
    s.players[3].major = false;
    check(s.CalcPhaseTimeLimit(f) == 30 + 40 + 35 + 30 &&
          f.blockers == std::vector<unsigned>{0xa0064eea, 0x57bcfe42, 0x86bfebd1, 0xa0064eea},
          "independent maxima and one blocker allowance");
    s.phases[0].segment = TurnSegment{9, false, false, false, -10, 1, 2};
    f.blockers.clear();
    check(!s.IsAllowStrategicCommands(1) && !s.IsAllowTacticalCommands(1) &&
          !s.IsAllowTurnUnready(1) && s.CalcPhaseTimeLimit(f) == 8 && f.blockers.empty(),
          "phase permissions and no strategic allowance");
    s.phases[0].segment.reset();
    check(s.GetCurrentTurnSegment() == 0xffffffffu && !s.CalcPhaseTimeLimit(f) &&
          s.IsAllowStrategicCommands(0) && s.IsAllowTacticalCommands(0) && s.IsAllowTurnUnready(0),
          "unresolved segment defaults");
    s.EndPhaseTurn();
    check(s.phase == -1, "round end reset");
}

void test_phase_activation() {
    using namespace c6;
    PhaseFixture f;
    auto& s = f.state;
    s.phases[0].mode = TurnPhase::dynamic;
    s.players[0].needs_activation = s.players[1].needs_activation = true;
    s.alive_order = {1, 0};
    s.ActivatePlayersAtTurnStart(f);
    check(s.HasDynamicTurnPhases() && f.wars == std::vector<Id>{1, 0} &&
          s.players[0].IsSimultaneousTurns(s.GetPhaseTurnMode()) &&
          !s.players[1].IsSimultaneousTurns(s.GetPhaseTurnMode()) &&
          !npc.IsSimultaneousTurns(TurnPhase::simultaneous) &&
          s.players[0].active && s.players[1].active && s.active_count == 2,
          "dynamic mode activates peaceful humans and one sequential player");
    s.SetSimultaneousTurns(0, true, f);
    s.SetSimultaneousTurns(0, false, f);
    check(f.notices == std::vector<std::pair<Id, unsigned>>{{0, 0x2f25b411}, {0, 0x798f27ff}},
          "notify on dynamic transition only");
    PhaseFixture g;
    auto& t = g.state;
    t.phase = 0;
    t.phases[0].mode = TurnPhase::simultaneous;
    std::swap(t.turn_order[0], t.turn_order[1]);
    t.players[1].needs_activation = true;
    check(t.players[1].NeedsSimultaneousActivate(true) &&
          !t.players[1].NeedsSimultaneousActivate(false) && !t.players[0].NeedsSimultaneousActivate(true),
          "simultaneous activation requires both predicates");
    t.BeginPhase(29, g);
    check(g.begun.front().first == 29 && g.reports[0].player == 1 && g.reports[1].player == 0 &&
          !t.players[1].NeedsSimultaneousActivate(true), "begin phase activation order");
    PhaseFixture n;
    n.state.network_multiplayer = true;
    n.state.players[62] = npc;
    n.state.players[0].needs_activation = n.state.players[62].needs_activation = true;
    check(!n.state.ActivateNextPlayer(n) && n.state.ActivePlayer() == 62 && n.state.phase == -1,
          "network nonhuman priority precedes phase traversal");
}

void test_phase_progression() {
    using namespace c6;
    PhaseFixture f;
    auto& s = f.state;
    constexpr auto regular = world::Congress::regular, special = world::Congress::special;
    s.phases.push_back({TurnPhase::simultaneous, special, TurnSegment{special}});
    s.phases.push_back({TurnPhase::simultaneous, regular, TurnSegment{regular, false, false, false, 60, 0, 0}});
    s.segments.indices[special] = 1;
    s.segments.indices[regular] = 2;
    s.segments.disabled = {false, true, false};
    s.Update(f);
    check(s.GetPhaseTimeLimit() == 135 && f.begun.front().first == 0xffffffffu,
          "phase limit set at round start");
    s.Update(f);
    f.complete(0);
    f.complete(1);
    check(s.phase == 2 && s.active_count == 2 && s.GetPhaseTimeLimit() == 60 &&
          s.last_valid_phase == TurnSegment::single_player && f.begun.back().first == s.last_valid_phase &&
          f.ended == std::vector<Id>{0}, "skip disabled segment and begin both human turns");
    // The scheduler enters the new phase immediately. The still-active sender
    // also causes the completion message to run its second update.
    check(s.players[0].phase_updates == 2 && s.players[1].phase_updates == 2,
          "both humans receive the phase transition and message updates");
    f.complete(1);
    check(s.ActivePlayer() == 0, "remaining simultaneous player stays active");
    f.complete(0);
    check(s.IsNewTurn() && s.last_valid_phase == regular && f.ended == std::vector<Id>{0, 2} &&
          s.phase == -1, "last phase exhausted and round ended");
    PhaseFixture g;
    auto& t = g.state;
    bool changed = false;
    check(t.ActivateNextTurnPhase(changed, g) && changed && t.phase == 0, "initial traversal");
    g.unready = 0;
    check(t.ActivateNextTurnPhase(changed, g) && !changed && t.players[0].active &&
          g.ended.empty(), "tactical automation retains phase");
    t.players[0].active = false;
    t.active_count = 0;
    t.players[0].automation_processed = true;
    t.players[1].turn_complete = true;
    t.DoAutomation(g);
    check(t.players[1].automation_processed, "automation advances past processed slot");
    check(!t.ActivateNextTurnPhase(changed, g) && changed && t.phase == 0,
          "exhaustion retains phase until end turn");
}

void test_phase_reports() {
    using enum c6::RoundReport::Type;
    struct PhaseHost final : Fixture {
        void EndPhase(Id phase) override {
            check(rounds.size() == 2, "phase end report preceded signal");
            Fixture::EndPhase(phase);
        }
    } f;
    auto& s = f.state;
    check(!s.IsTurnProcessing() && !s.NeedsUpdate() && s.GetCurrentPhase() == -1 &&
          !s.AnyNeedTurnActivate(), "initial round state");
    s.SetNeedsUpdate(true);
    check(s.NeedsUpdate(), "update flag write");
    s.SetNeedsUpdate(false);
    s.new_game = false;
    s.phase = 0;
    s.players[0].phase_updates = 5;
    s.players[9].human = true;
    s.players[9].phase_updates = 7;
    s.BeginPlayerPhase(f);
    check(s.AnyNeedTurnActivate() && s.players[0].needs_activation &&
          !s.players[9].needs_activation && !s.players[62].needs_activation &&
          !s.players[0].phase_updates && !s.players[9].phase_updates,
          "begin phase must request only living humans and clear all counters");
    s.EndPlayerPhase(f);
    check(f.trace.empty(), "player phase report sent a signal");
    s.EndPhase(f);
    check(f.trace == std::vector<std::string>{"end phase"} &&
          f.rounds == std::vector<c6::RoundReport>{{begin_phase, 0}, {end_phase, 0}, {end_phase, 0}},
          "phase end signal and report");
    Fixture g;
    g.state.BeginTurn(g);
    check(g.rounds == std::vector<c6::RoundReport>{{upcoming_turn, 1}, {begin_turn, 1}, {begin_phase, 0}},
          "round begin report before phase report");
}

void test_end_broadcast() {
    using namespace c6;
    using enum RoundReport::Type;
    struct Host final : Fixture {
        void EndPlayerTurn(Id id) override {
            check(timer_started && state.phase == 0 && state.IsTurnProcessing() &&
                  state.NeedsTurnAdvance(), "end callbacks require old phase, flags and timer");
            Fixture::EndPlayerTurn(id);
            if (id == 0) {
                state.players[1].alive = false;
                state.players[62].valid = false;
                ai_turn_time += 3;
            }
        }
        void ReportRound(RoundReport report) override {
            if (report.type == timing) {
                check(!GetAccumulatedTurnTime() && outbox.empty() && state.phase == 0,
                      "timing must follow AI reset and precede broadcast and phase reset");
                state.local_player = 7;
            } else if (report.type == end_turn) {
                check(outbox.size() == 1 && state.GetCurrentPhase() == -1 &&
                      !state.autoplay.end_turn_signaled, "end report order");
            }
            Fixture::ReportRound(report);
        }
        void BroadcastGameTurnComplete(GameTurnComplete message) override {
            check(state.GetCurrentPhase() == 0 && rounds.back().type == timing,
                  "broadcast timing");
            Fixture::BroadcastGameTurnComplete(message);
        }
        void EndWorldTurn(Id turn) override {
            check(rounds.back().type == end_turn && !state.autoplay.end_turn_signaled,
                  "end signal order");
            Fixture::EndWorldTurn(turn);
        }
    } f;
    const GameTurnComplete test{-1};
    check(test.player == -1 && !test.GetUnreadiesTurn() && test.type == 0x1bdb4f5c &&
          test.name == "GameTurnComplete",
          "completion metadata or sender");
    f.ai_turn_time = 0x100000004ULL;
    check(f.GetAccumulatedTurnTime() == 0x100000004ULL, "AI time truncated on read");
    f.ResetAccumulatedTurnTime();
    check(f.GetAccumulatedTurnTime() == 0, "reset AI time");
    auto& s = f.state;
    s.phase = 0;
    s.new_game = false;
    s.local_player = 1;
    s.turn = 6;
    f.seconds = 0.12575;
    f.ai_turn_time = 0x1fffffffeULL;
    s.EndTurn(f);
    check(f.trace == std::vector<std::string>{"end 0", "end 63", "end world 6"} &&
          f.rounds == std::vector<RoundReport>{{timing, 125, 1}, {end_turn, 6}} &&
          f.outbox.size() == 1 && f.outbox.front().player == 7 && s.autoplay.end_turn_signaled,
          "live valid and alive filters, low timing words or late local-player lookup");
    const auto ended = s;
    f.outbox.front().Execute(s, f);
    check(s == ended && f.trace.back() == "end world 6", "outbound completion advanced the round");

    Fixture g;
    auto& t = g.state;
    t.players.fill({});
    t.phase = 4;
    g.seconds = 4294967.2975;
    t.EndPlayerTurns(g);
    check(g.outbox.size() == 1 && g.outbox[0].player == -1 && t.phase == 4 &&
          !t.IsTurnProcessing() && g.rounds == std::vector<RoundReport>{{timing, 1, 0}},
          "empty roster or no local sender suppressed the player-end broadcast");
    g.seconds = -1;
    g.ai_turn_time = 1;
    try {
        t.EndPlayerTurns(g);
        throw std::runtime_error("negative timing accepted");
    } catch (const std::invalid_argument&) {}
    check(g.ai_turn_time == 1 && g.outbox.size() == 1, "invalid timing reset or broadcast");
}

void test_scheduler_boundaries() {
    using enum c6::RoundReport::Type;
    struct Host final : Fixture {
        std::vector<Id> waits;
        void WaitForJobs() override { waits.push_back(state.ActivePlayer()); }
        void BeginPlayerTurn(Id id) override {
            check(rounds.size() == 1 && rounds.front().type == upcoming_turn &&
                  rounds.front().first == 8 && state.turn == 7,
                  "the preview precedes player upkeep on the old turn");
            Fixture::BeginPlayerTurn(id);
        }
    } f;
    auto& s = f.state;
    s.players[62] = s.players[63] = {};
    s.turn = 7;
    s.advance_turn = s.turn_complete = true;
    s.Update(f);
    check(f.waits.empty() && s.turn == 8 && s.ActivePlayer() == 0,
          "initial human selection yields before waiting for jobs");
    s.players[0].turn_complete = true;
    s.Update(f);
    check(f.waits == std::vector<Id>{1} && s.players[1].turn_updates == 0,
          "jobs run after the handoff and before the next activation update");
    s.players[1].turn_complete = true;
    s.Update(f);
    check(f.waits == std::vector<Id>{1, -1} && s.IsNewTurn() && !s.autoplay.end_turn_signaled,
          "end of round waits for jobs and consumes the autoplay signal");

    Fixture empty;
    auto& e = empty.state;
    e.new_game = false;
    e.phase = 0;
    e.players.fill({});
    e.players[1].valid = true;
    e.players[1].active = e.players[1].turn_complete = true;
    e.active_count = 1;
    e.Update(empty);
    check(e.active_count == 0 && empty.outbox.empty() && !e.IsNewTurn(),
          "after the final major is defeated there is no end-turn broadcast");

    Fixture player;
    auto& p = player.state;
    p.players[0].turn_updates = 3;
    p.players[2].blocking_state = 32;
    p.players[2].turn_complete = true;
    p.players[3].valid = true;
    p.players[3].blocking_state = 24;
    p.BeginPlayerTurns(player);
    check(player.trace.size() == 4 && player.rounds.empty() && p.players[0].turn_updates == 0 &&
          p.players[2].blocking_state == 32 && !p.players[2].turn_complete &&
          p.players[3].blocking_state == 0, "all slot flags reset, valid blockers only, living upkeep");
}

void test_autoplay_update() {
    Fixture f;
    auto& s = f.state;
    s.local_player = 0;
    s.autoplay.SetActive(true);
    s.autoplay.SetTurns(1);
    s.autoplay.SetObserveAsPlayer(1);
    s.Update(f);
    check(!s.players[0].human && s.players[0].active && !s.autoplay.pending_change &&
          s.autoplay.active && s.NeedsUpdate() && s.players[0].ai_updates == 0,
          "exit check applies pending autoplay after activation and before AI work");
    s.Update(f);
    check(s.autoplay.active && !s.players[0].human && s.players[0].ai_updates > 0 &&
          s.local_player == -1 && s.local_observer == 1 && !s.NeedsUpdate(),
          "autoplay switches to AI before selecting players to update");
}

void test_autoplay_end() {
    Fixture f;
    auto& a = f.state.autoplay;
    a.SetActive(false);
    check(!a.pending_change, "unchanged autoplay");
    a.SetActive(true);
    check(!a.active && a.pending_state && a.pending_change, "autoplay must request a transition");
    a.EndTurn(f);
    check(a.end_turn_signaled && !f.autoplay_calls, "inactive autoplay invoked script");
    for (int turns : {-1, 0, 1, 2}) {
        a = {.active = true, .turns = turns};
        a.EndTurn(f);
        check(a.active && a.end_turn_signaled && a.turns == (turns < 1 ? turns : turns - 1) &&
              a.pending_change == (turns == 0 || turns == 1) && !a.pending_state,
              "autoplay countdown or pending state");
    }
    a = {.active = true, .turns = -1};
    f.stop_autoplay = true;
    a.EndTurn(f);
    check(f.autoplay_calls == 5 && a.pending_change && !a.pending_state && a.turns == -1,
          "script can stop indefinite autoplay");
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
    state.players[1].needs_activation = true;
    reject([&] { state.EndTurn(f); });
    state.players[1].needs_activation = false;
    state.turn = std::numeric_limits<std::int32_t>::max();
    state.EndTurn(f);
    check(state.IsNewTurn() && state.phase == -1 && state.local_player == -1,
          "EndTurn must yield before increment");
    f.rounds.clear();
    state.Update(f);
    using enum c6::RoundReport::Type;
    constexpr auto first = std::numeric_limits<Id>::min();
    check(state.turn == first && state.players[1].active &&
          f.rounds == std::vector<c6::RoundReport>{{upcoming_turn, first}, {begin_turn, first},
                                                   {begin_phase, 0}},
          "turn increment and both reports wrap in the native word width");
}

void trace_boundary(std::ostream& trace, const Processor& state, Id pass, Id target, bool pending,
                    bool processing, bool ready, Id sender) {
    const auto& player = state.players[target];
    trace << pass << ' ' << state.turn << ' ' << state.phase << ' '
          << state.local_player << ' ' << pending << ' ' << state.needs_update
          << ' ' << state.advance_turn << ' ' << processing << ' '
          << state.turn_complete << ' ' << state.IsNewTurn() << ' '
          << target << ' ' << player.human << ' ' << player.active << ' '
          << player.IsTurnActiveComplete() << ' ' << ready << ' '
          << sender << ' ' << (pending ? state.players.at(sender).ai_updates : 0) << '\n';
}

void trace_driver(std::ostream& trace) {
    c6::GameSession session;
    const auto submit = [&](const std::string& line) {
        std::istringstream input(line);
        std::ostringstream output;
        c6::game_command(input, output, session);
    };
    for (auto line : {"setup 11 22 33", "city 9 1 3839", "city 6 1 0", "hotseat 9 6", "step", "step"})
        submit(line);
    const auto& state = session.turns();
    for (int round = 1; round <= 6; ++round) {
        for (Id owner : {0, 1}) {
            check(session.ready(owner), "live driver lost decision");
            if (round == 1) {
                submit("research " + std::to_string(owner) + " 0");
                submit("civic " + std::to_string(owner) + " 0");
            }
            submit("end " + std::to_string(owner));
            const auto target = 1 - owner;
            for (Id pass = 0;; ++pass) {
                check(pass <= 32, "live driver did not progress");
                const auto pending = session.pending();
                trace_boundary(trace, state, pass, target, pending != -1, session.processing(),
                               session.ready(target), pending);
                if (session.ready(target)) break;
                const auto active = state.ActivePlayer();
                if (pending == -1 && (active == 62 || active == 63))
                    submit("end " + std::to_string(active));
                else submit("step");
            }
        }
    }
}

void trace_handoffs(std::ostream& trace, bool restore) {
    QueuedTurns f;
    auto& state = f.state;
    state.Update(f);
    state.Update(f);
    for (int round = 1; round <= 6; ++round) {
        for (Id owner : {0, 1}) {
            check(f.context.PlayerDecisionReady(owner),
                  "human turn did not become ready");
            if (restore) {
                const auto saved = state;
                restore_decision(saved, f);
                check(f.context.PlayerDecisionReady(owner), "restored human lost readiness");
            }
            f.complete(owner);
            const Id target = 1 - owner;
            for (int pass = 0;; ++pass) {
                check(pass <= 32, "fixture did not progress");
                const bool pending = f.context.HasPendingMessages();
                const bool ready = f.context.PlayerDecisionReady(target);
                trace_boundary(trace, state, pass, target, pending, state.IsAiProcessing(f), ready, f.pending);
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
            std::ostringstream uninterrupted, restored, live;
            trace_handoffs(uninterrupted, false);
            trace_handoffs(restored, true);
            check(uninterrupted.str() == restored.str(), "reload changed handoff observations");
            trace_driver(live);
            check(live.str() == uninterrupted.str(), "live gameplay changed handoff observations");
            std::cout << live.str();
            return 0;
        }
        check(argc == 1, "expected no arguments or --trace");
        test_world_great_people();
        test_live_map_turn();
        test_world_heroes();
        test_world_dispatch();
        test_pantheon_rotation();
        test_world_quests();
        test_event_choice();
        test_volcanoes();
        test_reactor_timing();
        test_bound_sea_level();
        test_random_events();
        test_weather_turn();
        test_world_capabilities();
        test_congress();
        test_turn_manager_constructor();
        test_influence_map();
        test_visibility_deactivation();
        test_player_activation();
        test_activation_events();
        test_defeated_active_player();
        test_completion_delivery();
        test_player_end_manager();
        test_city_decisions();
        test_district_damage();
        test_city_healing();
        test_end_unit();
        test_end_improvement_damage();
        test_unit_environment();
        test_bound_fallout();
        test_bound_hero();
        test_live_hero();
        test_unit_lifetime();
        test_unit_waking();
        test_ai_scheduler();
        test_era_quest_trade();
        test_power_upkeep();
        test_managed_upkeep();
        test_unit_automation();
        test_live_unit_orders();
        test_unit_and_trade_upkeep();
        test_barbarian_activation();
        test_unit_resets();
        test_player_predicates();
        test_player_processor_stream();
        test_segment_stream();
        test_phase_processor_stream();
        test_processor_stream();
        test_initialize_post_load();
        test_restored_handoff();
        test_external_work();
        test_busy_diplomacy();
        test_action_configuration();
        test_turn_order_queries();
        test_player_time_limit();
        test_first_active_human();
        test_queued_readiness();
        test_handoffs();
        test_live_diplomacy();
        test_automation_queries();
        test_unready_message();
        test_session_messages();
        test_request_action();
        test_message_context();
        test_bound_notifications();
        test_player_selection();
        test_deactivation_diplomacy();
        test_unready_and_npc_done();
        test_phase_automation_and_upkeep();
        test_bound_emergency();
        test_bound_congress();
        test_phase_catalog();
        test_phase_definitions();
        test_phase_activation();
        test_phase_progression();
        test_phase_reports();
        test_end_broadcast();
        test_scheduler_boundaries();
        test_autoplay_update();
        test_autoplay_end();
        test_rejections_and_direct_end();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::AI::GlobalAi
// XP2 test 0x20f59a0
void test_0x20f59a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f59a0";
}
// XP2 test 0x20f6760
void test_0x20f6760() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f6760";
}
// XP2 test 0x20f6b10
void test_0x20f6b10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f6b10";
}
// XP2 test 0x20f9a10
void test_0x20f9a10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f9a10";
}
// XP2 test 0x20fa820
void test_0x20fa820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fa820";
}
// XP2 test 0x20faa70
void test_0x20faa70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20faa70";
}
// XP2 test 0x20fafb0
void test_0x20fafb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fafb0";
}
// XP2 test 0x20f9a30
void test_0x20f9a30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f9a30";
}
// XP2 test 0x20fafc0
void test_0x20fafc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fafc0";
}
// XP2 test 0x20faff0
void test_0x20faff0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20faff0";
}
// XP2 test 0x1fe5720
void test_0x1fe5720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe5720";
}
// XP2 test 0x2020cb0
void test_0x2020cb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2020cb0";
}
// XP2 test 0x2020e80
void test_0x2020e80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2020e80";
}
// XP2 test 0x20fb020
void test_0x20fb020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb020";
}
// XP2 test 0x20fb070
void test_0x20fb070() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb070";
}
// XP2 test 0x20faa30
void test_0x20faa30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20faa30";
}
// XP2 test 0x20fb0c0
void test_0x20fb0c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb0c0";
}
// XP2 test 0x21c14b0
void test_0x21c14b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c14b0";
}
// XP2 test 0x203af60
void test_0x203af60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203af60";
}
// XP2 test 0x28e1440
void test_0x28e1440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28e1440";
}
// XP2 test 0x21c1230
void test_0x21c1230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21c1230";
}
// XP2 test 0x201cd20
void test_0x201cd20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x201cd20";
}
// XP2 test 0x1fcc610
void test_0x1fcc610() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcc610";
}
// XP2 test 0x2096830
void test_0x2096830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2096830";
}
// XP2 test 0x2037ae0
void test_0x2037ae0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2037ae0";
}
// XP2 test 0x21664a0
void test_0x21664a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21664a0";
}
// XP2 test 0x21dd450
void test_0x21dd450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dd450";
}
// XP2 test 0x208e540
void test_0x208e540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x208e540";
}
// XP2 test 0x2127fd0
void test_0x2127fd0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127fd0";
}
// XP2 test 0x1fcc8e0
void test_0x1fcc8e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcc8e0";
}
// XP2 test 0x20fb0d0
void test_0x20fb0d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb0d0";
}
// XP2 test 0x20fb0f0
void test_0x20fb0f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb0f0";
}
// XP2 test 0x20fb190
void test_0x20fb190() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb190";
}
// XP2 test 0x21272d0
void test_0x21272d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21272d0";
}
// XP2 test 0x203a900
void test_0x203a900() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203a900";
}
// XP2 test 0x203a910
void test_0x203a910() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203a910";
}
// XP2 test 0x2127340
void test_0x2127340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127340";
}
// XP2 test 0x203a920
void test_0x203a920() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203a920";
}
// XP2 test 0x203a930
void test_0x203a930() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x203a930";
}
// XP2 test 0x218a100
void test_0x218a100() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x218a100";
}
// XP2 test 0x21ddad0
void test_0x21ddad0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21ddad0";
}
// XP2 test 0x1fcc340
void test_0x1fcc340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fcc340";
}
// XP2 test 0x2126540
void test_0x2126540() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2126540";
}
// XP2 test 0x2126550
void test_0x2126550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2126550";
}
// XP2 test 0x21272e0
void test_0x21272e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21272e0";
}
// XP2 test 0x206e310
void test_0x206e310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x206e310";
}
// XP2 test 0x206e320
void test_0x206e320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x206e320";
}
// XP2 test 0x2126570
void test_0x2126570() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2126570";
}
// XP2 test 0x2127330
void test_0x2127330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127330";
}
// XP2 test 0x214f650
void test_0x214f650() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x214f650";
}
// XP2 test 0x2127310
void test_0x2127310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127310";
}
// XP2 test 0x2127320
void test_0x2127320() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127320";
}
// XP2 test 0x214f640
void test_0x214f640() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x214f640";
}
// XP2 test 0x21272f0
void test_0x21272f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21272f0";
}
// XP2 test 0x2126560
void test_0x2126560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2126560";
}
// XP2 test 0x215aa00
void test_0x215aa00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x215aa00";
}
// XP2 test 0x20a8a90
void test_0x20a8a90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20a8a90";
}
// XP2 test 0x215a9f0
void test_0x215a9f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x215a9f0";
}
// XP2 test 0x214f620
void test_0x214f620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x214f620";
}
// XP2 test 0x214f630
void test_0x214f630() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x214f630";
}
// XP2 test 0x2127300
void test_0x2127300() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127300";
}
// XP2 test 0x21dd530
void test_0x21dd530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21dd530";
}
// XP2 test 0x1fe4270
void test_0x1fe4270() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe4270";
}
// XP2 test 0x20b9ee0
void test_0x20b9ee0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20b9ee0";
}
// XP2 test 0x2183450
void test_0x2183450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2183450";
}
// XP2 test 0x208ebb0
void test_0x208ebb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x208ebb0";
}
// XP2 test 0x21d5230
void test_0x21d5230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5230";
}
// XP2 test 0x2127d20
void test_0x2127d20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2127d20";
}
// XP2 test 0x21d6210
void test_0x21d6210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6210";
}
// XP2 test 0x21d6220
void test_0x21d6220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6220";
}
// XP2 test 0x21d5700
void test_0x21d5700() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5700";
}
// XP2 test 0x2118e40
void test_0x2118e40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2118e40";
}
// XP2 test 0x2118f90
void test_0x2118f90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2118f90";
}
// XP2 test 0x21d5d60
void test_0x21d5d60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d5d60";
}
// XP2 test 0x21d6310
void test_0x21d6310() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d6310";
}
// XP2 test 0x1fe2740
void test_0x1fe2740() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x1fe2740";
}
// XP2 test 0x21d63b0
void test_0x21d63b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x21d63b0";
}
// XP2 test 0x20fb200
void test_0x20fb200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb200";
}
// XP2 test 0x20fb210
void test_0x20fb210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb210";
}
// XP2 test 0x20fb220
void test_0x20fb220() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb220";
}
// XP2 test 0x20fb230
void test_0x20fb230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb230";
}
// XP2 test 0x20fb240
void test_0x20fb240() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb240";
}
// XP2 test 0x20fb260
void test_0x20fb260() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20fb260";
}
// XP2 test 0x20f99d0
void test_0x20f99d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f99d0";
}
// XP2 test 0x20f42d0
void test_0x20f42d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f42d0";
}
// XP2 test 0x20f41d0
void test_0x20f41d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f41d0";
}
// XP2 test 0x20f9a40
void test_0x20f9a40() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f9a40";
}
// XP2 test 0x20f8560
void test_0x20f8560() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x20f8560";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnPhase
// XP2 test 0x2272e60
void test_0x2272e60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272e60";
}
// XP2 test 0x2281020
void test_0x2281020() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2281020";
}
// XP2 test 0x2281060
void test_0x2281060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2281060";
}
// XP2 test 0x23237a0
void test_0x23237a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x23237a0";
}
// XP2 test 0x2272f00
void test_0x2272f00() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272f00";
}
// XP2 test 0x230db30
void test_0x230db30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x230db30";
}
// XP2 test 0x221a6e0
void test_0x221a6e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221a6e0";
}
// XP2 test 0x2272f10
void test_0x2272f10() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272f10";
}
// XP2 test 0x221a720
void test_0x221a720() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221a720";
}
// XP2 test 0x2272f20
void test_0x2272f20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2272f20";
}
// XP2 test 0x221a7a0
void test_0x221a7a0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221a7a0";
}
// XP2 test 0x221a7e0
void test_0x221a7e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221a7e0";
}
// XP2 test 0x2323820
void test_0x2323820() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2323820";
}
// XP2 test 0x2323850
void test_0x2323850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2323850";
}
// XP2 test 0x231eb50
void test_0x231eb50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231eb50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TurnSegment
// XP2 test 0x2273130
void test_0x2273130() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273130";
}
// XP2 test 0x2281080
void test_0x2281080() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2281080";
}
// XP2 test 0x22810c0
void test_0x22810c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22810c0";
}
// XP2 test 0x2323810
void test_0x2323810() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2323810";
}
// XP2 test 0x22731b0
void test_0x22731b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22731b0";
}
// XP2 test 0x295d230
void test_0x295d230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x295d230";
}
// XP2 test 0x230de50
void test_0x230de50() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x230de50";
}
// XP2 test 0x230e380
void test_0x230e380() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x230e380";
}
// XP2 test 0x231ebb0
void test_0x231ebb0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231ebb0";
}
// XP2 test 0x22731c0
void test_0x22731c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22731c0";
}
// XP2 test 0x22731d0
void test_0x22731d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22731d0";
}
// XP2 test 0x22731e0
void test_0x22731e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22731e0";
}
// XP2 test 0x221a9d0
void test_0x221a9d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221a9d0";
}
// XP2 test 0x2a55bf0
void test_0x2a55bf0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a55bf0";
}
// XP2 test 0x221aa30
void test_0x221aa30() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221aa30";
}
// XP2 test 0x22731f0
void test_0x22731f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x22731f0";
}
// XP2 test 0x2273200
void test_0x2273200() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273200";
}
// XP2 test 0x2273210
void test_0x2273210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2273210";
}
// XP2 test 0x221aa90
void test_0x221aa90() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x221aa90";
}
// XP2 test 0x231eb80
void test_0x231eb80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x231eb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Autoplay::Manager
// XP2 test 0x2ca07b0
void test_0x2ca07b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ca07b0";
}
// XP2 test 0x2ca07c0
void test_0x2ca07c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ca07c0";
}
// XP2 test 0x2ca07d0
void test_0x2ca07d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ca07d0";
}
// XP2 test 0x2a26a20
void test_0x2a26a20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a26a20";
}
// XP2 test 0x28248f0
void test_0x28248f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x28248f0";
}
// XP2 test 0x2ca07e0
void test_0x2ca07e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ca07e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GameTurnComplete
// XP2 test 0x2d23360
void test_0x2d23360() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d23360";
}
// XP2 test 0x2d23330
void test_0x2d23330() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d23330";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnComplete
// XP2 test 0x2d280d0
void test_0x2d280d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d280d0";
}
// XP2 test 0x2d28060
void test_0x2d28060() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d28060";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerTurnUnready
// XP2 test 0x2d284c0
void test_0x2d284c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d284c0";
}
// XP2 test 0x2d28490
void test_0x2d28490() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2d28490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Phase::Processor
// XP2 test 0x2a54850
void test_0x2a54850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a54850";
}
// XP2 test 0x2a55340
void test_0x2a55340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a55340";
}
// XP2 test 0x2a553d0
void test_0x2a553d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2a553d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::TurnManager
// XP2 test 0x2ba0b20
void test_0x2ba0b20() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x2ba0b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<int, 1>::WeightedElement
// XP2 test 0x263ece0
void test_0x263ece0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x263ece0";
}
// XP2 test 0x263ee60
void test_0x263ee60() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x263ee60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold: outside stock tests
// XP2 test 0x2a56070
// DWARF xutility.h:799; eastl::move_backward<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
void test_2a56070() {
    throw "TODO: verify 0x2a56070";
}
// XP2 test 0x2a560c0
// DWARF memory.h:335; eastl::uninitialized_move_ptr<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
void test_2a560c0() {
    throw "TODO: verify 0x2a560c0";
}
// XP2 test 0x2a56150
// DWARF xutility.h:747; eastl::move_backward_generic_iterator<false, false>::do_move<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
void test_2a56150() {
    throw "TODO: verify 0x2a56150";
}
// XP2 test 0x2a56160
// DWARF xutility.h:722; eastl::move_backward_chooser<GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**>(GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**, GameCore::Definition::TurnPhase const**)
void test_2a56160() {
    throw "TODO: verify 0x2a56160";
}
// XP2 test 0x2a56170
// DWARF xutility.h:712; eastl::move_backward_impl<true, std::__1::random_access_iterator_tag>::do_move<GameCore::Definition::TurnPhase const*>(GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const* const*, GameCore::Definition::TurnPhase const**)
void test_2a56170() {
    throw "TODO: verify 0x2a56170";
}
#endif // XP2 scaffold: outside stock tests
