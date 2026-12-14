#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Game/StartingGrants.hpp"

namespace Simulation::UnitState {

// These are the unit's own readiness predicates. Manager::IsReadyToSelect
// implements the separate operation-handler check against the local player.
[[nodiscard]] bool IsReadyToSelect(const GameCore::Unit::Operations::Manager&);
[[nodiscard]] bool IsReadyToAutomate(const GameCore::Unit::Operations::Manager&);

}

namespace GameCore::Unit {

// Borrow the range read by the ranged actor.
struct AttackRangeModifiers {
    Instance& unit;
    void Reset();
    void ChangeAttackRange(std::int32_t delta);

public:
    // XP2 declaration 0x2c2cbc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit
