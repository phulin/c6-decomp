#include "String/BasicT.inl"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"

// Linux XP2 RVA 0x223c740
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2297bf0
int32 GameCore::Definition::Improvement_ValidAdjacentTerrain::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22dfcf0
void GameCore::Definition::Improvement_ValidAdjacentTerrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200660
void Improvement_ValidAdjacentTerrain::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
    } else {
        m_ImprovementType.Empty();
    }
}

// Linux XP2 RVA 0x2200680
void Improvement_ValidAdjacentTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
    } else {
        m_TerrainType.Empty();
    }
}

// Linux XP2 RVA 0x2298d00
void Improvement_ValidAdjacentTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x2298d30
void Improvement_ValidAdjacentTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }

// Linux XP2 RVA 0x231cb40
void Improvement_ValidAdjacentTerrain::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a3e460
const GameCore::Definition::Terrain * Improvement_ValidAdjacentTerrain::GetTerrainReference() const { return m_TerrainReference; }

// Linux XP2 RVA 0x223c6e0
Improvement_ValidAdjacentTerrain::Improvement_ValidAdjacentTerrain() = default;

// Linux XP2 RVA 0x227d820
// Linux XP2 RVA 0x227d850
Improvement_ValidAdjacentTerrain::~Improvement_ValidAdjacentTerrain() = default;

} // namespace GameCore::Definition
