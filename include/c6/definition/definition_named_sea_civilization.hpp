#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCivilization
namespace GameCore::Definition {
class NamedSeaCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2240b20
    NamedSeaCivilization();
    // XP2 declaration 0x227e5f0
    // XP2 declaration 0x227e620
    virtual ~NamedSeaCivilization();  // virtual slot 0
    // No separate body
    NamedSeaCivilization(const GameCore::Definition::NamedSeaCivilization &);
    // No separate body
    NamedSeaCivilization(GameCore::Definition::NamedSeaCivilization &&);
    // No separate body
    GameCore::Definition::NamedSeaCivilization & operator=(const GameCore::Definition::NamedSeaCivilization &);
    // No separate body
    GameCore::Definition::NamedSeaCivilization & operator=(GameCore::Definition::NamedSeaCivilization &&);
    // XP2 declaration 0x229a4d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2240b80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ece50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2f50  stock definition
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2204410
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetNamedSeaType() const;
    // XP2 declaration 0x2204430
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2df2f60
    const GameCore::Definition::NamedSea * GetNamedSeaReference() const;
    // XP2 declaration 0x229a540
    void SetNamedSeaReference(const GameCore::Definition::NamedSea * namedSeaReference);
    // XP2 declaration 0x231d2c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CivilizationType;  // offset 0x18
    String::Basic m_NamedSeaType;  // offset 0x20
    const GameCore::Definition::NamedSea * m_NamedSeaReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCivilizationCollectionBuilder
namespace GameCore::Definition {
class NamedSeaCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2204450
    static GameCore::Definition::NamedSeaCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22044f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204500
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder
namespace GameCore::Definition {
class NamedSeaCivilizationNamedSeaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedSeaCivilizationNamedSeaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a4a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a530
    static void AssignProperty(GameCore::Definition::NamedSeaCivilization * namedSeaCivilization, const GameCore::Definition::NamedSea * namedSeaReference);
};
}
#endif // XP2 scaffold
