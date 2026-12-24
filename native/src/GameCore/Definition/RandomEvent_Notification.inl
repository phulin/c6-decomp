#pragma once

#include "GameCore/Definition/RandomEvent_Notification.hpp"

// Linux XP2 RVA 0x2974fb0
inline uint32 GameCore::Definition::RandomEvent_Notification::GetNotificationTypeHash() const {
    return m_NotificationTypeHash;
}
