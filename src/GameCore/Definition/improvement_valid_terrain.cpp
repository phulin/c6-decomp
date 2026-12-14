#include "GameCore/Definition/improvement_valid_terrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200c80
void Improvement_ValidTerrain::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200ca0
void Improvement_ValidTerrain::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x2200d00
void Improvement_ValidTerrain::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x2200d60
void Improvement_ValidTerrain::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
}

// Linux XP2 RVA 0x223d100
Improvement_ValidTerrain::Improvement_ValidTerrain() = default;

// Linux XP2 RVA 0x227d970
// Linux XP2 RVA 0x227d9b0
Improvement_ValidTerrain::~Improvement_ValidTerrain() = default;

// Linux XP2 RVA 0x231cb80
void Improvement_ValidTerrain::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
