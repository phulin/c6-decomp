#include "GameCore/Unit/Operations/Operation.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213d4a0
Operation::Operation(GameCore::UnitOperationTypes eOperation)
    : eOperation(eOperation) {}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213d6c0
Operation::Operation() = default;

} // namespace GameCore::Unit::Operations
