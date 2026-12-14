#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Notification : public GameCore::Definition::IProperties {
public:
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
    Notification();
    // XP2 declaration 0x2241140
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2241150
    void SetIsAutoActivate(bool autoActivate);
    // XP2 declaration 0x2241170
    void SetIsAutoNotify(bool autoNotify);
    // XP2 declaration 0x2241190
    void SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn);
    // XP2 declaration 0x22411b0
    void SetIsExpiresEndOfTurn(bool expiresEndOfTurn);
    // XP2 declaration 0x22411d0
    void SetIsShowIconSinglePlayer(bool showIconSinglePlayer);
    // XP2 declaration 0x22411f0
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x227e740
    // XP2 declaration 0x227e7a0
    virtual ~Notification();
    // XP2 declaration 0x22ee4d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d3a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d3d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2cd0340
    const char * GetIcon() const;
    // XP2 declaration 0x2d2e8c0
    bool IsVisibleInUI() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_NotificationTypeHash;  // 0x18
    uint32_t m_GroupTypeHash;  // 0x1c
    uint32_t m_SeverityTypeHash;  // 0x20
    uint32_t m_SubTypeHash;  // 0x24
    String::Basic m_NotificationType;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GroupType;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Icon;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Message;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_SeverityType;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_SubType;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Summary;  // 0x80
    bool m_AutoActivate;  // 0x90
    bool m_AutoNotify;  // 0x90
    bool m_ExpiresEndOfNextTurn;  // 0x90
    bool m_ExpiresEndOfTurn;  // 0x90
    bool m_ShowIconSinglePlayer;  // 0x90
    bool m_VisibleInUI;  // 0x90
};

} // namespace xp2::GameCore::Definition
