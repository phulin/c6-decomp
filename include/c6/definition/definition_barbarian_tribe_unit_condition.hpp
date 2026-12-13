#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_UnitCondition
namespace GameCore::Definition {
class BarbarianTribe_UnitCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2222cf0
    BarbarianTribe_UnitCondition();
    // XP2 declaration 0x2278ad0
    // XP2 declaration 0x2278b10
    virtual ~BarbarianTribe_UnitCondition();  // virtual slot 0
    // No separate body
    BarbarianTribe_UnitCondition(const GameCore::Definition::BarbarianTribe_UnitCondition &);
    // No separate body
    BarbarianTribe_UnitCondition(GameCore::Definition::BarbarianTribe_UnitCondition &&);
    // No separate body
    GameCore::Definition::BarbarianTribe_UnitCondition & operator=(const GameCore::Definition::BarbarianTribe_UnitCondition &);
    // No separate body
    GameCore::Definition::BarbarianTribe_UnitCondition & operator=(GameCore::Definition::BarbarianTribe_UnitCondition &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222d70
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ad730
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x263d610
    int32 GetMaxPerTribe() const;
    // XP2 declaration 0x2222d80
    void SetMaxPerTribe(int32 maxPerTribe);
    // XP2 declaration 0x263d550
    const char * GetReplacesUnitType() const;
    // XP2 declaration 0x263d580
    uint32 GetReplacesUnitTypeHash() const;
    // XP2 declaration 0x21eacd0
    void SetReplacesUnitType(const char * replacesUnitType);
    // No separate body
    const char * GetTribeType() const;
    // XP2 declaration 0x263d530
    uint32 GetTribeTypeHash() const;
    // XP2 declaration 0x21ead50
    void SetTribeType(const char * tribeType);
    // No separate body
    const char * GetUnitType() const;
    // XP2 declaration 0x263d540
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21ead90
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x231ade0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TribeTypeHash;  // offset 0x18
    uint32 m_UnitTypeHash;  // offset 0x1c
    uint32 m_ReplacesUnitTypeHash;  // offset 0x20
    int32 m_MaxPerTribe;  // offset 0x24
    String::Basic m_TribeType;  // offset 0x28
    String::Basic m_UnitType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ReplacesUnitType;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribe_UnitConditionCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribe_UnitConditionCollectionBuilder {
public:
    // XP2 declaration 0x21eadd0
    static GameCore::Definition::BarbarianTribe_UnitCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eaed0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eaee0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
