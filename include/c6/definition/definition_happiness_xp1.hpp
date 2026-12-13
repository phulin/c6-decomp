#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Happiness_XP1
namespace GameCore::Definition {
class Happiness_XP1 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22398c0
    Happiness_XP1();
    // XP2 declaration 0x227d150
    // XP2 declaration 0x227d180
    virtual ~Happiness_XP1();  // virtual slot 0
    // No separate body
    Happiness_XP1(const GameCore::Definition::Happiness_XP1 &);
    // No separate body
    Happiness_XP1(GameCore::Definition::Happiness_XP1 &&);
    // No separate body
    GameCore::Definition::Happiness_XP1 & operator=(const GameCore::Definition::Happiness_XP1 &);
    // No separate body
    GameCore::Definition::Happiness_XP1 & operator=(GameCore::Definition::Happiness_XP1 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239900
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dc240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22dc770  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c9d0
    const char * GetTypeName() const;
    // No separate body
    const char * GetHappinessType() const;
    // No separate body
    uint32 GetHappinessTypeHash() const;
    // XP2 declaration 0x21fe680
    void SetHappinessType(const char * happinessType);
    // XP2 declaration 0x2be5940  stock definition
    int32 GetIdentityPerTurnChange() const;
    // XP2 declaration 0x2239910
    void SetIdentityPerTurnChange(int32 identityPerTurnChange);
    // XP2 declaration 0x231c9a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_HappinessTypeHash;  // offset 0x18
    int32 m_IdentityPerTurnChange;  // offset 0x1c
    String::Basic m_HappinessType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Happiness_XP1CollectionBuilder
namespace GameCore::Definition {
class Happiness_XP1CollectionBuilder {
public:
    // XP2 declaration 0x21fe6c0
    static GameCore::Definition::Happiness_XP1 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe760
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe770
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
