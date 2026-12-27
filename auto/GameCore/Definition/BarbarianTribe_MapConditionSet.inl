#pragma once
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetPriority(int32 priority) {
    this->m_Priority = priority;
}
inline int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BarbarianTribe_MapConditionSet::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTypeHash() const {
    return m_MapConditionSetTypeHash;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetTribeTypeHash() const {
    return m_TribeTypeHash;
}
inline int32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetPriority() const {
    return m_Priority;
}
inline uint32 GameCore::Definition::BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const {
    return m_MapConditionSetTypeHash;
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) { m_TribeTypeReference = tribeTypeReference; }
}
namespace GameCore::Definition {
inline void BarbarianTribe_MapConditionSet::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline BarbarianTribe_MapConditionSet::~BarbarianTribe_MapConditionSet() = default;
}
