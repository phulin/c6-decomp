#pragma once

#include "GameCore/Definition/RandomEvent_Notification.hpp"

// Linux XP2 RVA 0x2974c80
inline uint32 GameCore::Definition::RandomEvent_Notification::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
