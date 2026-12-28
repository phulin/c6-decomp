#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Notification.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Notification.cpp.h"































// Linux XP2 RVA 0x2d2e8c0
bool GameCore::Definition::Notification::IsVisibleInUI() const {
    return m_VisibleInUI;
}



namespace GameCore::Definition {

// Linux XP2 RVA 0x22048d0
void Notification::SetGroupType(const char * groupType) {
    if (groupType) {
        m_GroupType = groupType;
        m_GroupTypeHash = GameCore::Utilities::MakeHash(groupType);
    } else {
        m_GroupType.Clear();
        m_GroupTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204950
void Notification::SetIcon(const char * icon) {
    if (icon) m_Icon = icon;
    else m_Icon.Clear();
}

// Linux XP2 RVA 0x22049b0
void Notification::SetMessage(const char * message) {
    if (message) m_Message = message;
    else m_Message.Clear();
}



// Linux XP2 RVA 0x2204a50
void Notification::SetSeverityType(const char * severityType) {
    if (severityType) {
        m_SeverityType = severityType;
        m_SeverityTypeHash = GameCore::Utilities::MakeHash(severityType);
    } else {
        m_SeverityType.Clear();
        m_SeverityTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204ad0
void Notification::SetSubType(const char * subType) {
    if (subType) {
        m_SubType = subType;
        m_SubTypeHash = GameCore::Utilities::MakeHash(subType);
    } else {
        m_SubType.Clear();
        m_SubTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204b50
void Notification::SetSummary(const char * summary) {
    if (summary) m_Summary = summary;
    else m_Summary.Clear();
}





// Linux XP2 RVA 0x2cd0340
const char * Notification::GetIcon() const {
    return m_Icon.IsValid() ? m_Icon.Get().c_str() : nullptr;
}











} // namespace GameCore::Definition
