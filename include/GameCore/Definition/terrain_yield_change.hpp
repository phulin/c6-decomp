#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Terrain_YieldChange : public IProperties {
public:
    std::uint32_t m_TerrainTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf69e0
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }
    // Linux XP2 RVA 0x2bf6a10
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf69f0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

};
}
