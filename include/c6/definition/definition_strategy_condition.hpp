#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyCondition
namespace GameCore::Definition {
class StrategyCondition : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2270490
    StrategyCondition();
    // XP2 declaration 0x2280900
    // XP2 declaration 0x2280940
    virtual ~StrategyCondition();  // virtual slot 0
    // No separate body
    StrategyCondition(const GameCore::Definition::StrategyCondition &);
    // No separate body
    StrategyCondition(GameCore::Definition::StrategyCondition &&);
    // No separate body
    GameCore::Definition::StrategyCondition & operator=(const GameCore::Definition::StrategyCondition &);
    // No separate body
    GameCore::Definition::StrategyCondition & operator=(GameCore::Definition::StrategyCondition &&);
    // XP2 declaration 0x23213d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2270510
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309340
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetConditionFunction() const;
    // XP2 declaration 0x21dd4b0
    uint32 GetConditionFunctionHash() const;
    // XP2 declaration 0x2218d70
    void SetConditionFunction(const char * conditionFunction);
    // XP2 declaration 0x21dd510
    bool IsDisqualifier() const;
    // XP2 declaration 0x2270520
    void SetIsDisqualifier(bool disqualifier);
    // XP2 declaration 0x21dd500
    bool IsExclusive() const;
    // XP2 declaration 0x2270530
    void SetIsExclusive(bool exclusive);
    // XP2 declaration 0x21dd520
    bool IsForbidden() const;
    // XP2 declaration 0x2270540
    void SetIsForbidden(bool forbidden);
    // No separate body
    const char * GetStrategyType() const;
    // XP2 declaration 0x2218df0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x21dd4d0
    const char * GetStringValue() const;
    // XP2 declaration 0x2218e50
    void SetStringValue(const char * stringValue);
    // XP2 declaration 0x21dd4c0
    int32 GetThresholdValue() const;
    // XP2 declaration 0x2270550
    void SetThresholdValue(int32 thresholdValue);
    // No separate body
    const GameCore::Definition::Strategy * GetStrategyReference() const;
    // XP2 declaration 0x2321e60
    void SetStrategyReference(const GameCore::Definition::Strategy * strategyReference);
    // XP2 declaration 0x231e7d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ConditionFunctionHash;  // offset 0x18
    int32 m_ThresholdValue;  // offset 0x1c
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ConditionFunction;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_StrategyType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_StringValue;  // offset 0x40
    bool m_Disqualifier : 1;  // offset 0x50
    bool m_Exclusive : 1;  // offset 0x50
    bool m_Forbidden : 1;  // offset 0x50
    const GameCore::Definition::Strategy * m_StrategyReference;  // offset 0x58
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyConditionCollectionBuilder
namespace GameCore::Definition {
class StrategyConditionCollectionBuilder {
public:
    // XP2 declaration 0x2218eb0
    static GameCore::Definition::StrategyCondition * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219040
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219050
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder
namespace GameCore::Definition {
class StrategyConditionStrategyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyConditionStrategyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321e40
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e50
    static void AssignProperty(GameCore::Definition::StrategyCondition * strategyCondition, const GameCore::Definition::Strategy * strategyReference);
};
}
#endif // XP2 scaffold
