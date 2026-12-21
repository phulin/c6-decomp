#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2096b40
int32 GameCore::Definition::DiplomaticStateTransition::GetThrottleTurns() const {
    return m_ThrottleTurns;
}

// Linux XP2 RVA 0x2096b80
uint32 GameCore::Definition::DiplomaticStateTransition::GetAllowTransitionCheckHash() const {
    return m_AllowTransitionCheckHash;
}

// Linux XP2 RVA 0x2096bc0
uint32 GameCore::Definition::DiplomaticStateTransition::GetOnTransitionActionHash() const {
    return m_OnTransitionActionHash;
}

// Linux XP2 RVA 0x20971e0
uint32 GameCore::Definition::DiplomaticStateTransition::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x222d190
void GameCore::Definition::DiplomaticStateTransition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222d1e0
void GameCore::Definition::DiplomaticStateTransition::SetThrottleTurns(int32 throttleTurns) {
    this->m_ThrottleTurns = throttleTurns;
}

// Linux XP2 RVA 0x228c630
int32 GameCore::Definition::DiplomaticStateTransition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c01e0
void GameCore::Definition::DiplomaticStateTransition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096a90
const char * DiplomaticStateTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}

// Linux XP2 RVA 0x2096aa0
const GameCore::Definition::DiplomaticState * DiplomaticStateTransition::GetTransitionStateReference() const { return m_TransitionStateReference; }

// Linux XP2 RVA 0x2096b50
const char * DiplomaticStateTransition::GetAllowTransitionCheck() const {
    return m_AllowTransitionCheck.IsValid() ? m_AllowTransitionCheck.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2096b90
const char * DiplomaticStateTransition::GetOnTransitionAction() const {
    return m_OnTransitionAction.IsValid() ? m_OnTransitionAction.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x21f37b0
void DiplomaticStateTransition::SetAllowTransitionCheck(const char * allowTransitionCheck) {
    if (allowTransitionCheck) m_AllowTransitionCheck = allowTransitionCheck;
    else m_AllowTransitionCheck.Clear();
    m_AllowTransitionCheckHash = allowTransitionCheck ? GameCore::Utilities::MakeHash(allowTransitionCheck) : 0;
}

// Linux XP2 RVA 0x21f3830
void DiplomaticStateTransition::SetBaseState(const char * baseState) {
    if (baseState) {
        m_BaseState = baseState;
    } else {
        m_BaseState.Empty();
    }
}

// Linux XP2 RVA 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char * onTransitionAction) {
    if (onTransitionAction) m_OnTransitionAction = onTransitionAction;
    else m_OnTransitionAction.Clear();
    m_OnTransitionActionHash = onTransitionAction ? GameCore::Utilities::MakeHash(onTransitionAction) : 0;
}

// Linux XP2 RVA 0x21f38d0
void DiplomaticStateTransition::SetTransitionState(const char * transitionState) {
    if (transitionState) {
        m_TransitionState = transitionState;
    } else {
        m_TransitionState.Empty();
    }
}

// Linux XP2 RVA 0x228ca00
void DiplomaticStateTransition::SetBaseStateReference(const GameCore::Definition::DiplomaticState * baseStateReference) { m_BaseStateReference = baseStateReference; }

// Linux XP2 RVA 0x228ca30
void DiplomaticStateTransition::SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference) { m_TransitionStateReference = transitionStateReference; }

// Linux XP2 RVA 0x231b900
void DiplomaticStateTransition::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222d0d0
DiplomaticStateTransition::DiplomaticStateTransition() = default;

// Linux XP2 RVA 0x227a980
// Linux XP2 RVA 0x227a9c0
DiplomaticStateTransition::~DiplomaticStateTransition() = default;

// Linux XP2 RVA 0x2096b00
GameCore::Optional<int> DiplomaticStateTransition::GetAllowTransitionMax() const {
    return m_AllowTransitionMax;
}

// Linux XP2 RVA 0x222d1a0
void DiplomaticStateTransition::SetAllowTransitionMax(const GameCore::Optional<int> & allowTransitionMax) {
    m_AllowTransitionMax = allowTransitionMax;
}

// Linux XP2 RVA 0x2096b20
GameCore::Optional<int> DiplomaticStateTransition::GetAllowTransitionMin() const {
    return m_AllowTransitionMin;
}

// Linux XP2 RVA 0x222d1b0
void DiplomaticStateTransition::SetAllowTransitionMin(const GameCore::Optional<int> & allowTransitionMin) {
    m_AllowTransitionMin = allowTransitionMin;
}

// Linux XP2 RVA 0x2096ac0
GameCore::Optional<int> DiplomaticStateTransition::GetRequireTransitionMax() const {
    return m_RequireTransitionMax;
}

// Linux XP2 RVA 0x222d1c0
void DiplomaticStateTransition::SetRequireTransitionMax(const GameCore::Optional<int> & requireTransitionMax) {
    m_RequireTransitionMax = requireTransitionMax;
}

// Linux XP2 RVA 0x2096ae0
GameCore::Optional<int> DiplomaticStateTransition::GetRequireTransitionMin() const {
    return m_RequireTransitionMin;
}

// Linux XP2 RVA 0x222d1d0
void DiplomaticStateTransition::SetRequireTransitionMin(const GameCore::Optional<int> & requireTransitionMin) {
    m_RequireTransitionMin = requireTransitionMin;
}

} // namespace GameCore::Definition
