#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCivilization
namespace GameCore::Definition {
class NamedOceanCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22404e0
    NamedOceanCivilization();
    // XP2 declaration 0x227e490
    // XP2 declaration 0x227e4c0
    virtual ~NamedOceanCivilization();  // virtual slot 0
    // No separate body
    NamedOceanCivilization(const GameCore::Definition::NamedOceanCivilization &);
    // No separate body
    NamedOceanCivilization(GameCore::Definition::NamedOceanCivilization &&);
    // No separate body
    GameCore::Definition::NamedOceanCivilization & operator=(const GameCore::Definition::NamedOceanCivilization &);
    // No separate body
    GameCore::Definition::NamedOceanCivilization & operator=(GameCore::Definition::NamedOceanCivilization &&);
    // XP2 declaration 0x229a2b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2240540
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eb7f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2e10  stock definition
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203f70
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetNamedOceanType() const;
    // XP2 declaration 0x2203f90
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2df2e20
    const GameCore::Definition::NamedOcean * GetNamedOceanReference() const;
    // XP2 declaration 0x229a320
    void SetNamedOceanReference(const GameCore::Definition::NamedOcean * namedOceanReference);
    // XP2 declaration 0x231d220
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CivilizationType;  // offset 0x18
    String::Basic m_NamedOceanType;  // offset 0x20
    const GameCore::Definition::NamedOcean * m_NamedOceanReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCivilizationCollectionBuilder
namespace GameCore::Definition {
class NamedOceanCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2203fb0
    static GameCore::Definition::NamedOceanCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204050
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204060
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder
namespace GameCore::Definition {
class NamedOceanCivilizationNamedOceanReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedOceanCivilizationNamedOceanReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a280
    static const char * GetPropertySql();
    // XP2 declaration 0x229a310
    static void AssignProperty(GameCore::Definition::NamedOceanCivilization * namedOceanCivilization, const GameCore::Definition::NamedOcean * namedOceanReference);
};
}
#endif // XP2 scaffold
