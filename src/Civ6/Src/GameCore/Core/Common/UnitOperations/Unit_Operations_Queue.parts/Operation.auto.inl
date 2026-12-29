#pragma once
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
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
