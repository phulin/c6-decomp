#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainClass
namespace GameCore::Definition {
class TerrainClass : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2272630
    TerrainClass();
    // XP2 declaration 0x2280e20
    // XP2 declaration 0x2280e60
    virtual ~TerrainClass();  // virtual slot 0
    // No separate body
    TerrainClass(const GameCore::Definition::TerrainClass &);
    // No separate body
    TerrainClass(GameCore::Definition::TerrainClass &&);
    // No separate body
    GameCore::Definition::TerrainClass & operator=(const GameCore::Definition::TerrainClass &);
    // No separate body
    GameCore::Definition::TerrainClass & operator=(GameCore::Definition::TerrainClass &&);
    // XP2 declaration 0x2322c90
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22726a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295bb20  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230bfc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230c4f0  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ea30  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x295bc90
    const char * GetName() const;
    // No separate body
    uint32 GetNameHash() const;
    // XP2 declaration 0x2219e90
    void SetName(const char * name);
    // No separate body
    const char * GetTerrainClassType() const;
    // XP2 declaration 0x24272a0  stock definition
    uint32 GetTerrainClassTypeHash() const;
    // XP2 declaration 0x2219ed0
    void SetTerrainClassType(const char * terrainClassType);
    // No separate body
    const GameCore::Definition::TerrainReferenceCollection & GetTerrains() const;
    // XP2 declaration 0x23232b0
    void SetTerrains(GameCore::Definition::TerrainReferenceCollection && terrains);
    // XP2 declaration 0x231ea00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_NameHash;  // offset 0x18
    uint32 m_TerrainClassTypeHash;  // offset 0x1c
    String::Basic m_Name;  // offset 0x20
    String::Basic m_TerrainClassType;  // offset 0x28
    GameCore::Definition::TerrainReferenceCollection m_Terrains;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainClassCollectionBuilder
namespace GameCore::Definition {
class TerrainClassCollectionBuilder {
public:
    // XP2 declaration 0x2219f10
    static GameCore::Definition::TerrainClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219fc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219fd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainClassTerrainsPropertyBuilder
namespace GameCore::Definition {
class TerrainClassTerrainsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TerrainClassTerrainsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain> > {
public:
    // XP2 declaration 0x2323290
    static const char * GetPropertySql();
    // XP2 declaration 0x23232a0
    static void AssignProperty(GameCore::Definition::TerrainClass * terrainClass, GameCore::Definition::TerrainReferenceCollection && terrains);
};
}
#endif // XP2 scaffold
