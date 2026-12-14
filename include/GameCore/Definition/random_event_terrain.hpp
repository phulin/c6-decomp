#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Terrain : public IProperties {
public:
    std::uint32_t m_TerrainTypeHash{};

    // Linux XP2 RVA 0x2974990
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }

};
}
