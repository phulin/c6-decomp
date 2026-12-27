#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticStateAction.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "au/GameCore/Definition/DiplomaticStateAction.cpp.h"

























namespace GameCore::Definition {

// Linux XP2 RVA 0x21f35c0
void DiplomaticStateAction::SetTransitionToState(const char * transitionToState) {
    if (transitionToState) m_TransitionToState = transitionToState;
    else m_TransitionToState.Clear();
}









} // namespace GameCore::Definition
