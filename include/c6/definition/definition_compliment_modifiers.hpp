#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ComplimentModifiers
namespace GameCore::Definition {
class ComplimentModifiers : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222af10
    ComplimentModifiers();
    // XP2 declaration 0x227a320
    // XP2 declaration 0x227a350
    virtual ~ComplimentModifiers();  // virtual slot 0
    // No separate body
    ComplimentModifiers(const GameCore::Definition::ComplimentModifiers &);
    // No separate body
    ComplimentModifiers(GameCore::Definition::ComplimentModifiers &&);
    // No separate body
    GameCore::Definition::ComplimentModifiers & operator=(const GameCore::Definition::ComplimentModifiers &);
    // No separate body
    GameCore::Definition::ComplimentModifiers & operator=(GameCore::Definition::ComplimentModifiers &&);
    // XP2 declaration 0x228b7a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222af70
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ba170
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCommemorationType() const;
    // XP2 declaration 0x21f0a90
    void SetCommemorationType(const char * commemorationType);
    // No separate body
    const char * GetModifierId() const;
    // XP2 declaration 0x21f0ab0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231b530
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
// GameCore::Definition::ComplimentModifiersCollectionBuilder
namespace GameCore::Definition {
class ComplimentModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f0ad0
    static GameCore::Definition::ComplimentModifiers * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0b70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0b80
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
