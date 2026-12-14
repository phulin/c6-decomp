#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DeforestationEffect : public IProperties {
public:
    float m_MaxAverageDeforestation{};

    // Linux XP2 RVA 0x29743d0
    [[nodiscard]] float GetMaxAverageDeforestation() const { return m_MaxAverageDeforestation; }

    std::int32_t m_CO2PercentModifier{};

    // Linux XP2 RVA 0x29743e0
    [[nodiscard]] std::int32_t GetCO2PercentModifier() const { return m_CO2PercentModifier; }

};
}
