#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

#include "c6/initialization/starting_grants.hpp"

namespace c6::unit_state {

// These are the unit's own readiness predicates. Manager::IsReadyToSelect
// implements the separate operation-handler check against the local player.
[[nodiscard]] bool IsReadyToSelect(const skip_turn::Manager&);
[[nodiscard]] bool IsReadyToAutomate(const skip_turn::Manager&);

// Borrow the range read by the ranged actor.
struct AttackRangeModifiers {
    initialization::StartingUnit& unit;
    void Reset();
    void ChangeAttackRange(std::int32_t delta);

public:
    // XP2 declaration 0x2c2cbc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace c6::unit_state
