#pragma once

#include "GameCore/Definition/EmergencyReward.hpp"

// Linux XP2 RVA 0x272e9b0
inline bool GameCore::Definition::EmergencyReward::IsOnSuccess() const {
    return m_OnSuccess;
}
