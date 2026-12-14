#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_TradeRouteYield : public IProperties {
public:
    float m_YieldChangeAsDomesticDestination{};
    float m_YieldChangeAsInternationalDestination{};
    float m_YieldChangeAsOrigin{};
    const District* m_DistrictReference{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2c0d6d0
    [[nodiscard]] const District* GetDistrictReference() const { return m_DistrictReference; }
    // Linux XP2 RVA 0x2c0d6f0
    [[nodiscard]] float GetYieldChangeAsDomesticDestination() const { return m_YieldChangeAsDomesticDestination; }
    // Linux XP2 RVA 0x2c0d700
    [[nodiscard]] float GetYieldChangeAsInternationalDestination() const { return m_YieldChangeAsInternationalDestination; }
    // Linux XP2 RVA 0x2c0d6e0
    [[nodiscard]] float GetYieldChangeAsOrigin() const { return m_YieldChangeAsOrigin; }
    // Linux XP2 RVA 0x2c0d6c0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

};
}
