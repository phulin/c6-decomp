#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Notification final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NotificationTypeHash;
    uint32 m_GroupTypeHash;
    uint32 m_SeverityTypeHash;
    uint32 m_SubTypeHash;
    ::String::Basic m_NotificationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_GroupType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Icon;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Message;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_SeverityType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_SubType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Summary;
    bool m_AutoActivate : 1;
    bool m_AutoNotify : 1;
    bool m_ExpiresEndOfNextTurn : 1;
    bool m_ExpiresEndOfTurn : 1;
    bool m_ShowIconSinglePlayer : 1;
    bool m_VisibleInUI : 1;
public:
    // XP2 declaration 0x2241040
    Notification() = default;
    // XP2 declaration 0x227e740
    // XP2 declaration 0x227e7a0
    Notification(const GameCore::Definition::Notification &);
    Notification(GameCore::Definition::Notification &&);
    GameCore::Definition::Notification & operator=(const GameCore::Definition::Notification &);
    GameCore::Definition::Notification & operator=(GameCore::Definition::Notification &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241140
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ee4d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22eea00
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d3d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2d2e7e0
    bool IsAutoActivate() const;
    // XP2 declaration 0x2241150
    void SetIsAutoActivate(bool autoActivate);
    // XP2 declaration 0x2d2fad0
    bool IsAutoNotify() const;
    // XP2 declaration 0x2241170
    void SetIsAutoNotify(bool autoNotify);
    // XP2 declaration 0x2d2e800
    bool IsExpiresEndOfNextTurn() const;
    // XP2 declaration 0x2241190
    void SetIsExpiresEndOfNextTurn(bool expiresEndOfNextTurn);
    // XP2 declaration 0x2d2e7f0
    bool IsExpiresEndOfTurn() const;
    // XP2 declaration 0x22411b0
    void SetIsExpiresEndOfTurn(bool expiresEndOfTurn);
    // XP2 declaration 0x2d2e7a0
    const char * GetGroupType() const;
    // XP2 declaration 0x2d2e7d0
    uint32 GetGroupTypeHash() const;
    // XP2 declaration 0x22048d0
    void SetGroupType(const char * groupType);
    // XP2 declaration 0x2cd0340
    const char * GetIcon() const;
    // XP2 declaration 0x2204950
    void SetIcon(const char * icon);
    // XP2 declaration 0x2d2e810
    const char * GetMessageA() const;
    // XP2 declaration 0x22049b0
    void SetMessage(const char * message);
    const char * GetNotificationType() const;
    uint32 GetNotificationTypeHash() const;
    // XP2 declaration 0x2204a10
    void SetNotificationType(const char * notificationType);
    // XP2 declaration 0x2d2e760
    const char * GetSeverityType() const;
    // XP2 declaration 0x2d2e790
    uint32 GetSeverityTypeHash() const;
    // XP2 declaration 0x2204a50
    void SetSeverityType(const char * severityType);
    // XP2 declaration 0x2d2e8b0
    bool IsShowIconSinglePlayer() const;
    // XP2 declaration 0x22411d0
    void SetIsShowIconSinglePlayer(bool showIconSinglePlayer);
    const char * GetSubType() const;
    uint32 GetSubTypeHash() const;
    // XP2 declaration 0x2204ad0
    void SetSubType(const char * subType);
    // XP2 declaration 0x2d2e840
    const char * GetSummary() const;
    // XP2 declaration 0x2204b50
    void SetSummary(const char * summary);
    // XP2 declaration 0x2d2e8c0
    bool IsVisibleInUI() const;
    // XP2 declaration 0x22411f0
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x231d3a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Notification; }

namespace GameCore::Definition {

class NotificationCollectionBuilder {
public:
    // XP2 declaration 0x2204bb0
    static GameCore::Definition::Notification * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204e60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204e70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
