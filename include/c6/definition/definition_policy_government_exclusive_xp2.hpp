#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Policy_GovernmentExclusive_XP2
namespace GameCore::Definition {
class Policy_GovernmentExclusive_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2241c20
    Policy_GovernmentExclusive_XP2();
    // XP2 declaration 0x227e990
    // XP2 declaration 0x227e9c0
    virtual ~Policy_GovernmentExclusive_XP2();  // virtual slot 0
    // No separate body
    Policy_GovernmentExclusive_XP2(const GameCore::Definition::Policy_GovernmentExclusive_XP2 &);
    // No separate body
    Policy_GovernmentExclusive_XP2(GameCore::Definition::Policy_GovernmentExclusive_XP2 &&);
    // No separate body
    GameCore::Definition::Policy_GovernmentExclusive_XP2 & operator=(const GameCore::Definition::Policy_GovernmentExclusive_XP2 &);
    // No separate body
    GameCore::Definition::Policy_GovernmentExclusive_XP2 & operator=(GameCore::Definition::Policy_GovernmentExclusive_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241c80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0010
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a80f40  stock definition
    const char * GetGovernmentType() const;
    // XP2 declaration 0x2205830
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x2a80f10  stock definition
    const char * GetPolicyType() const;
    // XP2 declaration 0x2205890
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x231d4b0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GovernmentType;  // offset 0x18
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PolicyType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Policy_GovernmentExclusive_XP2CollectionBuilder
namespace GameCore::Definition {
class Policy_GovernmentExclusive_XP2CollectionBuilder {
public:
    // XP2 declaration 0x22058f0
    static GameCore::Definition::Policy_GovernmentExclusive_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22059d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22059e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
