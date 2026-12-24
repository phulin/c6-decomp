#include "GameCore/Unit/Operations/Operation.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213d4a0
Operation::Operation(GameCore::UnitOperationTypes eOperation)
    : eOperation(eOperation),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x213d6c0
Operation::Operation()
    : eOperation(GameCore::UnitOperationTypes::NO_OPERATION),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}

} // namespace GameCore::Unit::Operations
