#include "c6/fortify.hpp"

#include <algorithm>

namespace c6::fortify {

bool IsCombat(const movement::Unit& unit) {
    return unit.combat > 0 || unit.ranged_combat > 0 || unit.bombard_combat > 0;
}

bool NoDefensiveBonus(const movement::Unit& unit) {
    return unit.domain == 0;
}

bool IsEverFortifyable(const movement::Unit& unit) {
    return IsCombat(unit) && !NoDefensiveBonus(unit) && (unit.domain == 2 || unit.domain == 3);
}

bool IsFortifyable(const movement::Unit& unit) {
    return IsEverFortifyable(unit);
}

bool IsWaiting(const movement::Unit& unit) {
    return unit.activity == skip_turn::sleep || unit.activity == skip_turn::hold ||
           unit.activity == skip_turn::intercept || unit.activity == heal || unit.activity == sentry;
}

std::int32_t GetFortifyTurns(const skip_turn::Operations& operations) {
    return operations.fortify_turns;
}

void SetFortifyTurns(skip_turn::Operations& operations, std::int32_t turns) {
    operations.fortify_turns = std::max(turns, 0);
}

bool Handler::CanStart() const {
    if (!unit.formation) {
        return false;
    }
    if (context.unit_human && GetFortifyTurns(operations) == 0 &&
        context.friendly_count > context.plot_unit_limit) {
        return false;
    }
    return IsFortifyable(unit) && !IsWaiting(unit) && !unit.embarked;
}

void Handler::Start() {
    effects.Send(context.owner, context.unit_id, {skip_turn::EventType::started, fortify_hash});
}

bool Handler::Update(ProcessingData& data) {
    if (!unit.HasMoved()) {
        // Native addition wraps before the setter clamps negative results.
        const auto turns = static_cast<std::uint32_t>(GetFortifyTurns(operations)) + 1u;
        SetFortifyTurns(operations, static_cast<std::int32_t>(turns));
    }
    data.done = false;
    return false;
}

bool Handler::CheckComplete(ProcessingData& data, std::int32_t turn_max) {
    if (GetFortifyTurns(operations) < turn_max) {
        data.done = false;
        data.segment_done = true;
        return true;
    }
    SetFortifyTurns(operations, turn_max);
    data.done = true;
    if (unit.activity != sentry) {
        unit.activity = sentry;
        effects.Send(context.owner, context.unit_id,
            {skip_turn::EventType::activity, 0, static_cast<std::int32_t>(sentry)});
    }
    return false;
}

}  // namespace c6::fortify
