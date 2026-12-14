#include "GameCore/AI/TriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticTriggeredTransition.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticTrigger.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2095c20
TriggeredTransition::TriggeredTransition() = default;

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

// Linux XP2 RVA 0x2096fc0
int TriggeredTransition::Next() const {
    return m_nextStateIndex;
}

// Linux XP2 RVA 0x2098be0
TriggeredTransition::~TriggeredTransition() = default;

// Linux XP2 RVA 0x2098c60
GameCore::AI::TriggeredTransition & TriggeredTransition::operator=(const GameCore::AI::TriggeredTransition &) = default;

// Linux XP2 RVA 0x2098d80
TriggeredTransition::TriggeredTransition(const GameCore::AI::TriggeredTransition &) = default;

// Linux XP2 RVA 0x209a3a0
GameCore::AI::TriggeredTransition & TriggeredTransition::operator=(GameCore::AI::TriggeredTransition &&) = default;

// Linux XP2 RVA 0x209a470
TriggeredTransition::TriggeredTransition(GameCore::AI::TriggeredTransition &&) = default;

} // namespace GameCore::AI
