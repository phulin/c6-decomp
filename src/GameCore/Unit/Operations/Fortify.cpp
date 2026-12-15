#include "GameCore/Unit/Operations/Fortify.hpp"
#include "Simulation/Movement/Unit.hpp"

#include <algorithm>

namespace Simulation::Fortify {

bool IsCombat(const Simulation::Movement::Unit& unit) {
    return unit.combat > 0 || unit.ranged_combat > 0 || unit.bombard_combat > 0;
}

// Linux XP2 RVA 0x2c28df0
bool NoDefensiveBonus(const Simulation::Movement::Unit& unit) {
    return unit.domain == 0;
}

// Linux XP2 RVA 0x2c28db0
bool IsEverFortifyable(const Simulation::Movement::Unit& unit) {
    return IsCombat(unit) && !NoDefensiveBonus(unit) && (unit.domain == 2 || unit.domain == 3);
}

// Linux XP2 RVA 0x2c28da0
bool IsFortifyable(const Simulation::Movement::Unit& unit) {
    return IsEverFortifyable(unit);
}

// Linux XP2 RVA 0x2c12cc0
bool IsWaiting(const Simulation::Movement::Unit& unit) {
    return unit.activity == SkipTurn::sleep || unit.activity == SkipTurn::hold ||
           unit.activity == SkipTurn::intercept || unit.activity == heal || unit.activity == sentry;
}

// Linux XP2 RVA 0x20f33b0
std::int32_t GetFortifyTurns(const SkipTurn::Operations& operations) {
    return operations.fortify_turns;
}

// Linux XP2 RVA 0x2c29020
void SetFortifyTurns(SkipTurn::Operations& operations, std::int32_t turns) {
    operations.fortify_turns = std::max(turns, 0);
}

// Linux XP2 RVA 0x2d9dec0
bool Handler::CanStart() const {
    if (!unit.formation) {
        return false;
    }
    if (context.unit_human && GetFortifyTurns(operations) == 0 &&
        (manager ? manager->FormationFriendlyCount() : context.friendly_count) > context.plot_unit_limit) {
        return false;
    }
    return IsFortifyable(unit) && !IsWaiting(unit) && !unit.embarked;
}

// Linux XP2 RVA 0x2d9df90
void Handler::Start() {
    effects.Send(context.owner, context.unit_id, {SkipTurn::EventType::started, fortify_hash});
}

// Linux XP2 RVA 0x2d9dfe0
bool Handler::Update(ProcessingData& data) {
    if (!unit.HasMoved()) {
        // Native addition wraps before the setter clamps negative results.
        const auto turns = static_cast<std::uint32_t>(GetFortifyTurns(operations)) + 1u;
        SetFortifyTurns(operations, static_cast<std::int32_t>(turns));
        if (combat_turns) *combat_turns = GetFortifyTurns(operations);
    }
    data.done = false;
    return false;
}

// Linux XP2 RVA 0x2d9e020
bool Handler::CheckComplete(ProcessingData& data, std::int32_t turn_max) {
    if (GetFortifyTurns(operations) < turn_max) {
        data.done = false;
        data.segment_done = true;
        return true;
    }
    SetFortifyTurns(operations, turn_max);
    if (combat_turns) *combat_turns = GetFortifyTurns(operations);
    data.done = true;
    if (unit.activity != sentry) {
        unit.activity = sentry;
        effects.Send(context.owner, context.unit_id,
            {SkipTurn::EventType::activity, 0, static_cast<std::int32_t>(sentry)});
    }
    return false;
}

}  // namespace Simulation::Fortify
