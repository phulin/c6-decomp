#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Notification.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2241140
void GameCore::Definition::Notification::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2241150
void GameCore::Definition::Notification::SetIsAutoActivate(bool autoActivate) {
    this->m_AutoActivate = autoActivate;
}

// Linux XP2 RVA 0x2241170
void GameCore::Definition::Notification::SetIsAutoNotify(bool autoNotify) {
    this->m_AutoNotify = autoNotify;
}

// Linux XP2 RVA 0x2241190
void GameCore::Definition::Notification::SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn) {
    this->m_ExpiresEndOfNextTurn = expiresEndOfNextTurn;
}

// Linux XP2 RVA 0x22411b0
void GameCore::Definition::Notification::SetIsExpiresEndOfTurn(bool expiresEndOfTurn) {
    this->m_ExpiresEndOfTurn = expiresEndOfTurn;
}

// Linux XP2 RVA 0x22411d0
void GameCore::Definition::Notification::SetIsShowIconSinglePlayer(bool showIconSinglePlayer) {
    this->m_ShowIconSinglePlayer = showIconSinglePlayer;
}

// Linux XP2 RVA 0x22411f0
void GameCore::Definition::Notification::SetIsVisibleInUI(bool visibleInUI) {
    this->m_VisibleInUI = visibleInUI;
}

// Linux XP2 RVA 0x22ee4d0
void GameCore::Definition::Notification::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22eea00
uint32 GameCore::Definition::Notification::GetTypeHash() const {
    return m_NotificationTypeHash;
}

// Linux XP2 RVA 0x2d2e790
uint32 GameCore::Definition::Notification::GetSeverityTypeHash() const {
    return m_SeverityTypeHash;
}

// Linux XP2 RVA 0x2d2e7d0
uint32 GameCore::Definition::Notification::GetGroupTypeHash() const {
    return m_GroupTypeHash;
}

// Linux XP2 RVA 0x2d2e7e0
bool GameCore::Definition::Notification::IsAutoActivate() const {
    return m_AutoActivate;
}

// Linux XP2 RVA 0x2d2e7f0
bool GameCore::Definition::Notification::IsExpiresEndOfTurn() const {
    return m_ExpiresEndOfTurn;
}

// Linux XP2 RVA 0x2d2e800
bool GameCore::Definition::Notification::IsExpiresEndOfNextTurn() const {
    return m_ExpiresEndOfNextTurn;
}

// Linux XP2 RVA 0x2d2e8b0
bool GameCore::Definition::Notification::IsShowIconSinglePlayer() const {
    return m_ShowIconSinglePlayer;
}

// Linux XP2 RVA 0x2d2e8c0
bool GameCore::Definition::Notification::IsVisibleInUI() const {
    return m_VisibleInUI;
}

// Linux XP2 RVA 0x2d2fad0
bool GameCore::Definition::Notification::IsAutoNotify() const {
    return m_AutoNotify;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22048d0
void Notification::SetGroupType(const char * groupType) {
    if (groupType) m_GroupType = groupType;
    else m_GroupType.Clear();
    m_GroupTypeHash = groupType ? GameCore::Utilities::MakeHash(groupType) : 0;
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

// Linux XP2 RVA 0x2204a10
void Notification::SetNotificationType(const char * notificationType) {
    if (notificationType) {
        m_NotificationType = notificationType;
        m_NotificationTypeHash = GameCore::Utilities::MakeHash(notificationType);
    } else {
        m_NotificationType.Empty();
        m_NotificationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2204a50
void Notification::SetSeverityType(const char * severityType) {
    if (severityType) m_SeverityType = severityType;
    else m_SeverityType.Clear();
    m_SeverityTypeHash = severityType ? GameCore::Utilities::MakeHash(severityType) : 0;
}

// Linux XP2 RVA 0x2204ad0
void Notification::SetSubType(const char * subType) {
    if (subType) m_SubType = subType;
    else m_SubType.Clear();
    m_SubTypeHash = subType ? GameCore::Utilities::MakeHash(subType) : 0;
}

// Linux XP2 RVA 0x2204b50
void Notification::SetSummary(const char * summary) {
    if (summary) m_Summary = summary;
    else m_Summary.Clear();
}

// Linux XP2 RVA 0x231d3a0
void Notification::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d3d0
const char * Notification::GetTypeName() const {
    return m_NotificationType.c_str();
}

// Linux XP2 RVA 0x2cd0340
const char * Notification::GetIcon() const {
    return m_Icon.IsValid() ? m_Icon.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2d2e760
const char * Notification::GetSeverityType() const { return m_SeverityType.IsValid() ? m_SeverityType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2d2e7a0
const char * Notification::GetGroupType() const { return m_GroupType.IsValid() ? m_GroupType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2d2e810
const char * Notification::GetMessageA() const { return m_Message.IsValid() ? m_Message.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2d2e840
const char * Notification::GetSummary() const { return m_Summary.IsValid() ? m_Summary.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2241040
Notification::Notification() = default;

// Linux XP2 RVA 0x227e740
// Linux XP2 RVA 0x227e7a0
Notification::~Notification() = default;

} // namespace GameCore::Definition
