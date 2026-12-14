#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidAdjacentTerrain : public IProperties {
public:
    const Terrain* m_TerrainReference{};

    // Linux XP2 RVA 0x2a3e460
    [[nodiscard]] const Terrain* GetTerrainReference() const { return m_TerrainReference; }

};
}
