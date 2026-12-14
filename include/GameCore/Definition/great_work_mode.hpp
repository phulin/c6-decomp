#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatWork_MODE : public IProperties {
public:
    std::uint32_t m_GreatWorkTypeHash{};
    std::uint32_t m_RequiredGovernorHash{};

    // Linux XP2 RVA 0x297aa40
    [[nodiscard]] std::uint32_t GetRequiredGovernorHash() const { return m_RequiredGovernorHash; }
    // Linux XP2 RVA 0x22d9dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkTypeHash; }

};
}
