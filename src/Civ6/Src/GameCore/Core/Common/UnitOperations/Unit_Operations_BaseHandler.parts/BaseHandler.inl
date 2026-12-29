#pragma once

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95610
inline UnitOperationTypes BaseHandler::GetType() const {
    return m_eOperationType;
}

} // namespace GameCore::Unit::Operations
