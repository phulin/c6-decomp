#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Terrain_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TerrainTypeHash;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_TerrainType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x22727e0
    Terrain_YieldChange() = default;
    // XP2 declaration 0x2280e80
    // XP2 declaration 0x2280eb0
    virtual ~Terrain_YieldChange();
    Terrain_YieldChange(const GameCore::Definition::Terrain_YieldChange &);
    Terrain_YieldChange(GameCore::Definition::Terrain_YieldChange &&);
    GameCore::Definition::Terrain_YieldChange & operator=(const GameCore::Definition::Terrain_YieldChange &);
    GameCore::Definition::Terrain_YieldChange & operator=(GameCore::Definition::Terrain_YieldChange &&);
    // XP2 declaration 0x23232d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2272840
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230bca0
    void SetCollectionIndex(uint32 index);
    const char * GetTerrainType() const;
    // XP2 declaration 0x2bf69e0
    uint32 GetTerrainTypeHash() const;
    // XP2 declaration 0x2219fe0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2bf6a10
    int32 GetYieldChange() const;
    // XP2 declaration 0x2272850
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bf69f0
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x221a020
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x23232f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231e9d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
