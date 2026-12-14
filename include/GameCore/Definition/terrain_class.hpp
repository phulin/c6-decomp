#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class TerrainClass : public IProperties {
public:
    std::string m_TerrainClassType{};

    // Linux XP2 RVA 0x231ea30
    [[nodiscard]] const char* GetTypeName() const { return m_TerrainClassType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TerrainClassTypeHash{};

    // Linux XP2 RVA 0x295bb20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x24272a0
    [[nodiscard]] std::uint32_t GetTerrainClassTypeHash() const { return m_TerrainClassTypeHash; }
    // Linux XP2 RVA 0x230c4f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TerrainClassTypeHash; }

};
}
