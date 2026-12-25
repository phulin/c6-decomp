#pragma once

#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x206dde0
inline const EmergencyScoreSourceReferenceCollection & EmergencyAlliance_XP2::GetScoreSources() const {
    return m_ScoreSources;
}

} // namespace GameCore::Definition
