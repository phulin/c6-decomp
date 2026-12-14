#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_YieldPerEra : public IProperties {
public:
    std::uint32_t m_BuildingTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x289c3a0
    [[nodiscard]] std::uint32_t GetBuildingTypeHash() const { return m_BuildingTypeHash; }
    // Linux XP2 RVA 0x289c3c0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x289c3b0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

};
}
