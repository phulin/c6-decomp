#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Policy_GovernmentExclusive_XP2 : public IProperties {
public:
    std::optional<std::string> m_GovernmentType{};
    std::optional<std::string> m_PolicyType{};

    // Linux XP2 RVA 0x2a80f40
    [[nodiscard]] const char* GetGovernmentType() const { return m_GovernmentType ? m_GovernmentType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a80f10
    [[nodiscard]] const char* GetPolicyType() const { return m_PolicyType ? m_PolicyType->c_str() : nullptr; }

};
}
