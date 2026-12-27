#pragma once
#include "GameCore/AI/TriggeredTransition.hpp"
#include "String/BasicT.inl"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
inline int GameCore::AI::TriggeredTransition::Next() const {
    return m_nextStateIndex;
}
namespace GameCore::AI {
inline void TriggeredTransition::Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger) {
    m_nextStateName = trigger->GetTransitionState();
    m_nextStateIndex = trigger->GetTransitionStateReference()->GetCollectionIndex();
    m_trigger = static_cast<DiplomaticTriggers>(trigger->GetTriggerReference()->GetCollectionIndex());
}
}
namespace GameCore::AI {
inline GameCore::AI::DiplomaticTriggers TriggeredTransition::Trigger() const {
    return m_trigger;
}
}
namespace GameCore::AI {
inline TriggeredTransition::TriggeredTransition()
    : m_nextStateIndex(-1), m_trigger(static_cast<DiplomaticTriggers>(-1)) {}
}
