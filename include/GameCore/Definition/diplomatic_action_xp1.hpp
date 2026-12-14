#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction_XP1 : public IProperties {
public:
    std::optional<std::string> m_AllianceType{};
    bool m_RequiresAllianceSoonToEnd{};
    const Alliance* m_AllianceReference{};
    const CommemorationType* m_RequiresGoldenAgeCommemorationTypeReference{};

    // Linux XP2 RVA 0x208ed20
    [[nodiscard]] const Alliance* GetAllianceReference() const { return m_AllianceReference; }
    // Linux XP2 RVA 0x2ab7000
    [[nodiscard]] const char* GetAllianceType() const { return m_AllianceType ? m_AllianceType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2ab6da0
    [[nodiscard]] const CommemorationType* GetRequiresGoldenAgeCommemorationTypeReference() const { return m_RequiresGoldenAgeCommemorationTypeReference; }
    // Linux XP2 RVA 0x2ab6ff0
    [[nodiscard]] bool IsRequiresAllianceSoonToEnd() const { return m_RequiresAllianceSoonToEnd; }

    std::uint32_t m_DiplomaticActionTypeHash{};

    // Linux XP2 RVA 0x208edf0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiplomaticActionTypeHash; }

};
}
