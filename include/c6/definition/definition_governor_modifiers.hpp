#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorModifiers
namespace GameCore::Definition {
class GovernorModifiers : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2236c60
    GovernorModifiers();
    // XP2 declaration 0x227c8a0
    // XP2 declaration 0x227c8d0
    virtual ~GovernorModifiers();  // virtual slot 0
    // No separate body
    GovernorModifiers(const GameCore::Definition::GovernorModifiers &);
    // No separate body
    GovernorModifiers(GameCore::Definition::GovernorModifiers &&);
    // No separate body
    GameCore::Definition::GovernorModifiers & operator=(const GameCore::Definition::GovernorModifiers &);
    // No separate body
    GameCore::Definition::GovernorModifiers & operator=(GameCore::Definition::GovernorModifiers &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236cc0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d58b0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGovernorType() const;
    // XP2 declaration 0x21fb840
    void SetGovernorType(const char * governorType);
    // No separate body
    const char * GetModifierId() const;
    // XP2 declaration 0x21fb860
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231c5c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GovernorType;  // offset 0x18
    String::Basic m_ModifierId;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GovernorModifiersCollectionBuilder
namespace GameCore::Definition {
class GovernorModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21fb880
    static GameCore::Definition::GovernorModifiers * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb930
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
