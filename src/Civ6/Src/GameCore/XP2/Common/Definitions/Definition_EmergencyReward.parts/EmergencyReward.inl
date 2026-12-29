#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyReward.h"

// Linux XP2 RVA 0x272e9b0
inline bool GameCore::Definition::EmergencyReward::IsOnSuccess() const {
    return m_OnSuccess;
}
