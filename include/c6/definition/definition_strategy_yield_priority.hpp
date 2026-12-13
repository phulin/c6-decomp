#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_YieldPriority
namespace GameCore::Definition {
class Strategy_YieldPriority : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22706d0
    Strategy_YieldPriority();
    // XP2 declaration 0x22809b0
    // XP2 declaration 0x22809f0
    virtual ~Strategy_YieldPriority();  // virtual slot 0
    // No separate body
    Strategy_YieldPriority(const GameCore::Definition::Strategy_YieldPriority &);
    // No separate body
    Strategy_YieldPriority(GameCore::Definition::Strategy_YieldPriority &&);
    // No separate body
    GameCore::Definition::Strategy_YieldPriority & operator=(const GameCore::Definition::Strategy_YieldPriority &);
    // No separate body
    GameCore::Definition::Strategy_YieldPriority & operator=(GameCore::Definition::Strategy_YieldPriority &&);
    // XP2 declaration 0x2321b60
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2270750
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309040
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21dd580
    int32 GetPercentageDelta() const;
    // XP2 declaration 0x2270760
    void SetPercentageDelta(int32 percentageDelta);
    // No separate body
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x2219160
    void SetPseudoYieldType(const char * pseudoYieldType);
    // No separate body
    const char * GetStrategyType() const;
    // XP2 declaration 0x22191c0
    void SetStrategyType(const char * strategyType);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x2219220
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x21dd590
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x2321e90
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x21dd570
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2321ec0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231e7a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_PercentageDelta;  // offset 0x18
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PseudoYieldType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_StrategyType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_YieldType;  // offset 0x40
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // offset 0x50
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x58
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_YieldPriorityCollectionBuilder
namespace GameCore::Definition {
class Strategy_YieldPriorityCollectionBuilder {
public:
    // XP2 declaration 0x2219280
    static GameCore::Definition::Strategy_YieldPriority * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22193c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22193d0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2321e80
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Strategy_YieldPriorityYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Strategy_YieldPriorityYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321ea0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321eb0
    static void AssignProperty(GameCore::Definition::Strategy_YieldPriority * strategy_YieldPriority, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold
