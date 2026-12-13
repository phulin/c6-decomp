#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::SavingType
namespace GameCore::Definition {
class SavingType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226dbc0
    SavingType();
    // XP2 declaration 0x2280170
    // XP2 declaration 0x22801a0
    virtual ~SavingType();  // virtual slot 0
    // No separate body
    SavingType(const GameCore::Definition::SavingType &);
    // No separate body
    SavingType(GameCore::Definition::SavingType &&);
    // No separate body
    GameCore::Definition::SavingType & operator=(const GameCore::Definition::SavingType &);
    // No separate body
    GameCore::Definition::SavingType & operator=(GameCore::Definition::SavingType &&);
    // XP2 declaration 0x210d560
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226dc00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210d550
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23020d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x23025f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e1f0
    const char * GetTypeName() const;
    // No separate body
    const char * GetSavingType() const;
    // No separate body
    uint32 GetSavingTypeHash() const;
    // XP2 declaration 0x2216ec0
    void SetSavingType(const char * savingType);
    // XP2 declaration 0x231e1c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_SavingTypeHash;  // offset 0x18
    String::Basic m_SavingType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::SavingTypeCollectionBuilder
namespace GameCore::Definition {
class SavingTypeCollectionBuilder {
public:
    // XP2 declaration 0x2216f00
    static GameCore::Definition::SavingType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216f90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
