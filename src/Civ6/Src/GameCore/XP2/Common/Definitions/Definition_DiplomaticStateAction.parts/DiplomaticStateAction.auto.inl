#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline int32 GameCore::Definition::DiplomaticStateAction::GetCost() const {
    return m_Cost;
}
inline int32 GameCore::Definition::DiplomaticStateAction::GetWorth() const {
    return m_Worth;
}
inline void GameCore::Definition::DiplomaticStateAction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticStateAction::SetIsAiAllowed(bool aiAllowed) {
    this->m_AiAllowed = aiAllowed;
}
inline void GameCore::Definition::DiplomaticStateAction::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionType(int32 diplomaticActionType) {
    this->m_DiplomaticActionType = diplomaticActionType;
}
inline void GameCore::Definition::DiplomaticStateAction::SetStateType(int32 stateType) {
    this->m_StateType = stateType;
}
inline void GameCore::Definition::DiplomaticStateAction::SetIsTeamOnly(bool teamOnly) {
    this->m_TeamOnly = teamOnly;
}
inline void GameCore::Definition::DiplomaticStateAction::SetWorth(int32 worth) {
    this->m_Worth = worth;
}
inline int32 GameCore::Definition::DiplomaticStateAction::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticStateAction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::DiplomaticStateAction::IsTeamOnly() const {
    return m_TeamOnly;
}
namespace GameCore::Definition {
inline void DiplomaticStateAction::SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference) { m_DiplomaticActionReference = diplomaticActionReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateAction::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }
}
namespace GameCore::Definition {
inline void DiplomaticStateAction::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
