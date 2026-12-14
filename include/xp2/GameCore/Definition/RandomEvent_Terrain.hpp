#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent_Terrain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2209b40
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2209b80
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2246120
    RandomEvent_Terrain();
    // XP2 declaration 0x2246180
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227f870
    // XP2 declaration 0x227f8a0
    virtual ~RandomEvent_Terrain();
    // XP2 declaration 0x229d340
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22fab40
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231dbd0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_RandomEventTypeHash;  // 0x18
    uint32_t m_TerrainTypeHash;  // 0x1c
    String::Basic m_RandomEventType;  // 0x20
    String::Basic m_TerrainType;  // 0x28
};

} // namespace xp2::GameCore::Definition
