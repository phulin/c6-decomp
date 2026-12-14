#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Feature : public IProperties {
public:
    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x29749e0
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x29749d0
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

};
}
