#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Terrain.hpp"

// Linux XP2 RVA 0x223d190
void GameCore::Definition::Improvement_ValidTerrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2298f00
int32 GameCore::Definition::Improvement_ValidTerrain::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e08f0
void GameCore::Definition::Improvement_ValidTerrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2a3e170
uint32 GameCore::Definition::Improvement_ValidTerrain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2194d00
const GameCore::Definition::Improvement * Improvement_ValidTerrain::GetImprovementReference() const { return m_ImprovementReference; }

// Linux XP2 RVA 0x2200c80
void Improvement_ValidTerrain::SetImprovementType(const char * improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.Empty();
}

// Linux XP2 RVA 0x2200ca0
void Improvement_ValidTerrain::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200d00
void Improvement_ValidTerrain::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2200d60
void Improvement_ValidTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) m_TerrainType = terrainType;
    else m_TerrainType.Empty();
}

// Linux XP2 RVA 0x2298f20
void Improvement_ValidTerrain::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }

// Linux XP2 RVA 0x2298f50
void Improvement_ValidTerrain::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2298f80
void Improvement_ValidTerrain::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x2298fb0
void Improvement_ValidTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }

// Linux XP2 RVA 0x231cb80
void Improvement_ValidTerrain::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2a3e180
const char * Improvement_ValidTerrain::GetTerrainType() const { return m_TerrainType.c_str(); }

// Linux XP2 RVA 0x2a3e190
const char * Improvement_ValidTerrain::GetImprovementType() const { return m_ImprovementType.c_str(); }

// Linux XP2 RVA 0x2a3e1a0
const GameCore::Definition::Civic * Improvement_ValidTerrain::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x2a3e1b0
const GameCore::Definition::Technology * Improvement_ValidTerrain::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x2a3e210
const char * Improvement_ValidTerrain::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2a3e240
const char * Improvement_ValidTerrain::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x223d100
Improvement_ValidTerrain::Improvement_ValidTerrain() = default;

// Linux XP2 RVA 0x227d970
// Linux XP2 RVA 0x227d9b0
Improvement_ValidTerrain::~Improvement_ValidTerrain() = default;

} // namespace GameCore::Definition
