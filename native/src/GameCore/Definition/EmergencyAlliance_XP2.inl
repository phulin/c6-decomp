#pragma once

#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5ad0
inline bool EmergencyAlliance_XP2::IsHostile() const {
    return m_Hostile;
}

} // namespace GameCore::Definition
