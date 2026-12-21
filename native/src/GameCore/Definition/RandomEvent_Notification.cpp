#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2245f90
void GameCore::Definition::RandomEvent_Notification::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f9f40
void GameCore::Definition::RandomEvent_Notification::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2974c80
uint32 GameCore::Definition::RandomEvent_Notification::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2974d00
uint32 GameCore::Definition::RandomEvent_Notification::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2974fb0
uint32 GameCore::Definition::RandomEvent_Notification::GetNotificationTypeHash() const {
    return m_NotificationTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22094d0
void RandomEvent_Notification::SetNotificationType(const char * notificationType) {
    if (notificationType) {
        m_NotificationType = notificationType;
        m_NotificationTypeHash = GameCore::Utilities::MakeHash(notificationType);
    } else {
        m_NotificationType.Empty();
        m_NotificationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209510
void RandomEvent_Notification::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209550
void RandomEvent_Notification::SetSummary(const char * summary) {
    if (summary) {
        m_Summary = summary;
    } else {
        m_Summary.Empty();
    }
}

// Linux XP2 RVA 0x2209570
void RandomEvent_Notification::SetTitle(const char * title) {
    if (title) {
        m_Title = title;
    } else {
        m_Title.Empty();
    }
}

// Linux XP2 RVA 0x231db10
void RandomEvent_Notification::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2974f90
const char * RandomEvent_Notification::GetTitle() const { return m_Title.c_str(); }

// Linux XP2 RVA 0x2974fa0
const char * RandomEvent_Notification::GetSummary() const { return m_Summary.c_str(); }

// Linux XP2 RVA 0x2245ee0
RandomEvent_Notification::RandomEvent_Notification() = default;

// Linux XP2 RVA 0x227f720
// Linux XP2 RVA 0x227f760
RandomEvent_Notification::~RandomEvent_Notification() = default;

// Linux XP2 RVA 0x2974d10
GameCore::Optional<int> RandomEvent_Notification::GetCompilationRadius() const {
    return m_CompilationRadius;
}

// Linux XP2 RVA 0x2245fa0
void RandomEvent_Notification::SetCompilationRadius(const GameCore::Optional<int> & compilationRadius) {
    m_CompilationRadius = compilationRadius;
}

// Linux XP2 RVA 0x2974cb0
GameCore::Optional<int> RandomEvent_Notification::GetMaxTurn() const {
    return m_MaxTurn;
}

// Linux XP2 RVA 0x2245fb0
void RandomEvent_Notification::SetMaxTurn(const GameCore::Optional<int> & maxTurn) {
    m_MaxTurn = maxTurn;
}

// Linux XP2 RVA 0x2974c90
GameCore::Optional<int> RandomEvent_Notification::GetMinTurn() const {
    return m_MinTurn;
}

// Linux XP2 RVA 0x2245fc0
void RandomEvent_Notification::SetMinTurn(const GameCore::Optional<int> & minTurn) {
    m_MinTurn = minTurn;
}

} // namespace GameCore::Definition
