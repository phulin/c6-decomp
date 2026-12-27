#pragma once
#include "GameCore/Definition/Strategy.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Strategy::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::Strategy::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline int32 GameCore::Definition::Strategy::GetNumConditionsNeeded() const {
    return m_NumConditionsNeeded;
}
inline uint32 GameCore::Definition::Strategy::GetTypeHash() const {
    return m_StrategyTypeHash;
}
inline void GameCore::Definition::Strategy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Strategy::SetNumConditionsNeeded(int32 numConditionsNeeded) {
    this->m_NumConditionsNeeded = numConditionsNeeded;
}
inline void GameCore::Definition::Strategy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Victory * Strategy::GetVictoryReference() const { return m_VictoryReference; }
}
namespace GameCore::Definition {
inline const char * Strategy::GetStrategyType() const {
    return m_StrategyType.c_str();
}
}
namespace GameCore::Definition {
inline void Strategy::SetStrategyType(const char * strategyType) {
    if (strategyType) {
        m_StrategyType = strategyType;
        m_StrategyTypeHash = GameCore::Utilities::MakeHash(strategyType);
    } else {
        m_StrategyType.Empty();
        m_StrategyTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Strategy::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void Strategy::SetVictoryReference(const GameCore::Definition::Victory * victoryReference) { m_VictoryReference = victoryReference; }
}
namespace GameCore::Definition {
inline Strategy::~Strategy() = default;
}
namespace GameCore::Definition {
inline const StrategyConditionReferenceCollection & Strategy::GetConditionCollection() const {
    return m_ConditionCollection;
}
}
namespace GameCore::Definition {
inline void Strategy::SetConditionCollection(StrategyConditionReferenceCollection && conditionCollection) {
    m_ConditionCollection = std::move(conditionCollection);
}
}
namespace GameCore::Definition {
inline const Strategy_PriorityReferenceCollection & Strategy::GetPriorityCollection() const {
    return m_PriorityCollection;
}
}
namespace GameCore::Definition {
inline void Strategy::SetPriorityCollection(Strategy_PriorityReferenceCollection && priorityCollection) {
    m_PriorityCollection = std::move(priorityCollection);
}
}
namespace GameCore::Definition {
inline const Strategy_YieldPriorityReferenceCollection & Strategy::GetYieldCollection() const {
    return m_YieldCollection;
}
}
namespace GameCore::Definition {
inline void Strategy::SetYieldCollection(Strategy_YieldPriorityReferenceCollection && yieldCollection) {
    m_YieldCollection = std::move(yieldCollection);
}
}
