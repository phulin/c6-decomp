#include "GameCore/Definition/DiplomaticStateTransition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096a90
const char* DiplomaticStateTransition::GetTransitionState() const {
    return m_TransitionState.c_str();
}

// Linux XP2 RVA 0x2096b50
const char* DiplomaticStateTransition::GetAllowTransitionCheck() const {
    return m_AllowTransitionCheck ? m_AllowTransitionCheck->c_str() : nullptr;
}

// Linux XP2 RVA 0x2096b90
const char* DiplomaticStateTransition::GetOnTransitionAction() const {
    return m_OnTransitionAction ? m_OnTransitionAction->c_str() : nullptr;
}

// Linux XP2 RVA 0x21f37b0
void DiplomaticStateTransition::SetAllowTransitionCheck(const char* allowTransitionCheck) {
    if (allowTransitionCheck) m_AllowTransitionCheck = allowTransitionCheck;
    else m_AllowTransitionCheck.reset();
    m_AllowTransitionCheckHash = allowTransitionCheck ? GameCore::Utilities::MakeHash(allowTransitionCheck) : 0;
}

// Linux XP2 RVA 0x21f3830
void DiplomaticStateTransition::SetBaseState(const char* baseState) {
    m_BaseState = baseState ? baseState : "";
}

// Linux XP2 RVA 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char* onTransitionAction) {
    if (onTransitionAction) m_OnTransitionAction = onTransitionAction;
    else m_OnTransitionAction.reset();
    m_OnTransitionActionHash = onTransitionAction ? GameCore::Utilities::MakeHash(onTransitionAction) : 0;
}

// Linux XP2 RVA 0x21f38d0
void DiplomaticStateTransition::SetTransitionState(const char* transitionState) {
    m_TransitionState = transitionState ? transitionState : "";
}

// Linux XP2 RVA 0x222d0d0
DiplomaticStateTransition::DiplomaticStateTransition() = default;

// Linux XP2 RVA 0x227a980
// Linux XP2 RVA 0x227a9c0
DiplomaticStateTransition::~DiplomaticStateTransition() = default;

// Linux XP2 RVA 0x231b900
void DiplomaticStateTransition::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
