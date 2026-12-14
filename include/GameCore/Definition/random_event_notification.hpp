#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Notification : public IProperties {
public:
    std::optional<std::int32_t> m_CompilationRadius{};
    std::optional<std::int32_t> m_MaxTurn{};
    std::optional<std::int32_t> m_MinTurn{};
    std::string m_Summary{};
    std::string m_Title{};

    // Linux XP2 RVA 0x2974d10
    [[nodiscard]] std::optional<std::int32_t> GetCompilationRadius() const { return m_CompilationRadius; }
    // Linux XP2 RVA 0x2974cb0
    [[nodiscard]] std::optional<std::int32_t> GetMaxTurn() const { return m_MaxTurn; }
    // Linux XP2 RVA 0x2974c90
    [[nodiscard]] std::optional<std::int32_t> GetMinTurn() const { return m_MinTurn; }
    // Linux XP2 RVA 0x2974fa0
    [[nodiscard]] const char* GetSummary() const { return m_Summary.c_str(); }
    // Linux XP2 RVA 0x2974f90
    [[nodiscard]] const char* GetTitle() const { return m_Title.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_NotificationTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2974d00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2974fb0
    [[nodiscard]] std::uint32_t GetNotificationTypeHash() const { return m_NotificationTypeHash; }
    // Linux XP2 RVA 0x2974c80
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

};
}
