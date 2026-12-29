#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Notification.parts/RandomEvent_Notification.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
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
