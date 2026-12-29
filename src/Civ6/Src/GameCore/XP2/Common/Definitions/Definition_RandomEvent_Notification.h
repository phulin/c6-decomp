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

// Linux XP2 RVA 0x2974fb0
inline uint32 GameCore::Definition::RandomEvent_Notification::GetNotificationTypeHash() const {
    return m_NotificationTypeHash;
}

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_Notification::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_Notification::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Notification::GetCollectionIndex() const {
    return m_CollectionIndex;
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::SetNotificationType(const char * notificationType) {
    if (notificationType) {
        m_NotificationType = notificationType;
        m_NotificationTypeHash = GameCore::Utilities::MakeHash(notificationType);
    } else {
        m_NotificationType.Empty();
        m_NotificationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::SetSummary(const char * summary) {
    if (summary) {
        m_Summary = summary;
    } else {
        m_Summary.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::SetTitle(const char * title) {
    if (title) {
        m_Title = title;
    } else {
        m_Title.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * RandomEvent_Notification::GetTitle() const { return m_Title.c_str(); }
}
namespace GameCore::Definition {
inline const char * RandomEvent_Notification::GetSummary() const { return m_Summary.c_str(); }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> RandomEvent_Notification::GetCompilationRadius() const {
    return m_CompilationRadius;
}
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::SetCompilationRadius(const GameCore::Optional<int> & compilationRadius) {
    m_CompilationRadius = compilationRadius;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> RandomEvent_Notification::GetMaxTurn() const {
    return m_MaxTurn;
}
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::SetMaxTurn(const GameCore::Optional<int> & maxTurn) {
    m_MaxTurn = maxTurn;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> RandomEvent_Notification::GetMinTurn() const {
    return m_MinTurn;
}
}
namespace GameCore::Definition {
inline void RandomEvent_Notification::SetMinTurn(const GameCore::Optional<int> & minTurn) {
    m_MinTurn = minTurn;
}
}

// Linux XP2 RVA 0x2974c80
inline uint32 GameCore::Definition::RandomEvent_Notification::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
