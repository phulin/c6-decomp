#pragma once
#include "GameCore/Unit/Operations/Operation.hpp"
namespace GameCore::Unit::Operations {
inline Operation::Operation(GameCore::UnitOperationTypes eOperation)
    : eOperation(eOperation),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}
}
namespace GameCore::Unit::Operations {
inline Operation::Operation()
    : eOperation(GameCore::UnitOperationTypes::NO_OPERATION),
      eDirective(GameCore::UnitOperationDirective::NO_DIRECTIVE),
      pkParameters(),
      iFlags(0) {}
}
