#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_Terrain; }

namespace GameCore::Definition {

class RandomEvent_TerrainCollectionBuilder {
public:
    // XP2 declaration 0x2209bc0
    static GameCore::Definition::RandomEvent_Terrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2209c60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2209c70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_Terrain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::RandomEvent_Terrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent_Terrain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_Terrain::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_Terrain::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Terrain::SetTerrainType(const char * terrainType) {
    if (terrainType) {
        m_TerrainType = terrainType;
        m_TerrainTypeHash = GameCore::Utilities::MakeHash(terrainType);
    } else {
        m_TerrainType.Empty();
        m_TerrainTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_Terrain::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
