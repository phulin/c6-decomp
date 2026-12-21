#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasTerrain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226ebd0
void GameCore::Definition::StartBiasTerrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226ebe0
void GameCore::Definition::StartBiasTerrain::SetTier(int32 tier) {
    this->m_Tier = tier;
}

// Linux XP2 RVA 0x228aca0
int32 GameCore::Definition::StartBiasTerrain::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x23062d0
void GameCore::Definition::StartBiasTerrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217f80
void StartBiasTerrain::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217fc0
void StartBiasTerrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
    } else {
        m_TerrainType.Empty();
    }
}

// Linux XP2 RVA 0x231e510
void StartBiasTerrain::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2321080
void StartBiasTerrain::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }

// Linux XP2 RVA 0x23210b0
void StartBiasTerrain::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }

// Linux XP2 RVA 0x226eb70
StartBiasTerrain::StartBiasTerrain() = default;

// Linux XP2 RVA 0x2280540
// Linux XP2 RVA 0x2280570
StartBiasTerrain::~StartBiasTerrain() = default;

} // namespace GameCore::Definition
