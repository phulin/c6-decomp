#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent_Notification : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NotificationTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::optional<std::int32_t> m_CompilationRadius{};
    std::optional<std::int32_t> m_MaxTurn{};
    std::optional<std::int32_t> m_MinTurn{};
    std::string m_NotificationType{};
    std::string m_RandomEventType{};
    std::string m_Summary{};
    std::string m_Title{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetCompilationRadius(const std::optional<std::int32_t>& compilationRadius);
    void SetMaxTurn(const std::optional<std::int32_t>& maxTurn);
    void SetMinTurn(const std::optional<std::int32_t>& minTurn);

    [[nodiscard]] std::optional<std::int32_t> GetCompilationRadius() const;
    [[nodiscard]] std::optional<std::int32_t> GetMaxTurn() const;
    [[nodiscard]] std::optional<std::int32_t> GetMinTurn() const;
    [[nodiscard]] const char* GetSummary() const;
    [[nodiscard]] const char* GetTitle() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetNotificationTypeHash() const;
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const;

    void SetNotificationType(const char * notificationType);
    void SetRandomEventType(const char * randomEventType);
    void SetSummary(const char * summary);
    void SetTitle(const char * title);
    RandomEvent_Notification();
    ~RandomEvent_Notification() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
