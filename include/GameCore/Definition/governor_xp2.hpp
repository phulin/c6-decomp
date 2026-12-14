#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Governor_XP2 : public IProperties {
public:
    bool m_AssignToMajor{};

    // Linux XP2 RVA 0x2b0d840
    [[nodiscard]] bool IsAssignToMajor() const { return m_AssignToMajor; }

    std::uint32_t m_GovernorTypeHash{};

    // Linux XP2 RVA 0x22d4db0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GovernorTypeHash; }

};
}
