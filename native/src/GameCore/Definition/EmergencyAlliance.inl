#pragma once

#include "GameCore/Definition/EmergencyAlliance.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x272e8e0
inline const EmergencyBuffReferenceCollection & EmergencyAlliance::GetEffects() const {
    return m_Effects;
}

} // namespace GameCore::Definition
