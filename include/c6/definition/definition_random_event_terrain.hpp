#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Terrain : public IProperties {
public:
    std::uint32_t m_TerrainTypeHash{};

    // Linux XP2 RVA 0x2974990
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_Terrain
    // XP2 declaration 0x2246120
    RandomEvent_Terrain();
    // XP2 declaration 0x227f870
    // XP2 declaration 0x227f8a0
    virtual ~RandomEvent_Terrain();  // virtual slot 0
    // No separate body
    RandomEvent_Terrain(const GameCore::Definition::RandomEvent_Terrain &);
    // No separate body
    RandomEvent_Terrain(GameCore::Definition::RandomEvent_Terrain &&);
    // No separate body
    GameCore::Definition::RandomEvent_Terrain & operator=(const GameCore::Definition::RandomEvent_Terrain &);
    // No separate body
    GameCore::Definition::RandomEvent_Terrain & operator=(GameCore::Definition::RandomEvent_Terrain &&);
    // XP2 declaration 0x229d340
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2246180
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fab40
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetRandomEventType() const;
    // No separate body
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209b40
    void SetRandomEventType(const char * randomEventType);
    // No separate body
    const char * GetTerrainType() const;
    // XP2 declaration 0x2209b80
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x231dbd0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_RandomEventTypeHash;  // offset 0x18
    String::Basic m_RandomEventType;  // offset 0x20
    String::Basic m_TerrainType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent_TerrainCollectionBuilder
namespace GameCore::Definition {
class RandomEvent_TerrainCollectionBuilder {
public:
    // XP2 declaration 0x2209bc0
    static GameCore::Definition::RandomEvent_Terrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209c60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209c70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
