#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::MinorCivBonus
namespace GameCore::Definition {
class MinorCivBonus : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223ecc0
    MinorCivBonus();
    // XP2 declaration 0x227df30
    // XP2 declaration 0x227df60
    virtual ~MinorCivBonus();  // virtual slot 0
    // No separate body
    MinorCivBonus(const GameCore::Definition::MinorCivBonus &);
    // No separate body
    MinorCivBonus(GameCore::Definition::MinorCivBonus &&);
    // No separate body
    GameCore::Definition::MinorCivBonus & operator=(const GameCore::Definition::MinorCivBonus &);
    // No separate body
    GameCore::Definition::MinorCivBonus & operator=(GameCore::Definition::MinorCivBonus &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223ed20
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9ef0  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e5c80
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e95c0  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cf30  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2c606f0
    const char * GetMinorCivBonusType() const;
    // XP2 declaration 0x2c607a0
    uint32 GetMinorCivBonusTypeHash() const;
    // XP2 declaration 0x2202740
    void SetMinorCivBonusType(const char * minorCivBonusType);
    // XP2 declaration 0x295e370
    const char * GetName() const;
    // XP2 declaration 0x2202780
    void SetName(const char * name);
    // XP2 declaration 0x231cf00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_MinorCivBonusTypeHash;  // offset 0x18
    String::Basic m_MinorCivBonusType;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MinorCivBonusCollectionBuilder
namespace GameCore::Definition {
class MinorCivBonusCollectionBuilder {
public:
    // XP2 declaration 0x22027a0
    static GameCore::Definition::MinorCivBonus * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2202840
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2202850
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
