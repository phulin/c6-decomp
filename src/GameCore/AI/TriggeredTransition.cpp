#include "GameCore/AI/TriggeredTransition.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "au/GameCore/AI/TriggeredTransition.cpp.h"



namespace GameCore::AI {

// Linux XP2 RVA 0x2095c40
void TriggeredTransition::Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger) {
    m_nextStateName = trigger->GetTransitionState();
    m_nextStateIndex = trigger->GetTransitionStateReference()->GetCollectionIndex();
    m_trigger = static_cast<DiplomaticTriggers>(trigger->GetTriggerReference()->GetCollectionIndex());
}



} // namespace GameCore::AI

namespace GameCore::AI {



} // namespace GameCore::AI
