#include "GameCore/Definition/Improvement_ValidTerrain.hpp"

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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2298f00
    [[nodiscard]] std::int32_t Improvement_ValidTerrain::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223d190
    void Improvement_ValidTerrain::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e08f0
    void Improvement_ValidTerrain::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2194d00
    [[nodiscard]] const Improvement* Improvement_ValidTerrain::GetImprovementReference() const { return m_ImprovementReference; }

    // Linux XP2 RVA 0x2298f20
    void Improvement_ValidTerrain::SetImprovementReference(const Improvement* improvementReference) { m_ImprovementReference = improvementReference; }

    // Linux XP2 RVA 0x2298f50
    void Improvement_ValidTerrain::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2298f80
    void Improvement_ValidTerrain::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x2298fb0
    void Improvement_ValidTerrain::SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }

    // Linux XP2 RVA 0x2a3e190
    [[nodiscard]] const char* Improvement_ValidTerrain::GetImprovementType() const { return m_ImprovementType.c_str(); }

    // Linux XP2 RVA 0x2a3e210
    [[nodiscard]] const char* Improvement_ValidTerrain::GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x2a3e1a0
    [[nodiscard]] const Civic* Improvement_ValidTerrain::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2a3e240
    [[nodiscard]] const char* Improvement_ValidTerrain::GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x2a3e1b0
    [[nodiscard]] const Technology* Improvement_ValidTerrain::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x2a3e180
    [[nodiscard]] const char* Improvement_ValidTerrain::GetTerrainType() const { return m_TerrainType.c_str(); }

    // Linux XP2 RVA 0x2a3e170
    [[nodiscard]] std::uint32_t Improvement_ValidTerrain::GetCollectionIndex() const { return m_CollectionIndex; }

}
