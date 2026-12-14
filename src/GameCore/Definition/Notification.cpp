#include "GameCore/Definition/Notification.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22048d0
void Notification::SetGroupType(const char* groupType) {
    if (groupType) m_GroupType = groupType;
    else m_GroupType.reset();
    m_GroupTypeHash = groupType ? GameCore::Utilities::MakeHash(groupType) : 0;
}

// Linux XP2 RVA 0x2204950
void Notification::SetIcon(const char* icon) {
    if (icon) m_Icon = icon;
    else m_Icon.reset();
}

// Linux XP2 RVA 0x22049b0
void Notification::SetMessage(const char* message) {
    if (message) m_Message = message;
    else m_Message.reset();
}

// Linux XP2 RVA 0x2204a10
void Notification::SetNotificationType(const char* notificationType) {
    m_NotificationType = notificationType ? notificationType : "";
    m_NotificationTypeHash = notificationType ? GameCore::Utilities::MakeHash(notificationType) : 0;
}

// Linux XP2 RVA 0x2204a50
void Notification::SetSeverityType(const char* severityType) {
    if (severityType) m_SeverityType = severityType;
    else m_SeverityType.reset();
    m_SeverityTypeHash = severityType ? GameCore::Utilities::MakeHash(severityType) : 0;
}

// Linux XP2 RVA 0x2204ad0
void Notification::SetSubType(const char* subType) {
    if (subType) m_SubType = subType;
    else m_SubType.reset();
    m_SubTypeHash = subType ? GameCore::Utilities::MakeHash(subType) : 0;
}

// Linux XP2 RVA 0x2204b50
void Notification::SetSummary(const char* summary) {
    if (summary) m_Summary = summary;
    else m_Summary.reset();
}

// Linux XP2 RVA 0x2241040
Notification::Notification() = default;

// Linux XP2 RVA 0x227e740
// Linux XP2 RVA 0x227e7a0
Notification::~Notification() = default;

// Linux XP2 RVA 0x231d3a0
void Notification::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d3d0
const char* Notification::GetTypeName() const {
    return m_NotificationType.c_str();
}

// Linux XP2 RVA 0x2cd0340
const char* Notification::GetIcon() const {
    return m_Icon ? m_Icon->c_str() : nullptr;
}

} // namespace GameCore::Definition
