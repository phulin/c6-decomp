#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Terrain_YieldChange : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x23232d0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2272840
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230bca0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2272850
    void SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }
    // Linux XP2 RVA 0x23232f0
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    std::uint32_t m_TerrainTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf69e0
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }
    // Linux XP2 RVA 0x2bf6a10
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf69f0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    // XP2 declaration 0x2219fe0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x221a020
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x22727e0
    static void Construct();
    // XP2 declaration 0x2280e80
    // XP2 declaration 0x2280eb0
    void Destruct();
    // XP2 declaration 0x231e9d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
