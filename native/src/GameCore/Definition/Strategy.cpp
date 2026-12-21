#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Strategy.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20a0f70
uint32 GameCore::Definition::Strategy::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2115100
int32 GameCore::Definition::Strategy::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x21dd460
int32 GameCore::Definition::Strategy::GetNumConditionsNeeded() const {
    return m_NumConditionsNeeded;
}

// Linux XP2 RVA 0x21de2a0
uint32 GameCore::Definition::Strategy::GetTypeHash() const {
    return m_StrategyTypeHash;
}

// Linux XP2 RVA 0x226ffe0
void GameCore::Definition::Strategy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226fff0
void GameCore::Definition::Strategy::SetNumConditionsNeeded(int32 numConditionsNeeded) {
    this->m_NumConditionsNeeded = numConditionsNeeded;
}

// Linux XP2 RVA 0x2308550
void GameCore::Definition::Strategy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a0f50
const GameCore::Definition::Victory * Strategy::GetVictoryReference() const { return m_VictoryReference; }

// Linux XP2 RVA 0x21ddea0
const char * Strategy::GetStrategyType() const {
    return m_StrategyType.c_str();
}

// Linux XP2 RVA 0x2218bc0
void Strategy::SetStrategyType(const char * strategyType) {
    if (strategyType) {
        m_StrategyType = strategyType;
        m_StrategyTypeHash = GameCore::Utilities::MakeHash(strategyType);
    } else {
        m_StrategyType.Empty();
        m_StrategyTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2218c00
void Strategy::SetVictoryType(const char * victoryType) {
    if (victoryType) m_VictoryType = victoryType;
    else m_VictoryType.Clear();
}

// Linux XP2 RVA 0x231e710
void Strategy::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e740
const char * Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

// Linux XP2 RVA 0x2321ab0
void Strategy::SetVictoryReference(const GameCore::Definition::Victory * victoryReference) { m_VictoryReference = victoryReference; }

// Linux XP2 RVA 0x226ff60
Strategy::Strategy() = default;

// Linux XP2 RVA 0x2280800
// Linux XP2 RVA 0x2280850
Strategy::~Strategy() = default;

// Linux XP2 RVA 0x21dd470
const StrategyConditionReferenceCollection & Strategy::GetConditionCollection() const {
    return m_ConditionCollection;
}

// Linux XP2 RVA 0x2321610
void Strategy::SetConditionCollection(StrategyConditionReferenceCollection && conditionCollection) {
    m_ConditionCollection = std::move(conditionCollection);
}

// Linux XP2 RVA 0x21dd5a0
const Strategy_PriorityReferenceCollection & Strategy::GetPriorityCollection() const {
    return m_PriorityCollection;
}

// Linux XP2 RVA 0x2321990
void Strategy::SetPriorityCollection(Strategy_PriorityReferenceCollection && priorityCollection) {
    m_PriorityCollection = std::move(priorityCollection);
}

// Linux XP2 RVA 0x21dd540
const Strategy_YieldPriorityReferenceCollection & Strategy::GetYieldCollection() const {
    return m_YieldCollection;
}

// Linux XP2 RVA 0x2321da0
void Strategy::SetYieldCollection(Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    m_YieldCollection = std::move(yieldCollection);
}

} // namespace GameCore::Definition
