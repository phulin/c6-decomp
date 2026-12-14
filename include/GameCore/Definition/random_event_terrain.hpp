#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Terrain : public IProperties {
public:
    std::uint32_t m_TerrainTypeHash{};

    // Linux XP2 RVA 0x2974990
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }

public:
    // XP2 declaration 0x2209b40
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209b80
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2246120
    static void Construct();
    // XP2 declaration 0x2246180
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f870
    // XP2 declaration 0x227f8a0
    void Destruct();
    // XP2 declaration 0x229d340
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fab40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dbd0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
