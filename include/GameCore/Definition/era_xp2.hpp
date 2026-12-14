#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Era_XP2 : public IProperties {
public:
    std::optional<std::int32_t> m_EraScoreThresholdShift{};
    std::optional<std::int32_t> m_TradeRouteMinimumEndTurnChange{};

    // Linux XP2 RVA 0x299e430
    [[nodiscard]] std::optional<std::int32_t> GetEraScoreThresholdShift() const { return m_EraScoreThresholdShift; }
    // Linux XP2 RVA 0x2c0d800
    [[nodiscard]] std::optional<std::int32_t> GetTradeRouteMinimumEndTurnChange() const { return m_TradeRouteMinimumEndTurnChange; }

    std::uint32_t m_EraTypeHash{};
    std::int32_t m_GrievanceDecayRate{};

    // Linux XP2 RVA 0x29889e0
    [[nodiscard]] std::int32_t GetGrievanceDecayRate() const { return m_GrievanceDecayRate; }
    // Linux XP2 RVA 0x22c9a00
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_EraTypeHash; }

};
}
