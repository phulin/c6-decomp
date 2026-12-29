#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateTransition.parts/DiplomaticStateTransition.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
inline int32 GameCore::Definition::DiplomaticStateTransition::GetThrottleTurns() const {
    return m_ThrottleTurns;
}
inline uint32 GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheckHash() const {
    return m_AllowTransitionCheckHash;
}
inline uint32 GameCore::Definition::DiplomaticStateTransition::GetOnTransitionActionHash() const {
    return m_OnTransitionActionHash;
}
inline uint32 GameCore::Definition::DiplomaticStateTransition::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::DiplomaticStateTransition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticStateTransition::SetThrottleTurns(int32 throttleTurns) {
    this->m_ThrottleTurns = throttleTurns;
}
inline int32 GameCore::Definition::DiplomaticStateTransition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticStateTransition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * DiplomaticStateTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}
}
namespace GameCore::Definition {
inline const char * DiplomaticStateTransition::GetAllowTransitionCheck() const {
    return m_AllowTransitionCheck.IsValid() ? m_AllowTransitionCheck.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * DiplomaticStateTransition::GetOnTransitionAction() const {
    return m_OnTransitionAction.IsValid() ? m_OnTransitionAction.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetBaseState(const char * baseState) {
    if (baseState) {
        m_BaseState = baseState;
    } else {
        m_BaseState.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetTransitionState(const char * transitionState) {
    if (transitionState) {
        m_TransitionState = transitionState;
    } else {
        m_TransitionState.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference) { m_BaseStateReference = baseStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetAllowTransitionMax() const {
    return m_AllowTransitionMax;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetAllowTransitionMax(const GameCore::Optional<int> & allowTransitionMax) {
    m_AllowTransitionMax = allowTransitionMax;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetAllowTransitionMin() const {
    return m_AllowTransitionMin;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetAllowTransitionMin(const GameCore::Optional<int> & allowTransitionMin) {
    m_AllowTransitionMin = allowTransitionMin;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetRequireTransitionMax() const {
    return m_RequireTransitionMax;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetRequireTransitionMax(const GameCore::Optional<int> & requireTransitionMax) {
    m_RequireTransitionMax = requireTransitionMax;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> DiplomaticStateTransition::GetRequireTransitionMin() const {
    return m_RequireTransitionMin;
}
}
namespace GameCore::Definition {
inline void DiplomaticStateTransition::SetRequireTransitionMin(const GameCore::Optional<int> & requireTransitionMin) {
    m_RequireTransitionMin = requireTransitionMin;
}
}
