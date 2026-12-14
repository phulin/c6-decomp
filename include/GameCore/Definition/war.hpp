#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class War : public IProperties {
public:
    std::uint32_t m_WarTypeHash{};

    // Linux XP2 RVA 0x2319660
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_WarTypeHash; }
    // Linux XP2 RVA 0x2c6db10
    [[nodiscard]] std::uint32_t GetWarTypeHash() const { return m_WarTypeHash; }

};
}
