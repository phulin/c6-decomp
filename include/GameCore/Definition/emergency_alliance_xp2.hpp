#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class EmergencyAlliance_XP2 : public IProperties {
public:
    bool m_Hostile{};
    bool m_NoCongress{};

    // Linux XP2 RVA 0x21d5ad0
    [[nodiscard]] bool IsHostile() const { return m_Hostile; }
    // Linux XP2 RVA 0x2938be0
    [[nodiscard]] bool IsNoCongress() const { return m_NoCongress; }

    std::uint32_t m_EmergencyTypeHash{};

    // Linux XP2 RVA 0x2053d00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EmergencyTypeHash; }

};
}
