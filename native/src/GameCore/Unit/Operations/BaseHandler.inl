#pragma once

#include "GameCore/Unit/Operations/BaseHandler.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d95610
inline UnitOperationTypes BaseHandler::GetType() const {
    return m_eOperationType;
}

} // namespace GameCore::Unit::Operations
