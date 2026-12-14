#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Frequency : public IProperties {
public:
    float m_OccurrencesPerGame{};

    // Linux XP2 RVA 0x29aabb0
    [[nodiscard]] float GetOccurrencesPerGame() const { return m_OccurrencesPerGame; }

    std::uint32_t m_RealismSettingTypeHash{};

    // Linux XP2 RVA 0x29aaba0
    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

};
}
