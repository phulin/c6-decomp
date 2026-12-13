#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Notification : public IProperties {
public:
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

#if 0 // XP2 scaffold
// GameCore::Definition::Notification
    // XP2 declaration 0x2241040
    Notification();
    // XP2 declaration 0x227e740
    // XP2 declaration 0x227e7a0
    virtual ~Notification();  // virtual slot 0
    // No separate body
    Notification(const GameCore::Definition::Notification &);
    // No separate body
    Notification(GameCore::Definition::Notification &&);
    // No separate body
    GameCore::Definition::Notification & operator=(const GameCore::Definition::Notification &);
    // No separate body
    GameCore::Definition::Notification & operator=(GameCore::Definition::Notification &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241140
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ee4d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231d3d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2241150
    void SetIsAutoActivate(bool autoActivate);
    // XP2 declaration 0x2241170
    void SetIsAutoNotify(bool autoNotify);
    // XP2 declaration 0x2241190
    void SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn);
    // XP2 declaration 0x22411b0
    void SetIsExpiresEndOfTurn(bool expiresEndOfTurn);
    // XP2 declaration 0x22048d0
    void SetGroupType(const char * groupType);
    // XP2 declaration 0x2cd0340
    const char * GetIcon() const;
    // XP2 declaration 0x2204950
    void SetIcon(const char * icon);
    // XP2 declaration 0x22049b0
    void SetMessage(const char * message);
    // No separate body
    const char * GetNotificationType() const;
    // No separate body
    uint32 GetNotificationTypeHash() const;
    // XP2 declaration 0x2204a10
    void SetNotificationType(const char * notificationType);
    // XP2 declaration 0x2204a50
    void SetSeverityType(const char * severityType);
    // XP2 declaration 0x22411d0
    void SetIsShowIconSinglePlayer(bool showIconSinglePlayer);
    // No separate body
    const char * GetSubType() const;
    // No separate body
    uint32 GetSubTypeHash() const;
    // XP2 declaration 0x2204ad0
    void SetSubType(const char * subType);
    // XP2 declaration 0x2d2e840  stock definition
    const char * GetSummary() const;
    // XP2 declaration 0x2204b50
    void SetSummary(const char * summary);
    // XP2 declaration 0x2d2e8c0
    bool IsVisibleInUI() const;
    // XP2 declaration 0x22411f0
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x231d3a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_SubTypeHash;  // offset 0x24
    String::Basic m_NotificationType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Icon;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_SubType;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Summary;  // offset 0x80
    bool m_VisibleInUI : 1;  // offset 0x90
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::NotificationCollectionBuilder
namespace GameCore::Definition {
class NotificationCollectionBuilder {
public:
    // XP2 declaration 0x2204bb0
    static GameCore::Definition::Notification * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204e60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204e70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
