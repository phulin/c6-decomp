#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiver
namespace GameCore::Definition {
class NamedRiver : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2240650
    NamedRiver();
    // XP2 declaration 0x227e4e0
    // XP2 declaration 0x227e520
    virtual ~NamedRiver();  // virtual slot 0
    // No separate body
    NamedRiver(const GameCore::Definition::NamedRiver &);
    // No separate body
    NamedRiver(GameCore::Definition::NamedRiver &&);
    // No separate body
    GameCore::Definition::NamedRiver & operator=(const GameCore::Definition::NamedRiver &);
    // No separate body
    GameCore::Definition::NamedRiver & operator=(GameCore::Definition::NamedRiver &&);
    // XP2 declaration 0x229a360
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22406c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295dd30  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ebb10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ec040  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d260
    const char * GetTypeName() const;
    // XP2 declaration 0x295dea0
    const char * GetName() const;
    // XP2 declaration 0x2204080
    void SetName(const char * name);
    // No separate body
    const char * GetNamedRiverType() const;
    // No separate body
    uint32 GetNamedRiverTypeHash() const;
    // XP2 declaration 0x22040a0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2dea2f0  stock definition
    const GameCore::Definition::CivilizationReferenceCollection & GetRiverCivilizations() const;
    // XP2 declaration 0x229a380
    void SetRiverCivilizations(GameCore::Definition::CivilizationReferenceCollection && riverCivilizations);
    // XP2 declaration 0x231d230
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_NamedRiverTypeHash;  // offset 0x18
    String::Basic m_Name;  // offset 0x20
    String::Basic m_NamedRiverType;  // offset 0x28
    GameCore::Definition::CivilizationReferenceCollection m_RiverCivilizations;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCollectionBuilder
namespace GameCore::Definition {
class NamedRiverCollectionBuilder {
public:
    // XP2 declaration 0x22040e0
    static GameCore::Definition::NamedRiver * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204190
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22041a0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder
namespace GameCore::Definition {
class NamedRiverRiverCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedRiverRiverCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a330
    static const char * GetPropertySql();
    // XP2 declaration 0x229a370
    static void AssignProperty(GameCore::Definition::NamedRiver * namedRiver, GameCore::Definition::CivilizationReferenceCollection && riverCivilizations);
};
}
#endif // XP2 scaffold
