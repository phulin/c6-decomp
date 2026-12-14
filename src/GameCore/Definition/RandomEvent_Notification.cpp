#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22094d0
void RandomEvent_Notification::SetNotificationType(const char* notificationType) {
    m_NotificationType = notificationType ? notificationType : "";
    m_NotificationTypeHash = notificationType ? GameCore::Utilities::MakeHash(notificationType) : 0;
}

// Linux XP2 RVA 0x2209510
void RandomEvent_Notification::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209550
void RandomEvent_Notification::SetSummary(const char* summary) {
    m_Summary = summary ? summary : "";
}

// Linux XP2 RVA 0x2209570
void RandomEvent_Notification::SetTitle(const char* title) {
    m_Title = title ? title : "";
}

// Linux XP2 RVA 0x2245ee0
RandomEvent_Notification::RandomEvent_Notification() = default;

// Linux XP2 RVA 0x227f720
// Linux XP2 RVA 0x227f760
RandomEvent_Notification::~RandomEvent_Notification() = default;

// Linux XP2 RVA 0x231db10
void RandomEvent_Notification::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
