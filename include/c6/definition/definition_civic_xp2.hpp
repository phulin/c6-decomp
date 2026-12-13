#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Civic_XP2
namespace GameCore::Definition {
class Civic_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22298e0
    Civic_XP2();
    // XP2 declaration 0x2279cd0
    // XP2 declaration 0x2279d00
    virtual ~Civic_XP2();  // virtual slot 0
    // No separate body
    Civic_XP2(const GameCore::Definition::Civic_XP2 &);
    // No separate body
    Civic_XP2(GameCore::Definition::Civic_XP2 &&);
    // No separate body
    GameCore::Definition::Civic_XP2 & operator=(const GameCore::Definition::Civic_XP2 &);
    // No separate body
    GameCore::Definition::Civic_XP2 & operator=(GameCore::Definition::Civic_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2229920
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b66d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b6c00  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b300
    const char * GetTypeName() const;
    // No separate body
    const char * GetCivicType() const;
    // No separate body
    uint32 GetCivicTypeHash() const;
    // XP2 declaration 0x21ef810
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x2a81130  stock definition
    bool IsHiddenUntilPrereqComplete() const;
    // XP2 declaration 0x2229930
    void SetIsHiddenUntilPrereqComplete(bool hiddenUntilPrereqComplete);
    // XP2 declaration 0x297af70  stock definition
    bool IsRandomPrereqs() const;
    // XP2 declaration 0x2229940
    void SetIsRandomPrereqs(bool randomPrereqs);
    // XP2 declaration 0x231b2d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivicTypeHash;  // offset 0x18
    String::Basic m_CivicType;  // offset 0x20
    bool m_HiddenUntilPrereqComplete : 1;  // offset 0x28
    bool m_RandomPrereqs : 1;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Civic_XP2CollectionBuilder
namespace GameCore::Definition {
class Civic_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ef910
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef920
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
