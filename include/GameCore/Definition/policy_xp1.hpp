#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Policy_XP1 : public IProperties {
public:
    std::optional<std::string> m_MaximumGameEra{};
    std::optional<std::string> m_MinimumGameEra{};
    bool m_RequiresDarkAge{};
    bool m_RequiresGoldenAge{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};

    // Linux XP2 RVA 0x2a80eb0
    [[nodiscard]] const char* GetMaximumGameEra() const { return m_MaximumGameEra ? m_MaximumGameEra->c_str() : nullptr; }
    // Linux XP2 RVA 0x20368e0
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x2a80e80
    [[nodiscard]] const char* GetMinimumGameEra() const { return m_MinimumGameEra ? m_MinimumGameEra->c_str() : nullptr; }
    // Linux XP2 RVA 0x20368c0
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
    // Linux XP2 RVA 0x20368a0
    [[nodiscard]] bool IsRequiresDarkAge() const { return m_RequiresDarkAge; }
    // Linux XP2 RVA 0x20368b0
    [[nodiscard]] bool IsRequiresGoldenAge() const { return m_RequiresGoldenAge; }

    std::uint32_t m_PolicyTypeHash{};

    // Linux XP2 RVA 0x203ec10
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_PolicyTypeHash; }

};
}
