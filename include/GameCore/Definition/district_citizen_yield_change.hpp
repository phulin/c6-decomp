#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_CitizenYieldChange : public IProperties {
public:
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6950
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6940
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

};
}
