#include "GameCore/Definition/RandomEvent_Notification.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22094d0
void RandomEvent_Notification::SetNotificationType(const char* notificationType) {
    m_NotificationType = notificationType ? notificationType : "";
    m_NotificationTypeHash = notificationType ? GameCore::Utilities::MakeHash(notificationType) : 0;
}

// Linux XP2 RVA 0x2209510
void RandomEvent_Notification::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209550
void RandomEvent_Notification::SetSummary(const char* summary) {
    m_Summary = summary ? summary : "";
}

// Linux XP2 RVA 0x2209570
void RandomEvent_Notification::SetTitle(const char* title) {
    m_Title = title ? title : "";
}

// Linux XP2 RVA 0x2245ee0
RandomEvent_Notification::RandomEvent_Notification() = default;

// Linux XP2 RVA 0x227f720
// Linux XP2 RVA 0x227f760
RandomEvent_Notification::~RandomEvent_Notification() = default;

// Linux XP2 RVA 0x231db10
void RandomEvent_Notification::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2245f90
    void RandomEvent_Notification::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f9f40
    void RandomEvent_Notification::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2245fa0
    void RandomEvent_Notification::SetCompilationRadius(const std::optional<std::int32_t>& compilationRadius) { m_CompilationRadius = compilationRadius; }

    // Linux XP2 RVA 0x2245fb0
    void RandomEvent_Notification::SetMaxTurn(const std::optional<std::int32_t>& maxTurn) { m_MaxTurn = maxTurn; }

    // Linux XP2 RVA 0x2245fc0
    void RandomEvent_Notification::SetMinTurn(const std::optional<std::int32_t>& minTurn) { m_MinTurn = minTurn; }

    // Linux XP2 RVA 0x2974d10
    [[nodiscard]] std::optional<std::int32_t> RandomEvent_Notification::GetCompilationRadius() const { return m_CompilationRadius; }

    // Linux XP2 RVA 0x2974cb0
    [[nodiscard]] std::optional<std::int32_t> RandomEvent_Notification::GetMaxTurn() const { return m_MaxTurn; }

    // Linux XP2 RVA 0x2974c90
    [[nodiscard]] std::optional<std::int32_t> RandomEvent_Notification::GetMinTurn() const { return m_MinTurn; }

    // Linux XP2 RVA 0x2974fa0
    [[nodiscard]] const char* RandomEvent_Notification::GetSummary() const { return m_Summary.c_str(); }

    // Linux XP2 RVA 0x2974f90
    [[nodiscard]] const char* RandomEvent_Notification::GetTitle() const { return m_Title.c_str(); }

    // Linux XP2 RVA 0x2974d00
    [[nodiscard]] std::uint32_t RandomEvent_Notification::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2974fb0
    [[nodiscard]] std::uint32_t RandomEvent_Notification::GetNotificationTypeHash() const { return m_NotificationTypeHash; }

    // Linux XP2 RVA 0x2974c80
    [[nodiscard]] std::uint32_t RandomEvent_Notification::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

}
