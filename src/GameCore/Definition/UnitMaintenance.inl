#pragma once

#include "GameCore/Definition/Unit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a8e30
inline int32 Unit::GetMaintenance() const {
    return m_Maintenance;
}

} // namespace GameCore::Definition
