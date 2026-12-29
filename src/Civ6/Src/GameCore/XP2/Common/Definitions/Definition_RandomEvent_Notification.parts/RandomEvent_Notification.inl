#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.h"

// Linux XP2 RVA 0x2974fb0
inline uint32 GameCore::Definition::RandomEvent_Notification::GetNotificationTypeHash() const {
    return m_NotificationTypeHash;
}
