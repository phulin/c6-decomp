#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/RandomEvent_Notification.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_Notification.cpp.h"







namespace GameCore::Definition {

// Linux XP2 RVA 0x22094d0
void RandomEvent_Notification::SetNotificationType(const char * notificationType) {
    if (notificationType) {
        m_NotificationType = notificationType;
        m_NotificationTypeHash = GameCore::Utilities::MakeHash(notificationType);
    } else {
        m_NotificationType.Empty();
        m_NotificationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209510
void RandomEvent_Notification::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

























} // namespace GameCore::Definition
