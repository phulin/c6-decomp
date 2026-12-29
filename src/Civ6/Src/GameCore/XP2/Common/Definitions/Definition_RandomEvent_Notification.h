#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_Notification final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NotificationTypeHash;
    uint32 m_RandomEventTypeHash;
    GameCore::Optional<int> m_CompilationRadius;
    GameCore::Optional<int> m_MaxTurn;
    GameCore::Optional<int> m_MinTurn;
    ::String::Basic m_NotificationType;
    ::String::Basic m_RandomEventType;
    ::String::Basic m_Summary;
    ::String::Basic m_Title;
public:
    // XP2 declaration 0x2245ee0
    RandomEvent_Notification() = default;
    // XP2 declaration 0x227f720
    // XP2 declaration 0x227f760
    RandomEvent_Notification(const GameCore::Definition::RandomEvent_Notification &);
    RandomEvent_Notification(GameCore::Definition::RandomEvent_Notification &&);
    GameCore::Definition::RandomEvent_Notification & operator=(const GameCore::Definition::RandomEvent_Notification &);
    GameCore::Definition::RandomEvent_Notification & operator=(GameCore::Definition::RandomEvent_Notification &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245f90
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2974d00
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f9f40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2974d10
    GameCore::Optional<int> GetCompilationRadius() const;
    // XP2 declaration 0x2245fa0
    void SetCompilationRadius(const GameCore::Optional<int> & compilationRadius);
    // XP2 declaration 0x2974cb0
    GameCore::Optional<int> GetMaxTurn() const;
    // XP2 declaration 0x2245fb0
    void SetMaxTurn(const GameCore::Optional<int> & maxTurn);
    // XP2 declaration 0x2974c90
    GameCore::Optional<int> GetMinTurn() const;
    // XP2 declaration 0x2245fc0
    void SetMinTurn(const GameCore::Optional<int> & minTurn);
    const char * GetNotificationType() const;
    // XP2 declaration 0x2974fb0
    uint32 GetNotificationTypeHash() const;
    // XP2 declaration 0x22094d0
    void SetNotificationType(const char * notificationType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2974c80
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209510
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2974fa0
    const char * GetSummary() const;
    // XP2 declaration 0x2209550
    void SetSummary(const char * summary);
    // XP2 declaration 0x2974f90
    const char * GetTitle() const;
    // XP2 declaration 0x2209570
    void SetTitle(const char * title);
    // XP2 declaration 0x231db10
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Notification; }

namespace GameCore::Definition {

class RandomEvent_NotificationCollectionBuilder {
public:
    // XP2 declaration 0x2209590
    static GameCore::Definition::RandomEvent_Notification * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22097a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22097b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
