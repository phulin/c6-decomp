#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"
#include "GameCore/Definition/references.hpp"

namespace GameCore::Definition {

class Strategy : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x20a0f50
    const GameCore::Definition::Victory * GetVictoryReference() const;
    // XP2 declaration 0x20a0f70
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2115100
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21dd460
    int32_t GetNumConditionsNeeded() const;
    // XP2 declaration 0x21dd470
    const GameCore::Definition::StrategyConditionReferenceCollection & GetConditionCollection() const;
    // XP2 declaration 0x21dd540
    const GameCore::Definition::Strategy_YieldPriorityReferenceCollection & GetYieldCollection() const;
    // XP2 declaration 0x21dd5a0
    const GameCore::Definition::Strategy_PriorityReferenceCollection & GetPriorityCollection() const;
    // XP2 declaration 0x21ddea0
    const char * GetStrategyType() const;
    // XP2 declaration 0x21de2a0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x2218bc0
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x2218c00
    void SetVictoryType(const char * victoryType);
    // XP2 declaration 0x226ff60
    Strategy();
    // XP2 declaration 0x226ffe0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226fff0
    void SetNumConditionsNeeded(int32_t numConditionsNeeded);
    // XP2 declaration 0x2280800
    // XP2 declaration 0x2280850
    virtual ~Strategy();
    // XP2 declaration 0x2308550
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e710
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e740
    const char * GetTypeName() const;
    // XP2 declaration 0x2321610
    void SetConditionCollection(GameCore::Definition::StrategyConditionReferenceCollection && conditionCollection);
    // XP2 declaration 0x2321990
    void SetPriorityCollection(GameCore::Definition::Strategy_PriorityReferenceCollection && priorityCollection);
    // XP2 declaration 0x2321ab0
    void SetVictoryReference(const GameCore::Definition::Victory * victoryReference);
    // XP2 declaration 0x2321da0
    void SetYieldCollection(GameCore::Definition::Strategy_YieldPriorityReferenceCollection && yieldCollection);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_StrategyTypeHash;  // 0x18
    int32_t m_NumConditionsNeeded;  // 0x1c
    String::Basic m_StrategyType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_VictoryType;  // 0x28
    GameCore::Definition::StrategyConditionReferenceCollection m_ConditionCollection;  // 0x38
    GameCore::Definition::Strategy_PriorityReferenceCollection m_PriorityCollection;  // 0x50
    const GameCore::Definition::Victory * m_VictoryReference;  // 0x68
    GameCore::Definition::Strategy_YieldPriorityReferenceCollection m_YieldCollection;  // 0x70
};

} // namespace GameCore::Definition
