#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTrigger.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticTriggeredTransition.h"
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
