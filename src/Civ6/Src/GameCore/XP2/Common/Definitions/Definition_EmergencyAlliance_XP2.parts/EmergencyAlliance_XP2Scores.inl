#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x206dde0
inline const EmergencyScoreSourceReferenceCollection & EmergencyAlliance_XP2::GetScoreSources() const {
    return m_ScoreSources;
}

} // namespace GameCore::Definition
