#pragma once
#include "GameCore/AI/DiplomaticTransition.hpp"
#include "GameCore/AI/Diplomatic.hpp"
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
inline void DiplomaticTransition::Setup(const GameCore::AI::Diplomatic * ownerDiplomacy, GameCore::PlayerTypes opponent, GameCore::FixedPoint diploScore) {
    m_playerDiplomacy = ownerDiplomacy;
    m_opponentPlayer = opponent;
    m_currentScore = diploScore;
}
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
namespace GameCore::AI {
inline DiplomaticTransition::~DiplomaticTransition() = default;
}
