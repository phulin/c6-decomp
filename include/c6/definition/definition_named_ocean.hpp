#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOcean
namespace GameCore::Definition {
class NamedOcean : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2240330
    NamedOcean();
    // XP2 declaration 0x227e430
    // XP2 declaration 0x227e470
    virtual ~NamedOcean();  // virtual slot 0
    // No separate body
    NamedOcean(const GameCore::Definition::NamedOcean &);
    // No separate body
    NamedOcean(GameCore::Definition::NamedOcean &&);
    // No separate body
    GameCore::Definition::NamedOcean & operator=(const GameCore::Definition::NamedOcean &);
    // No separate body
    GameCore::Definition::NamedOcean & operator=(GameCore::Definition::NamedOcean &&);
    // XP2 declaration 0x229a250
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22403a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2df2e30  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eafe0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22eb510  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d210
    const char * GetTypeName() const;
    // XP2 declaration 0x2df2a30
    const char * GetName() const;
    // XP2 declaration 0x2203e30
    void SetName(const char * name);
    // No separate body
    const char * GetNamedOceanType() const;
    // No separate body
    uint32 GetNamedOceanTypeHash() const;
    // XP2 declaration 0x2203e50
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2df2eb0  stock definition
    const GameCore::Definition::CivilizationReferenceCollection & GetOceanCivilizations() const;
    // XP2 declaration 0x229a270
    void SetOceanCivilizations(GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
    // XP2 declaration 0x231d1e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_NamedOceanTypeHash;  // offset 0x18
    String::Basic m_Name;  // offset 0x20
    String::Basic m_NamedOceanType;  // offset 0x28
    GameCore::Definition::CivilizationReferenceCollection m_OceanCivilizations;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCollectionBuilder
namespace GameCore::Definition {
class NamedOceanCollectionBuilder {
public:
    // XP2 declaration 0x2203e90
    static GameCore::Definition::NamedOcean * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203f40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203f50
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedOceanOceanCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedOceanOceanCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a220
    static const char * GetPropertySql();
    // XP2 declaration 0x229a260
    static void AssignProperty(GameCore::Definition::NamedOcean * namedOcean, GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
};
}
#endif // XP2 scaffold
