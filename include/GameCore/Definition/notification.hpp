#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Notification : public IProperties {
public:
    std::optional<std::string> m_Summary{};

    // Linux XP2 RVA 0x2d2e840
    [[nodiscard]] const char* GetSummary() const { return m_Summary ? m_Summary->c_str() : nullptr; }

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

};
}
