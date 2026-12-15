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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2241140
    void Notification::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ee4d0
    void Notification::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2241150
    void Notification::SetIsAutoActivate(bool autoActivate) { m_AutoActivate = autoActivate; }

    // Linux XP2 RVA 0x2241170
    void Notification::SetIsAutoNotify(bool autoNotify) { m_AutoNotify = autoNotify; }

    // Linux XP2 RVA 0x2241190
    void Notification::SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn) { m_ExpiresEndOfNextTurn = expiresEndOfNextTurn; }

    // Linux XP2 RVA 0x22411b0
    void Notification::SetIsExpiresEndOfTurn(bool expiresEndOfTurn) { m_ExpiresEndOfTurn = expiresEndOfTurn; }

    // Linux XP2 RVA 0x22411d0
    void Notification::SetIsShowIconSinglePlayer(bool showIconSinglePlayer) { m_ShowIconSinglePlayer = showIconSinglePlayer; }

    // Linux XP2 RVA 0x2d2e8c0
    [[nodiscard]] bool Notification::IsVisibleInUI() const { return m_VisibleInUI; }

    // Linux XP2 RVA 0x22411f0
    void Notification::SetIsVisibleInUI(bool visibleInUI) { m_VisibleInUI = visibleInUI; }

    // Linux XP2 RVA 0x2d2e840
    [[nodiscard]] const char* Notification::GetSummary() const { return m_Summary ? m_Summary->c_str() : nullptr; }

    // Linux XP2 RVA 0x2d2e7a0
    [[nodiscard]] const char* Notification::GetGroupType() const { return m_GroupType ? m_GroupType->c_str() : nullptr; }

    // Linux XP2 RVA 0x2d2e810
    [[nodiscard]] const char* Notification::GetMessageA() const { return m_Message ? m_Message->c_str() : nullptr; }

    // Linux XP2 RVA 0x2d2e760
    [[nodiscard]] const char* Notification::GetSeverityType() const { return m_SeverityType ? m_SeverityType->c_str() : nullptr; }

    // Linux XP2 RVA 0x2d2e7e0
    [[nodiscard]] bool Notification::IsAutoActivate() const { return m_AutoActivate; }

    // Linux XP2 RVA 0x2d2fad0
    [[nodiscard]] bool Notification::IsAutoNotify() const { return m_AutoNotify; }

    // Linux XP2 RVA 0x2d2e800
    [[nodiscard]] bool Notification::IsExpiresEndOfNextTurn() const { return m_ExpiresEndOfNextTurn; }

    // Linux XP2 RVA 0x2d2e7f0
    [[nodiscard]] bool Notification::IsExpiresEndOfTurn() const { return m_ExpiresEndOfTurn; }

    // Linux XP2 RVA 0x2d2e8b0
    [[nodiscard]] bool Notification::IsShowIconSinglePlayer() const { return m_ShowIconSinglePlayer; }

    // Linux XP2 RVA 0x2d2e7d0
    [[nodiscard]] std::uint32_t Notification::GetGroupTypeHash() const { return m_GroupTypeHash; }

    // Linux XP2 RVA 0x2d2e790
    [[nodiscard]] std::uint32_t Notification::GetSeverityTypeHash() const { return m_SeverityTypeHash; }

    // Linux XP2 RVA 0x22eea00
    [[nodiscard]] std::uint32_t Notification::GetTypeHash() const { return m_NotificationTypeHash; }

}
