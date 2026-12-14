#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ObsoletePolicy : public IProperties {
public:
    std::optional<std::string> m_ObsoletePolicy{};
    std::optional<std::string> m_RequiresAvailableGreatPersonClass{};
    const Policy* m_ObsoletePolicyReference{};
    const Policy* m_PolicyReference{};
    const GreatPersonClass* m_RequiresAvailableGreatPersonClassReference{};

    // Linux XP2 RVA 0x2a80fd0
    [[nodiscard]] const char* GetObsoletePolicy() const { return m_ObsoletePolicy ? m_ObsoletePolicy->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a81000
    [[nodiscard]] const Policy* GetObsoletePolicyReference() const { return m_ObsoletePolicyReference; }
    // Linux XP2 RVA 0x2a80fc0
    [[nodiscard]] const Policy* GetPolicyReference() const { return m_PolicyReference; }
    // Linux XP2 RVA 0x2a81010
    [[nodiscard]] const char* GetRequiresAvailableGreatPersonClass() const { return m_RequiresAvailableGreatPersonClass ? m_RequiresAvailableGreatPersonClass->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a81040
    [[nodiscard]] const GreatPersonClass* GetRequiresAvailableGreatPersonClassReference() const { return m_RequiresAvailableGreatPersonClassReference; }

};
}
