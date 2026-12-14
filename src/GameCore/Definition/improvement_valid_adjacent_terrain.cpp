#include "GameCore/Definition/improvement_valid_adjacent_terrain.hpp"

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
