#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::PlotEvalCondition
namespace GameCore::Definition {
class PlotEvalCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22415a0
    PlotEvalCondition();
    // XP2 declaration 0x227e820
    // XP2 declaration 0x227e860
    virtual ~PlotEvalCondition();  // virtual slot 0
    // No separate body
    PlotEvalCondition(const GameCore::Definition::PlotEvalCondition &);
    // No separate body
    PlotEvalCondition(GameCore::Definition::PlotEvalCondition &&);
    // No separate body
    GameCore::Definition::PlotEvalCondition & operator=(const GameCore::Definition::PlotEvalCondition &);
    // No separate body
    GameCore::Definition::PlotEvalCondition & operator=(GameCore::Definition::PlotEvalCondition &&);
    // XP2 declaration 0x2113010
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241620
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2113000
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ef000
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ef520
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d440
    const char * GetTypeName() const;
    // No separate body
    const char * GetConditionType() const;
    // No separate body
    uint32 GetConditionTypeHash() const;
    // XP2 declaration 0x22050b0
    void SetConditionType(const char * conditionType);
    // XP2 declaration 0x2126cd0
    const char * GetGoodTooltipString() const;
    // XP2 declaration 0x22050f0
    void SetGoodTooltipString(const char * goodTooltipString);
    // XP2 declaration 0x2126cc0
    int32 GetGoodValue() const;
    // XP2 declaration 0x2241630
    void SetGoodValue(int32 goodValue);
    // XP2 declaration 0x2126b90
    const char * GetPoorTooltipString() const;
    // XP2 declaration 0x2205150
    void SetPoorTooltipString(const char * poorTooltipString);
    // XP2 declaration 0x2126bc0
    int32 GetPoorValue() const;
    // XP2 declaration 0x2241640
    void SetPoorValue(int32 poorValue);
    // No separate body
    int32 GetValue() const;
    // XP2 declaration 0x2241650
    void SetValue(int32 value);
    // XP2 declaration 0x231d410
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ConditionTypeHash;  // offset 0x18
    int32 m_GoodValue;  // offset 0x1c
    int32 m_PoorValue;  // offset 0x20
    int32 m_Value;  // offset 0x24
    String::Basic m_ConditionType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_GoodTooltipString;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PoorTooltipString;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PlotEvalConditionCollectionBuilder
namespace GameCore::Definition {
class PlotEvalConditionCollectionBuilder {
public:
    // XP2 declaration 0x22051b0
    static GameCore::Definition::PlotEvalCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205300
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205310
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
