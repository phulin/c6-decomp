#include "GameCore/Definition/diplomatic_state_transition.hpp"
#include "c6/initialization/make_hash.hpp"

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
    m_AllowTransitionCheckHash = allowTransitionCheck ? c6::initialization::MakeHash(allowTransitionCheck) : 0;
}

// Linux XP2 RVA 0x21f3830
void DiplomaticStateTransition::SetBaseState(const char* baseState) {
    m_BaseState = baseState ? baseState : "";
}

// Linux XP2 RVA 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char* onTransitionAction) {
    if (onTransitionAction) m_OnTransitionAction = onTransitionAction;
    else m_OnTransitionAction.reset();
    m_OnTransitionActionHash = onTransitionAction ? c6::initialization::MakeHash(onTransitionAction) : 0;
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

// XP2 pending 0x231b900
void DiplomaticStateTransition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b900: ret
    */
    ::xp2::unimplemented(0x231b900);
}

} // namespace GameCore::Definition
