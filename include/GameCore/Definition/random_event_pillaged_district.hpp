#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedDistrict : public IProperties {
public:
    std::uint32_t m_DistrictTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2a138e0
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x2a138d0
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

};
}
