#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class StartEra_XP2 : public IProperties {
public:
    std::uint32_t m_EraTypeHash{};
    std::int32_t m_DiploVP{};

    // Linux XP2 RVA 0x2b2c3b0
    [[nodiscard]] std::int32_t GetDiploVP() const { return m_DiploVP; }
    // Linux XP2 RVA 0x2307350
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }

};
}
