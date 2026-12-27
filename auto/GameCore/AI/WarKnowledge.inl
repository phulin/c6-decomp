#pragma once
#include "GameCore/AI/WarKnowledge.hpp"
namespace GameCore::AI {
inline WarKnowledge::WarKnowledge()
    : m_opponent(static_cast<decltype(m_opponent)>(-1)), m_isActive(false), m_goalScore(static_cast<decltype(m_goalScore)>(0)), m_currentTally(static_cast<decltype(m_currentTally)>(0)) {}
}
namespace GameCore::AI {
inline GameCore::FixedPoint WarKnowledge::CurrentWarScore() const {
    return m_currentTally;
}
}
namespace GameCore::AI {
inline void WarKnowledge::DecayScore() {
    const int SCORE_DECAY = 10;
    int decayAmount = m_currentTally.Abs() > GameCore::FixedPoint{1000}
        ? SCORE_DECAY * 10 : SCORE_DECAY;
    if (m_currentTally.IsPositive()) {
        m_currentTally = std::max(
            m_currentTally - GameCore::FixedPoint{decayAmount}, GameCore::FixedPoint{0});
    } else {
        m_currentTally = std::min(
            m_currentTally + GameCore::FixedPoint{decayAmount}, GameCore::FixedPoint{0});
    }
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint WarKnowledge::Goal() const {
    return m_goalScore;
}
}
