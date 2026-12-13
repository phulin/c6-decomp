#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationModifiers
namespace GameCore::Definition {
class CommemorationModifiers : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222a920
    CommemorationModifiers();
    // XP2 declaration 0x227a1b0
    // XP2 declaration 0x227a1e0
    virtual ~CommemorationModifiers();  // virtual slot 0
    // No separate body
    CommemorationModifiers(const GameCore::Definition::CommemorationModifiers &);
    // No separate body
    CommemorationModifiers(GameCore::Definition::CommemorationModifiers &&);
    // No separate body
    GameCore::Definition::CommemorationModifiers & operator=(const GameCore::Definition::CommemorationModifiers &);
    // No separate body
    GameCore::Definition::CommemorationModifiers & operator=(GameCore::Definition::CommemorationModifiers &&);
    // XP2 declaration 0x228b420
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a980
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b9650
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCommemorationType() const;
    // XP2 declaration 0x21f0490
    void SetCommemorationType(const char * commemorationType);
    // No separate body
    const char * GetModifierId() const;
    // XP2 declaration 0x21f04b0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231b4c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CommemorationType;  // offset 0x18
    String::Basic m_ModifierId;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CommemorationModifiersCollectionBuilder
namespace GameCore::Definition {
class CommemorationModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f04d0
    static GameCore::Definition::CommemorationModifiers * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0580
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
