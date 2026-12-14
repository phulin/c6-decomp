#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_XP1 : public IProperties {
public:
    float m_IdentityPerCitizenChange{};
    bool m_UnlocksFromEffect{};

    // Linux XP2 RVA 0x21d6180
    [[nodiscard]] float GetIdentityPerCitizenChange() const { return m_IdentityPerCitizenChange; }
    // Linux XP2 RVA 0x285fd30
    [[nodiscard]] bool IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    std::uint32_t m_ProjectTypeHash{};

    // Linux XP2 RVA 0x21d72d0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

};
}
