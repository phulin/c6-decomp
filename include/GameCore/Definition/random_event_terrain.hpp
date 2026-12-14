#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Terrain : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229d340
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2246180
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fab40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    std::uint32_t m_TerrainTypeHash{};

    // Linux XP2 RVA 0x2974990
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }

    // XP2 declaration 0x2209b40
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209b80
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2246120
    static void Construct();
    // XP2 declaration 0x227f870
    // XP2 declaration 0x227f8a0
    void Destruct();
    // XP2 declaration 0x231dbd0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
