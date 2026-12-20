#include "GameCore/AI/TriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"

// Linux XP2 RVA 0x2096fc0
int GameCore::AI::TriggeredTransition::Next() const {
    return m_nextStateIndex;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2095c40
void TriggeredTransition::Initialize(const GameCore::Definition::DiplomaticTriggeredTransition * trigger) {
    m_nextStateName = trigger->GetTransitionState();
    m_nextStateIndex = trigger->GetTransitionStateReference()->GetCollectionIndex();
    m_trigger = static_cast<DiplomaticTriggers>(trigger->GetTriggerReference()->GetCollectionIndex());
}

// Linux XP2 RVA 0x2096fb0
GameCore::AI::DiplomaticTriggers TriggeredTransition::Trigger() const {
    return m_trigger;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2095c20
TriggeredTransition::TriggeredTransition() = default;

} // namespace GameCore::AI
