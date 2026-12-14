#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Happiness_XP1 : public IProperties {
public:
    std::uint32_t m_HappinessTypeHash{};
    std::int32_t m_IdentityPerTurnChange{};

    // Linux XP2 RVA 0x2be5940
    [[nodiscard]] std::int32_t GetIdentityPerTurnChange() const { return m_IdentityPerTurnChange; }
    // Linux XP2 RVA 0x22dc770
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_HappinessTypeHash; }

};
}
