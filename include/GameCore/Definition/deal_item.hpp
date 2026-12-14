#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DealItem : public IProperties {
public:
    bool m_AllowDurationTrade{};

    // Linux XP2 RVA 0x2c70eb0
    [[nodiscard]] bool IsAllowDurationTrade() const { return m_AllowDurationTrade; }

    std::uint32_t m_DealItemTypeHash{};

    // Linux XP2 RVA 0x22bb7f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DealItemTypeHash; }

};
}
