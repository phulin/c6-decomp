#include "String/BasicT.inl"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2272840
void GameCore::Definition::Terrain_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2272850
void GameCore::Definition::Terrain_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x230bca0
void GameCore::Definition::Terrain_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x23232d0
int32 GameCore::Definition::Terrain_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2bf69e0
uint32 GameCore::Definition::Terrain_YieldChange::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}

// Linux XP2 RVA 0x2bf69f0
uint32 GameCore::Definition::Terrain_YieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x2bf6a10
int32 GameCore::Definition::Terrain_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219fe0
void Terrain_YieldChange::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
        m_TerrainTypeHash = GameCore::Utilities::MakeHash(terrainType);
    } else {
        m_TerrainType.Empty();
        m_TerrainTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221a020
void Terrain_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231e9d0
void Terrain_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x23232f0
void Terrain_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x22727e0
Terrain_YieldChange::Terrain_YieldChange() = default;

// Linux XP2 RVA 0x2280e80
// Linux XP2 RVA 0x2280eb0
Terrain_YieldChange::~Terrain_YieldChange() = default;

} // namespace GameCore::Definition
