#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21c11b0
inline const GameCore::Definition::Resource * Unit_XP2::GetResourceReference() const { return m_ResourceReference; }

// Linux XP2 RVA 0x21c11c0
inline int32 Unit_XP2::GetResourceMaintenanceAmount() const {
    return m_ResourceMaintenanceAmount;
}

} // namespace GameCore::Definition
