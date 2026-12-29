#pragma once

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d28d10
inline AutoVariableString Request::toString() const {
    AutoVariableString result = Operation::toString();
    result.reserve(result.size() + 64);
    result.append_sprintf(", bAppend: %i, bFromUser: %i", bAppend, bFromUser);
    return result;
}

} // namespace GameCore::Unit::Operations
