#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Terrain_YieldChange : public IProperties {
public:
    std::uint32_t m_TerrainTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf69e0
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }
    // Linux XP2 RVA 0x2bf6a10
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf69f0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain_YieldChange
    // XP2 declaration 0x22727e0
    Terrain_YieldChange();
    // XP2 declaration 0x2280e80
    // XP2 declaration 0x2280eb0
    virtual ~Terrain_YieldChange();  // virtual slot 0
    // No separate body
    Terrain_YieldChange(const GameCore::Definition::Terrain_YieldChange &);
    // No separate body
    Terrain_YieldChange(GameCore::Definition::Terrain_YieldChange &&);
    // No separate body
    GameCore::Definition::Terrain_YieldChange & operator=(const GameCore::Definition::Terrain_YieldChange &);
    // No separate body
    GameCore::Definition::Terrain_YieldChange & operator=(GameCore::Definition::Terrain_YieldChange &&);
    // XP2 declaration 0x23232d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2272840
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230bca0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetTerrainType() const;
    // XP2 declaration 0x2219fe0
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2272850
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x221a020
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x23232f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231e9d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_TerrainType;  // offset 0x28
    String::Basic m_YieldType;  // offset 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain_YieldChangeCollectionBuilder
namespace GameCore::Definition {
class Terrain_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x221a060
    static GameCore::Definition::Terrain_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a120
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a130
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Terrain_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Terrain_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23232c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23232e0
    static void AssignProperty(GameCore::Definition::Terrain_YieldChange * terrain_YieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
