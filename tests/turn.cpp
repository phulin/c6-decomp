#include "c6/turn.hpp"

#include "c6/game.hpp"

#include <cstdint>
#include <iostream>
#include <limits>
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
struct Fixture final : c6::TurnEffects {
    Processor state;
    c6::Game game;
    std::vector<std::string> trace;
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

void test_player_predicates() {
    for (unsigned mask = 0; mask < 16; ++mask) {
        PlayerTurn p;
        p.alive = mask & 1;
        p.active = mask & 2;
        p.needs_activation = mask & 4;
        p.needs_activation_event = mask & 8;
        check(p.NeedsTurnActivate() == (mask == 5 || mask == 13), "activation candidate");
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
