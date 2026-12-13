#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class TerrainClass : public IProperties {
public:
    std::string m_TerrainClassType{};

    // Linux XP2 RVA 0x231ea30
    [[nodiscard]] const char* GetTypeName() const { return m_TerrainClassType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TerrainClassTypeHash{};

    // Linux XP2 RVA 0x295bb20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x24272a0
    [[nodiscard]] std::uint32_t GetTerrainClassTypeHash() const { return m_TerrainClassTypeHash; }
    // Linux XP2 RVA 0x230c4f0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TerrainClassTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::TerrainClass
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
    // XP2 declaration 0x230bfc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x295bc90
    const char * GetName() const;
    // No separate body
    uint32 GetNameHash() const;
    // XP2 declaration 0x2219e90
    void SetName(const char * name);
    // No separate body
    const char * GetTerrainClassType() const;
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
    uint32 m_NameHash;  // offset 0x18
    String::Basic m_Name;  // offset 0x20
    GameCore::Definition::TerrainReferenceCollection m_Terrains;  // offset 0x30
#endif // XP2 scaffold
};
}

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
