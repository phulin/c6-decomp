#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2219fe0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x221a020
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x22727e0
    static void Construct();
    // XP2 declaration 0x2272840
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2272850
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2280e80
    // XP2 declaration 0x2280eb0
    void Destruct();
    // XP2 declaration 0x230bca0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e9d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x23232d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x23232f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
};
}
