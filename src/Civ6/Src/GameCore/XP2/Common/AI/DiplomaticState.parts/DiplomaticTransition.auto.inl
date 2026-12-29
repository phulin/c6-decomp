#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
inline bool GameCore::AI::DiplomaticTransition::MustTransition() const {
    return m_mustTransition;
}
inline int GameCore::AI::DiplomaticTransition::GetStateIndex() const {
    return m_nextStateIndex;
}
inline int GameCore::AI::DiplomaticTransition::GetTransitionIndex() const {
    return m_transitionIndex;
}

namespace GameCore::AI {
inline bool DiplomaticTransition::WantsTransition() const {
    return m_transitionScore > FixedPoint{0};
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint DiplomaticTransition::TransitionScore() const {
    return m_transitionScore;
}
}
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
