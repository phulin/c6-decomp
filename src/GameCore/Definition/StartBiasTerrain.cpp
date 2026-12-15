#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217f80
void StartBiasTerrain::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x2217fc0
void StartBiasTerrain::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
}

// Linux XP2 RVA 0x226eb70
StartBiasTerrain::StartBiasTerrain() = default;

// Linux XP2 RVA 0x2280540
// Linux XP2 RVA 0x2280570
StartBiasTerrain::~StartBiasTerrain() = default;

// Linux XP2 RVA 0x231e510
void StartBiasTerrain::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228aca0
    [[nodiscard]] std::int32_t StartBiasTerrain::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226ebd0
    void StartBiasTerrain::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23062d0
    void StartBiasTerrain::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226ebe0
    void StartBiasTerrain::SetTier(std::int32_t tier) { m_Tier = tier; }

    // Linux XP2 RVA 0x2321080
    void StartBiasTerrain::SetCivilizationReference(const Civilization* civilizationReference) { m_CivilizationReference = civilizationReference; }

    // Linux XP2 RVA 0x23210b0
    void StartBiasTerrain::SetTerrainReference(const Terrain* terrainReference) { m_TerrainReference = terrainReference; }

    [[nodiscard]] const Civilization* StartBiasTerrain::civilization_reference() const { return m_CivilizationReference; }

    [[nodiscard]] const Terrain* StartBiasTerrain::terrain_reference() const { return m_TerrainReference; }

}
