#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Notification : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_VisibleInUI{};

    // Linux XP2 RVA 0x2241140
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22ee4d0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2241150
    void SetIsAutoActivate(bool autoActivate) { m_AutoActivate = autoActivate; }
    // Linux XP2 RVA 0x2241170
    void SetIsAutoNotify(bool autoNotify) { m_AutoNotify = autoNotify; }
    // Linux XP2 RVA 0x2241190
    void SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn) { m_ExpiresEndOfNextTurn = expiresEndOfNextTurn; }
    // Linux XP2 RVA 0x22411b0
    void SetIsExpiresEndOfTurn(bool expiresEndOfTurn) { m_ExpiresEndOfTurn = expiresEndOfTurn; }
    // Linux XP2 RVA 0x22411d0
    void SetIsShowIconSinglePlayer(bool showIconSinglePlayer) { m_ShowIconSinglePlayer = showIconSinglePlayer; }
    // Linux XP2 RVA 0x2d2e8c0
    [[nodiscard]] bool IsVisibleInUI() const { return m_VisibleInUI; }
    // Linux XP2 RVA 0x22411f0
    void SetIsVisibleInUI(bool visibleInUI) { m_VisibleInUI = visibleInUI; }

    std::optional<std::string> m_Summary{};

    // Linux XP2 RVA 0x2d2e840
    [[nodiscard]] const char* GetSummary() const { return m_Summary ? m_Summary->c_str() : nullptr; }

    std::optional<std::string> m_GroupType{};
    std::optional<std::string> m_Message{};
    std::optional<std::string> m_SeverityType{};
    bool m_AutoActivate{};
    bool m_ExpiresEndOfTurn{};
    bool m_ExpiresEndOfNextTurn{};
    bool m_ShowIconSinglePlayer{};
    bool m_AutoNotify{};

    // Linux XP2 RVA 0x2d2e7a0
    [[nodiscard]] const char* GetGroupType() const { return m_GroupType ? m_GroupType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2d2e810
    [[nodiscard]] const char* GetMessageA() const { return m_Message ? m_Message->c_str() : nullptr; }
    // Linux XP2 RVA 0x2d2e760
    [[nodiscard]] const char* GetSeverityType() const { return m_SeverityType ? m_SeverityType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2d2e7e0
    [[nodiscard]] bool IsAutoActivate() const { return m_AutoActivate; }
    // Linux XP2 RVA 0x2d2fad0
    [[nodiscard]] bool IsAutoNotify() const { return m_AutoNotify; }
    // Linux XP2 RVA 0x2d2e800
    [[nodiscard]] bool IsExpiresEndOfNextTurn() const { return m_ExpiresEndOfNextTurn; }
    // Linux XP2 RVA 0x2d2e7f0
    [[nodiscard]] bool IsExpiresEndOfTurn() const { return m_ExpiresEndOfTurn; }
    // Linux XP2 RVA 0x2d2e8b0
    [[nodiscard]] bool IsShowIconSinglePlayer() const { return m_ShowIconSinglePlayer; }

    std::uint32_t m_NotificationTypeHash{};
    std::uint32_t m_GroupTypeHash{};
    std::uint32_t m_SeverityTypeHash{};

    // Linux XP2 RVA 0x2d2e7d0
    [[nodiscard]] std::uint32_t GetGroupTypeHash() const { return m_GroupTypeHash; }
    // Linux XP2 RVA 0x2d2e790
    [[nodiscard]] std::uint32_t GetSeverityTypeHash() const { return m_SeverityTypeHash; }
    // Linux XP2 RVA 0x22eea00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_NotificationTypeHash; }

    // XP2 declaration 0x22048d0
    void SetGroupType(const char * groupType);
    // XP2 declaration 0x2204950
    void SetIcon(const char * icon);
    // XP2 declaration 0x22049b0
    void SetMessage(const char * message);
    // XP2 declaration 0x2204a10
    void SetNotificationType(const char * notificationType);
    // XP2 declaration 0x2204a50
    void SetSeverityType(const char * severityType);
    // XP2 declaration 0x2204ad0
    void SetSubType(const char * subType);
    // XP2 declaration 0x2204b50
    void SetSummary(const char * summary);
    // XP2 declaration 0x2241040
    static void Construct();
    // XP2 declaration 0x227e740
    // XP2 declaration 0x227e7a0
    void Destruct();
    // XP2 declaration 0x231d3a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d3d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2cd0340
    const char * GetIcon() const;
};
}
