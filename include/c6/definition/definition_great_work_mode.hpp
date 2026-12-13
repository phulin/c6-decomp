#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_MODE
namespace GameCore::Definition {
class GreatWork_MODE : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2239360
    GreatWork_MODE();
    // XP2 declaration 0x227cff0
    // XP2 declaration 0x227d020
    virtual ~GreatWork_MODE();  // virtual slot 0
    // No separate body
    GreatWork_MODE(const GameCore::Definition::GreatWork_MODE &);
    // No separate body
    GreatWork_MODE(GameCore::Definition::GreatWork_MODE &&);
    // No separate body
    GameCore::Definition::GreatWork_MODE & operator=(const GameCore::Definition::GreatWork_MODE &);
    // No separate body
    GameCore::Definition::GreatWork_MODE & operator=(GameCore::Definition::GreatWork_MODE &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22393c0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d98a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d9dd0  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c830
    const char * GetTypeName() const;
    // No separate body
    const char * GetGreatWorkType() const;
    // No separate body
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fdf80
    void SetGreatWorkType(const char * greatWorkType);
    // No separate body
    const char * GetRequiredGovernor() const;
    // XP2 declaration 0x297aa40  stock definition
    uint32 GetRequiredGovernorHash() const;
    // XP2 declaration 0x21fdfc0
    void SetRequiredGovernor(const char * requiredGovernor);
    // XP2 declaration 0x231c800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_GreatWorkTypeHash;  // offset 0x18
    uint32 m_RequiredGovernorHash;  // offset 0x1c
    String::Basic m_GreatWorkType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_RequiredGovernor;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatWork_MODECollectionBuilder
namespace GameCore::Definition {
class GreatWork_MODECollectionBuilder {
public:
    // XP2 declaration 0x21fe040
    static GameCore::Definition::GreatWork_MODE * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe100
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe110
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
