#pragma once
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticState.inl"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::DiplomaticState::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::DiplomaticState::GetDiplomaticYieldBonus() const {
    return m_DiplomaticYieldBonus;
}
inline uint32 GameCore::Definition::DiplomaticState::GetTypeHash() const {
    return m_StateTypeHash;
}
inline void GameCore::Definition::DiplomaticState::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticState::SetDiplomaticYieldBonus(int32 diplomaticYieldBonus) {
    this->m_DiplomaticYieldBonus = diplomaticYieldBonus;
}
inline void GameCore::Definition::DiplomaticState::SetRelationshipLevel(int32 relationshipLevel) {
    this->m_RelationshipLevel = relationshipLevel;
}
inline int32 GameCore::Definition::DiplomaticState::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticState::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * DiplomaticState::GetStateType() const {
    return m_StateType.c_str();
}
}
namespace GameCore::Definition {
inline void DiplomaticState::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticState::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DiplomaticState::GetTypeName() const {
    return m_StateType.c_str();
}
}
namespace GameCore::Definition {
inline const char * DiplomaticState::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void DiplomaticState::SetTransitionActionCollection(DiplomaticStateActionReferenceCollection && transitionActionCollection) {
    m_TransitionActionCollection = std::move(transitionActionCollection);
}
}
namespace GameCore::Definition {
inline const DiplomaticStateTransitionReferenceCollection & DiplomaticState::GetTransitionsOut() const {
    return m_TransitionsOut;
}
}
namespace GameCore::Definition {
inline void DiplomaticState::SetTransitionsOut(DiplomaticStateTransitionReferenceCollection && transitionsOut) {
    m_TransitionsOut = std::move(transitionsOut);
}
}
namespace GameCore::Definition {
inline void DiplomaticState::SetValidActions(DiplomaticStateActionReferenceCollection && validActions) {
    m_ValidActions = std::move(validActions);
}
}
