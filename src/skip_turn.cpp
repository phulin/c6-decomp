#include "c6/skip_turn.hpp"

#include <stdexcept>

namespace c6::skip_turn {

void PathCache::ClearPathCache() {
    path.clear();
    location = {-9999, -9999};
}

bool Manager::HandlerCanStart() const {
    if (context.unit_human) {
        if (operations.fortify_turns > 0 || unit.activity == hold || unit.activity == sleep) {
            return false;
        }
        if (context.friendly_count > context.plot_unit_limit) {
            return false;
        }
    }
    return unit.activity != intercept && operations.espionage_operation == -1;
}

void Manager::CheckQueue() const {
    if (context.skip_id < 0 || context.move_to_id < 0 || context.skip_id == context.move_to_id) {
        throw std::invalid_argument("expected distinct registered Skip Turn and Move To IDs");
    }
    const auto& queue = operations.queue;
    if (queue.size() > 1 || (!queue.empty() && queue.front().runtime_id != context.skip_id &&
                             queue.front().runtime_id != context.move_to_id)) {
        throw std::invalid_argument("unsupported operation queue");
    }
}

bool Manager::CanStart(bool visible_only, bool supplied_plot) const {
    if (operations.timer > 0) {
        return false;
    }
    if (!visible_only && (!context.tactical_commands ||
            (!context.turn_active && context.automation_player != context.owner) ||
            (context.player_human && context.paused))) {
        return false;
    }
    // Both supported handlers permit interruption.
    CheckQueue();
    if (context.disabled) {
        return false;
    }
    const auto script = effects.CanStartOperation(context.owner,
        static_cast<std::int32_t>(context.unit_id), context.skip_id);
    if (script == false || !(supplied_plot || context.has_plot)) {
        return false;
    }
    return HandlerCanStart();
}

void Manager::Send(Event event) {
    effects.Send(context.owner, context.unit_id, event);
}

void Manager::SetActivityType(std::uint32_t activity) {
    if (unit.activity != activity) {
        unit.activity = activity;
        Send({EventType::activity, 0, static_cast<std::int32_t>(activity)});
    }
}

void Manager::Deactivate() {
    if (unit.activity == operation) {
        SetActivityType(awake);
    }
    operations.timer = 0;
}

void Manager::PopFront() {
    const bool ready = context.owner == context.local_player && operations.automation == -1 &&
        unit.CanMove() && (unit.activity == operation || unit.activity == awake);
    const auto hash = operations.queue.front().runtime_id == context.skip_id ? skip_hash : move_to_hash;
    Send({EventType::deactivated, 0, static_cast<std::int32_t>(hash), ready});
    Deactivate();
    operations.queue.clear();
    if (cache) {
        cache->ClearPathCache();
    }
    Send({EventType::emptied});
}

Result Manager::Activate() {
    CheckQueue();
    if (operations.queue.empty() || operations.queue.front().runtime_id != context.skip_id ||
        unit.activity == operation || unit.formation.has_value() != (cache != nullptr)) {
        throw std::invalid_argument("expected a fresh Skip Turn and matching path cache");
    }
    if (operations.timer > 0) {
        return Result::busy;
    }
    if (!CanStart(false, context.has_plot)) {
        // A moved unit keeps a failed operation until its push turn has passed.
        if (unit.HasMoved() && operations.queue.front().push_turn >= context.turn) {
            return Result::rejected_retained;
        }
        PopFront();
        return Result::rejected_removed;
    }

    SetActivityType(unit.CanMove() ? operation : hold);
    Send({EventType::started, skip_hash, 0});
    SetActivityType(hold);
    // SkipTurn::Start requests deletion without setting the action flag.
    PopFront();
    return Result::started;
}

Result Manager::Execute() {
    CheckQueue();
    if (unit.formation.has_value() != (cache != nullptr)) {
        throw std::invalid_argument("expected the unit's formation path cache");
    }
    auto& queue = operations.queue;
    if (queue.empty()) {
        if (unit.activity == operation) {
            throw std::invalid_argument("operation continuation is unsupported");
        }
    } else {
        if (queue.front().runtime_id == context.move_to_id && operations.needs_movement_completion) {
            throw std::invalid_argument("pending Move To completion is unsupported");
        }
        // Clear deactivates before PopFront calls the old handler.
        Deactivate();
        PopFront();
        if (cache) {
            cache->ClearPathCache();
        }
    }

    queue.push_back({context.skip_id, context.turn, unit.activity, operations.automation});
    Send({EventType::inserted, 0, context.skip_id});
    const auto result = Activate();
    effects.ProcessPending();
    effects.UpdateEndTurnBlockingState(context.owner);
    return result;
}

}  // namespace c6::skip_turn
