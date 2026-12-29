#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a8e30
inline int32 Unit::GetMaintenance() const {
    return m_Maintenance;
}

} // namespace GameCore::Definition
