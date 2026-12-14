#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_MODE : public IProperties {
public:
    std::uint32_t m_ProjectTypeHash{};
    std::uint32_t m_ResourceTypeHash{};

    // Linux XP2 RVA 0x285fe30
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }
    // Linux XP2 RVA 0x22f2490
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ProjectTypeHash; }

};
}
