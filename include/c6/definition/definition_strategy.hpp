#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy
namespace GameCore::Definition {
class Strategy : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226ff60
    Strategy();
    // XP2 declaration 0x2280800
    // XP2 declaration 0x2280850
    virtual ~Strategy();  // virtual slot 0
    // No separate body
    Strategy(const GameCore::Definition::Strategy &);
    // No separate body
    Strategy(GameCore::Definition::Strategy &&);
    // No separate body
    GameCore::Definition::Strategy & operator=(const GameCore::Definition::Strategy &);
    // No separate body
    GameCore::Definition::Strategy & operator=(GameCore::Definition::Strategy &&);
    // XP2 declaration 0x2115100
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226ffe0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20a0f70
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2308550
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21de2a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e740
    const char * GetTypeName() const;
    // XP2 declaration 0x21dd460
    int32 GetNumConditionsNeeded() const;
    // XP2 declaration 0x226fff0
    void SetNumConditionsNeeded(int32 numConditionsNeeded);
    // XP2 declaration 0x21ddea0
    const char * GetStrategyType() const;
    // No separate body
    uint32 GetStrategyTypeHash() const;
    // XP2 declaration 0x2218bc0
    void SetStrategyType(const char * strategyType);
    // No separate body
    const char * GetVictoryType() const;
    // XP2 declaration 0x2218c00
    void SetVictoryType(const char * victoryType);
    // XP2 declaration 0x21dd470
    const GameCore::Definition::StrategyConditionReferenceCollection & GetConditionCollection() const;
    // XP2 declaration 0x2321610
    void SetConditionCollection(GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection);
    // XP2 declaration 0x21dd5a0
    const GameCore::Definition::Strategy_PriorityReferenceCollection & GetPriorityCollection() const;
    // XP2 declaration 0x2321990
    void SetPriorityCollection(GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
    // XP2 declaration 0x20a0f50
    const GameCore::Definition::Victory * GetVictoryReference() const;
    // XP2 declaration 0x2321ab0
    void SetVictoryReference(const GameCore::Definition::Victory * victoryReference);
    // XP2 declaration 0x21dd540
    const GameCore::Definition::Strategy_YieldPriorityReferenceCollection & GetYieldCollection() const;
    // XP2 declaration 0x2321da0
    void SetYieldCollection(GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
    // XP2 declaration 0x231e710
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_StrategyTypeHash;  // offset 0x18
    int32 m_NumConditionsNeeded;  // offset 0x1c
    String::Basic m_StrategyType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_VictoryType;  // offset 0x28
    GameCore::Definition::StrategyConditionReferenceCollection m_ConditionCollection;  // offset 0x38
    GameCore::Definition::Strategy_PriorityReferenceCollection m_PriorityCollection;  // offset 0x50
    const GameCore::Definition::Victory * m_VictoryReference;  // offset 0x68
    GameCore::Definition::Strategy_YieldPriorityReferenceCollection m_YieldCollection;  // offset 0x70
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyCollectionBuilder
namespace GameCore::Definition {
class StrategyCollectionBuilder {
public:
    // XP2 declaration 0x2218c60
    static GameCore::Definition::Strategy * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218d50
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218d60
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyConditionCollectionPropertyBuilder
namespace GameCore::Definition {
class StrategyConditionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyConditionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StrategyCondition> > {
public:
    // XP2 declaration 0x2321330
    static const char * GetPropertySql();
    // XP2 declaration 0x23213c0
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyPriorityCollectionPropertyBuilder
namespace GameCore::Definition {
class StrategyPriorityCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyPriorityCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_Priority> > {
public:
    // XP2 declaration 0x23216b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321740
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyVictoryReferencePropertyBuilder
namespace GameCore::Definition {
class StrategyVictoryReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StrategyVictoryReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2321a90
    static void AssignProperty(GameCore::Definition::Strategy * strategy, const GameCore::Definition::Victory * victoryReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StrategyYieldCollectionPropertyBuilder
namespace GameCore::Definition {
class StrategyYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::StrategyYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Strategy_YieldPriority> > {
public:
    // XP2 declaration 0x2321ac0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321b50
    static void AssignProperty(GameCore::Definition::Strategy * strategy, GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
};
}
#endif // XP2 scaffold
