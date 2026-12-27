#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticStateTransition.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticStateTransition.cpp.h"

















namespace GameCore::Definition {







// Linux XP2 RVA 0x21f37b0
void DiplomaticStateTransition::SetAllowTransitionCheck(const char * allowTransitionCheck) {
    if (allowTransitionCheck) m_AllowTransitionCheck = allowTransitionCheck;
    else m_AllowTransitionCheck.Clear();
    m_AllowTransitionCheckHash = allowTransitionCheck ? GameCore::Utilities::MakeHash(allowTransitionCheck) : 0;
}



// Linux XP2 RVA 0x21f3850
void DiplomaticStateTransition::SetOnTransitionAction(const char * onTransitionAction) {
    if (onTransitionAction) m_OnTransitionAction = onTransitionAction;
    else m_OnTransitionAction.Clear();
    m_OnTransitionActionHash = onTransitionAction ? GameCore::Utilities::MakeHash(onTransitionAction) : 0;
}



























} // namespace GameCore::Definition
