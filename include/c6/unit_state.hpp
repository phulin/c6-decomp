#pragma once

#include "c6/starting_grants.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Unit::AttackRangeModifiers
public:
    // XP2 declaration 0x2c2cbc0
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

} // namespace c6::unit_state
