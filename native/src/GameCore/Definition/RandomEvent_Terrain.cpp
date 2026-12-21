#include "String/BasicT.inl"
#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2246180
void GameCore::Definition::RandomEvent_Terrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229d340
int32 GameCore::Definition::RandomEvent_Terrain::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22fab40
void GameCore::Definition::RandomEvent_Terrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2974990
uint32 GameCore::Definition::RandomEvent_Terrain::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209b40
void RandomEvent_Terrain::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209b80
void RandomEvent_Terrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
        m_TerrainTypeHash = GameCore::Utilities::MakeHash(terrainType);
    } else {
        m_TerrainType.Empty();
        m_TerrainTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231dbd0
void RandomEvent_Terrain::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2246120
RandomEvent_Terrain::RandomEvent_Terrain() = default;

// Linux XP2 RVA 0x227f870
// Linux XP2 RVA 0x227f8a0
RandomEvent_Terrain::~RandomEvent_Terrain() = default;

} // namespace GameCore::Definition
