#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219fe0
void Terrain_YieldChange::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
    m_TerrainTypeHash = terrainType ? GameCore::Utilities::MakeHash(terrainType) : 0;
}

// Linux XP2 RVA 0x221a020
void Terrain_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x22727e0
Terrain_YieldChange::Terrain_YieldChange() = default;

// Linux XP2 RVA 0x2280e80
// Linux XP2 RVA 0x2280eb0
Terrain_YieldChange::~Terrain_YieldChange() = default;

// Linux XP2 RVA 0x231e9d0
void Terrain_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x23232d0
    [[nodiscard]] std::int32_t Terrain_YieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2272840
    void Terrain_YieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230bca0
    void Terrain_YieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2272850
    void Terrain_YieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x23232f0
    void Terrain_YieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2bf69e0
    [[nodiscard]] std::uint32_t Terrain_YieldChange::GetTerrainTypeHash() const { return m_TerrainTypeHash; }

    // Linux XP2 RVA 0x2bf6a10
    [[nodiscard]] std::int32_t Terrain_YieldChange::GetYieldChange() const { return m_YieldChange; }

    // Linux XP2 RVA 0x2bf69f0
    [[nodiscard]] std::uint32_t Terrain_YieldChange::GetYieldTypeHash() const { return m_YieldTypeHash; }

}
