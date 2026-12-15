#include "GameCore/Definition/RandomEvent_Terrain.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209b40
void RandomEvent_Terrain::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2209b80
void RandomEvent_Terrain::SetTerrainType(const char* terrainType) {
    m_TerrainType = terrainType ? terrainType : "";
    m_TerrainTypeHash = terrainType ? GameCore::Utilities::MakeHash(terrainType) : 0;
}

// Linux XP2 RVA 0x2246120
RandomEvent_Terrain::RandomEvent_Terrain() = default;

// Linux XP2 RVA 0x227f870
// Linux XP2 RVA 0x227f8a0
RandomEvent_Terrain::~RandomEvent_Terrain() = default;

// Linux XP2 RVA 0x231dbd0
void RandomEvent_Terrain::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229d340
    [[nodiscard]] std::int32_t RandomEvent_Terrain::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2246180
    void RandomEvent_Terrain::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fab40
    void RandomEvent_Terrain::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2974990
    [[nodiscard]] std::uint32_t RandomEvent_Terrain::GetTerrainTypeHash() const { return m_TerrainTypeHash; }

}
