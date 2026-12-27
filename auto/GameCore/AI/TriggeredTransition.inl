#pragma once
#include "GameCore/AI/TriggeredTransition.hpp"
inline int GameCore::AI::TriggeredTransition::Next() const {
    return m_nextStateIndex;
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
