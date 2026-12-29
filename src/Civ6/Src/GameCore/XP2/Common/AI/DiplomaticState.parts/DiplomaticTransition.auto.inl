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
}
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
namespace GameCore::AI {
inline void DiplomaticTransition::EvaluateTransition() {
    m_transitionScore = 0;
    if (m_opponentPlayer == static_cast<GameCore::PlayerTypes>(-1)) return;

    bool hasRequireTransitionCondition = m_hasRequiredMax || m_hasRequiredMin || m_condition != nullptr;
    m_mustTransition = hasRequireTransitionCondition;
    if (m_hasRequiredMax) {
        m_mustTransition &= m_currentScore.AsInt() >= m_requiredMax;
    } else if (m_hasRequiredMin) {
        m_mustTransition &= m_currentScore.AsInt() <= m_requiredMin;
    }

    bool conditionMet = true;
    if (m_condition) {
        const auto & player = Context::Globals::GetPlayer(m_playerDiplomacy->GetPlayerId());
        const auto & opponent = Context::Globals::GetPlayer(m_opponentPlayer);
        conditionMet = (*m_condition)(player, opponent);
        m_mustTransition &= conditionMet;
    }

    if (m_mustTransition || !conditionMet) return;
    if ((m_hasAllowedMax && m_currentScore.AsInt() > m_allowedMax) ||
        (m_hasAllowedMin && m_currentScore.AsInt() < m_allowedMin)) return;

    for (auto & action : m_actionsGained) {
        FixedPoint dealValue = m_playerDiplomacy->DealValue(action, m_opponentPlayer);
        if (dealValue > FixedPoint{0}) m_transitionScore += dealValue;
    }
    for (auto & action : m_actionsLost) {
        FixedPoint dealValue = m_playerDiplomacy->DealValue(action, m_opponentPlayer);
        if (dealValue > FixedPoint{0}) m_transitionScore -= dealValue;

        FixedPoint transitionActionScore{0};
        for (auto & transitionAction : m_transitionActions) {
            transitionActionScore = std::max(transitionActionScore, m_playerDiplomacy->DealValue(transitionAction, m_opponentPlayer));
        }
        m_transitionScore += transitionActionScore;
    }
}
}
