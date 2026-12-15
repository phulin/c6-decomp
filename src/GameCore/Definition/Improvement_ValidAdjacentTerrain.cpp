#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200660
void Improvement_ValidAdjacentTerrain::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200680
void Improvement_ValidAdjacentTerrain::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
}

// Linux XP2 RVA 0x223c6e0
Improvement_ValidAdjacentTerrain::Improvement_ValidAdjacentTerrain() = default;

// Linux XP2 RVA 0x227d820
// Linux XP2 RVA 0x227d850
Improvement_ValidAdjacentTerrain::~Improvement_ValidAdjacentTerrain() = default;

// Linux XP2 RVA 0x231cb40
void Improvement_ValidAdjacentTerrain::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2297bf0
    [[nodiscard]] std::int32_t Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223c740
    void Improvement_ValidAdjacentTerrain::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22dfcf0
    void Improvement_ValidAdjacentTerrain::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2298d00
    void Improvement_ValidAdjacentTerrain::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2298d30
    void Improvement_ValidAdjacentTerrain::SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }

    // Linux XP2 RVA 0x2a3e460
    [[nodiscard]] const Terrain* Improvement_ValidAdjacentTerrain::GetTerrainReference() const { return m_TerrainReference; }

}
