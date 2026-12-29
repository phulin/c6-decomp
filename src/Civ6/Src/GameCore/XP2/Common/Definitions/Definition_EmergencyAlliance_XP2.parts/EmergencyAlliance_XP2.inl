#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5ad0
inline bool EmergencyAlliance_XP2::IsHostile() const {
    return m_Hostile;
}

} // namespace GameCore::Definition
