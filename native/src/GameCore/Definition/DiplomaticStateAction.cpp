#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"

// Linux XP2 RVA 0x208c4e0
int32 GameCore::Definition::DiplomaticStateAction::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x208c500
int32 GameCore::Definition::DiplomaticStateAction::GetWorth() const {
    return m_Worth;
}

// Linux XP2 RVA 0x2096bd0
bool GameCore::Definition::DiplomaticStateAction::IsAiAllowed() const {
    return m_AiAllowed;
}

// Linux XP2 RVA 0x222ce60
void GameCore::Definition::DiplomaticStateAction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222ce70
void GameCore::Definition::DiplomaticStateAction::SetIsAiAllowed(bool aiAllowed) {
    this->m_AiAllowed = aiAllowed;
}

// Linux XP2 RVA 0x222ce80
void GameCore::Definition::DiplomaticStateAction::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x222ce90
void GameCore::Definition::DiplomaticStateAction::SetDiplomaticActionType(int32 diplomaticActionType) {
    this->m_DiplomaticActionType = diplomaticActionType;
}

// Linux XP2 RVA 0x222cea0
void GameCore::Definition::DiplomaticStateAction::SetStateType(int32 stateType) {
    this->m_StateType = stateType;
}

// Linux XP2 RVA 0x222ceb0
void GameCore::Definition::DiplomaticStateAction::SetIsTeamOnly(bool teamOnly) {
    this->m_TeamOnly = teamOnly;
}

// Linux XP2 RVA 0x222cec0
void GameCore::Definition::DiplomaticStateAction::SetWorth(int32 worth) {
    this->m_Worth = worth;
}

// Linux XP2 RVA 0x228c2b0
int32 GameCore::Definition::DiplomaticStateAction::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22bfee0
void GameCore::Definition::DiplomaticStateAction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2ab7040
bool GameCore::Definition::DiplomaticStateAction::IsTeamOnly() const {
    return m_TeamOnly;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x208c4d0
const GameCore::Definition::DiplomaticAction * DiplomaticStateAction::GetDiplomaticActionReference() const { return m_DiplomaticActionReference; }

// Linux XP2 RVA 0x2096be0
const GameCore::Definition::DiplomaticState * DiplomaticStateAction::GetTransitionStateReference() const { return m_TransitionStateReference; }

// Linux XP2 RVA 0x21f35c0
void DiplomaticStateAction::SetTransitionToState(const char * transitionToState) {
    if (transitionToState) m_TransitionToState = transitionToState;
    else m_TransitionToState.Clear();
}

// Linux XP2 RVA 0x228c980
void DiplomaticStateAction::SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference) { m_DiplomaticActionReference = diplomaticActionReference; }

// Linux XP2 RVA 0x228c9b0
void DiplomaticStateAction::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

// Linux XP2 RVA 0x231b8f0
void DiplomaticStateAction::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222ce20
DiplomaticStateAction::DiplomaticStateAction() = default;

// Linux XP2 RVA 0x227a930
// Linux XP2 RVA 0x227a960
DiplomaticStateAction::~DiplomaticStateAction() = default;

} // namespace GameCore::Definition
