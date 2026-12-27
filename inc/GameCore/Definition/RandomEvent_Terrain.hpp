#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_Terrain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RandomEventTypeHash;
    uint32 m_TerrainTypeHash;
    ::String::Basic m_RandomEventType;
    ::String::Basic m_TerrainType;
public:
    // XP2 declaration 0x2246120
    RandomEvent_Terrain() = default;
    // XP2 declaration 0x227f870
    // XP2 declaration 0x227f8a0
    virtual ~RandomEvent_Terrain();
    RandomEvent_Terrain(const GameCore::Definition::RandomEvent_Terrain &);
    RandomEvent_Terrain(GameCore::Definition::RandomEvent_Terrain &&);
    GameCore::Definition::RandomEvent_Terrain & operator=(const GameCore::Definition::RandomEvent_Terrain &);
    GameCore::Definition::RandomEvent_Terrain & operator=(GameCore::Definition::RandomEvent_Terrain &&);
    // XP2 declaration 0x229d340
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2246180
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fab40
    void SetCollectionIndex(uint32 index);
    const char * GetRandomEventType() const;
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209b40
    void SetRandomEventType(const char * randomEventType);
    const char * GetTerrainType() const;
    // XP2 declaration 0x2974990
    uint32 GetTerrainTypeHash() const;
    // XP2 declaration 0x2209b80
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x231dbd0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
