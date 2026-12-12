#include "c6/skip_turn.hpp"

#include <iostream>
#include <stdexcept>

namespace {

using namespace c6::skip_turn;
using Type = EventType;

void Check(bool ok, const char* message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
}

struct Fixture : Effects {
    c6::movement::Unit unit;
    Operations ops;
    PathCache cache;
    Context ctx{3, UINT32_MAX - 1, 3, -1, 20, 17, 8, true, true, true, false,
                false, true, true, 1, 1};
    Manager manager{unit, ops, &cache, ctx, *this};
    std::vector<Event> events;
    std::optional<bool> script;
    int script_calls = 0;
    int aftermath = 0;
    bool fail_start = false;

    Fixture() {
        unit.formation = 7;
        unit.activity = awake;
        unit.base_moves = 2;
        unit.remaining_q8 = 512;
        cache.path.push_back({128, 3, 0, 4, 5});
        cache.location = {4, 5};
    }

    std::optional<bool> CanStartOperation(std::int32_t owner, std::int32_t id,
                                           std::int32_t operation_id) override {
        Check(owner == ctx.owner && id == static_cast<std::int32_t>(ctx.unit_id) &&
              operation_id == ctx.skip_id, "script arguments");
        ++script_calls;
        return script;
    }

    void Send(std::int32_t owner, c6::movement::Id id, Event event) override {
        Check(owner == ctx.owner && id == ctx.unit_id && !aftermath, "report identity and phase");
        Check(ops.queue.empty() == (event.type == Type::emptied), "queue at reporting");
        if (event.type == Type::activity) {
            Check(event.first == static_cast<std::int32_t>(unit.activity), "write before report");
        } else if (event.type == Type::inserted) {
            Check(ops.queue.front() == Node{ctx.skip_id, ctx.turn, unit.activity, ops.automation},
                  "node metadata");
        } else if (event.type == Type::emptied) {
            Check(!ops.timer && cache.path.empty() && cache.location == c6::PlotCoord{-9999, -9999},
                  "timer and cache cleared before empty report");
        } else if (event.type == Type::started && fail_start) {
            throw std::logic_error("subscriber failed");
        }
        events.push_back(event);
    }

    void ProcessPending() override {
        Check(!aftermath && !events.empty(), "diplomacy follows manager");
        ++aftermath;
    }

    void UpdateEndTurnBlockingState(std::int32_t owner) override {
        Check(owner == ctx.owner && aftermath == 1, "blocking follows diplomacy");
        ++aftermath;
    }
};

void Legality() {
    Fixture f;
    f.unit.remaining_q8 = 0;
    f.ops.fortify_turns = -1;
    Check(f.manager.HandlerCanStart(), "zero movement, negative fortification and equal count");
    f.ops.fortify_turns = 1;
    Check(!f.manager.HandlerCanStart(), "fortified human");
    f.ops.fortify_turns = 0;
    for (auto activity : {hold, c6::skip_turn::sleep, intercept}) {
        f.unit.activity = activity;
        Check(!f.manager.CanStart(true), "visible query still applies activity rules");
    }
    f.unit.activity = awake;
    f.ctx.friendly_count = UINT32_MAX;
    Check(!f.manager.HandlerCanStart(), "unsigned friendly count");
    f.ctx.unit_human = false;
    f.ops.fortify_turns = 3;
    f.unit.activity = hold;
    Check(f.manager.HandlerCanStart(), "nonhuman skips human restrictions");
    f.unit.activity = intercept;
    Check(!f.manager.HandlerCanStart(), "intercept applies to all");
    f.unit.activity = awake;
    f.ops.espionage_operation = -2;
    Check(!f.manager.HandlerCanStart(), "only -1 is inactive espionage");
}

void ManagerGates() {
    Fixture f;
    f.ops.timer = 1;
    Check(!f.manager.CanStart(true), "busy even for visibility");
    f.ops.timer = -1;
    f.ctx.tactical_commands = false;
    Check(!f.manager.CanStart(), "tactical phase");
    f.ctx.tactical_commands = true;
    f.ctx.turn_active = false;
    Check(!f.manager.CanStart(), "inactive owner");
    f.ctx.automation_player = f.ctx.owner;
    f.ctx.paused = true;
    Check(!f.manager.CanStart(), "paused human");
    f.ctx.disabled = true;
    Check(!f.manager.CanStart(true) && !f.script_calls, "disabled before script");
    f.ctx.disabled = false;
    Check(f.manager.CanStart(true), "visible bypass");
    f.ctx.player_human = false;
    Check(f.manager.CanStart(), "automation player, paused nonhuman");
    f.script = false;
    Check(!f.manager.CanStart(true), "script veto");
    f.script = true;
    f.ctx.has_plot = false;
    Check(!f.manager.CanStart() && f.script_calls == 4, "fallback plot after script");
    Check(f.manager.CanStart(false, true), "provided plot");
    Check(f.events.empty() && f.ops.queue.empty(), "query without insertion");
}

void Replacement() {
    Fixture f;
    f.unit.activity = operation;
    f.unit.remaining_q8 = 1;
    f.unit.attacks_remaining = 0;
    f.unit.eligible_to_heal = true;
    f.unit.needs_attention = true;
    f.ops.timer = 2;
    f.ops.queue.push_back({f.ctx.move_to_id, 19, hold, 4});
    Check(f.manager.Execute() == Result::started, "clear resets timer before activation");
    Check(f.events == std::vector<Event>{
        {Type::activity, 0, awake}, {Type::deactivated, 0, move_to_hash, 1}, {Type::emptied},
        {Type::inserted, 0, f.ctx.skip_id}, {Type::activity, 0, operation},
        {Type::started, skip_hash, 0}, {Type::activity, 0, hold},
        {Type::deactivated, 0, skip_hash, 0}, {Type::emptied}}, "ordered replacement events");
    Check(f.unit.activity == hold && f.ops.queue.empty() && f.ops.automation == -1 &&
          f.unit.remaining_q8 == 1 && !f.unit.attacks_remaining && f.unit.eligible_to_heal &&
          f.unit.needs_attention && !f.ops.fortify_turns && f.aftermath == 2,
          "hold without spending points or changing other unit state");
}

void ImmediateAndBusy() {
    Fixture f;
    f.unit.remaining_q8 = 0;
    f.ops.automation = 7;
    Check(f.manager.Execute() == Result::started && f.ops.automation == 7, "stationary activation");
    Check(f.events == std::vector<Event>{
        {Type::inserted, 0, f.ctx.skip_id}, {Type::activity, 0, hold},
        {Type::started, skip_hash, 0}, {Type::deactivated, 0, skip_hash, 0}, {Type::emptied}},
        "hold once, before start");
    Fixture busy;
    busy.ops.timer = 5;
    Check(busy.manager.Execute() == Result::busy && busy.ops.timer == 5 &&
          busy.ops.queue.size() == 1 && busy.cache.path.size() == 1 && !busy.script_calls &&
          busy.events.size() == 1 && busy.aftermath == 2, "busy leaves inserted node");
}

void FailedActivation() {
    Fixture f;
    f.script = false;
    Check(f.manager.Execute() == Result::rejected_removed && f.aftermath == 2 &&
          f.unit.activity == awake && f.ops.queue.empty(), "unmoved veto removes node");
    Check(f.events == std::vector<Event>{{Type::inserted, 0, f.ctx.skip_id},
        {Type::deactivated, 0, skip_hash, 1}, {Type::emptied}}, "ready on failed start");

    Fixture moved;
    moved.unit.remaining_q8--;
    moved.ctx.disabled = true;
    moved.ops.automation = 2;
    Check(moved.manager.Execute() == Result::rejected_retained && moved.aftermath == 2 &&
          moved.ops.queue.size() == 1 && moved.cache.path.size() == 1, "retain after moving");
    ++moved.ctx.turn;
    moved.aftermath = 0;
    Check(moved.manager.Activate() == Result::rejected_removed && moved.ops.queue.empty() &&
          moved.events.at(1).second == 0 && !moved.aftermath, "old rejection, automated unit");
}

void Limits() {
    for (int scenario = 0; scenario < 4; ++scenario) {
        Fixture f;
        f.unit.activity = operation;
        if (scenario) {
            f.ops.queue.push_back({scenario == 1 ? 99 : f.ctx.move_to_id, 0, awake, -1});
        }
        if (scenario == 2) {
            f.ops.queue.push_back({f.ctx.skip_id, 0, awake, -1});
        }
        f.ops.needs_movement_completion = scenario == 3;
        const auto queue = f.ops.queue;
        try {
            f.manager.Execute();
            Check(false, "unsupported input accepted");
        } catch (const std::invalid_argument&) {
            Check(f.events.empty() && f.unit.activity == operation && f.ops.queue == queue &&
                  f.cache.path.size() == 1 && !f.aftermath, "reject before changes");
        }
    }
    Fixture f;
    f.fail_start = true;
    try {
        f.manager.Execute();
        Check(false, "callback failure ignored");
    } catch (const std::logic_error&) {
        Check(f.unit.activity == operation && f.ops.queue.size() == 1 && !f.aftermath,
              "no rollback or further execution after callback failure");
    }
}

}  // namespace

int main() {
    try {
        Legality();
        ManagerGates();
        Replacement();
        ImmediateAndBusy();
        FailedActivation();
        Limits();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
