#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Yield : public IProperties {
public:
    std::optional<std::int32_t> m_Turn{};
    bool m_ReplaceFeature{};

    // Linux XP2 RVA 0x2974dd0
    [[nodiscard]] std::optional<std::int32_t> GetTurn() const { return m_Turn; }
    // Linux XP2 RVA 0x2974df0
    [[nodiscard]] bool IsReplaceFeature() const { return m_ReplaceFeature; }

    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_Amount{};
    std::int32_t m_Percentage{};

    // Linux XP2 RVA 0x2974b20
    [[nodiscard]] std::int32_t GetAmount() const { return m_Amount; }
    // Linux XP2 RVA 0x2974e00
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x2974b00
    [[nodiscard]] std::int32_t GetPercentage() const { return m_Percentage; }
    // Linux XP2 RVA 0x2974b10
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

};
}
