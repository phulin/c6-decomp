#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x272ea30
inline const EmergencyText * EmergencyAlliance::GetEmergencyTextBlock() const { return m_EmergencyTextBlock; }

// Linux XP2 RVA 0x272eaa0
inline const EmergencyGoalText * EmergencyAlliance::GetGoalTextBlock() const { return m_GoalTextBlock; }

// Linux XP2 RVA 0x272ebc0
inline int32 EmergencyAlliance::GetDuration() const {
    return m_Duration;
}

} // namespace GameCore::Definition
