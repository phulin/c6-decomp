#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_PillagedBuilding : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};

    // Linux XP2 RVA 0x2a13910
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x2a13920
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

};
}
