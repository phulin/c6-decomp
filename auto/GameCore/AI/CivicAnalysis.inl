#pragma once
#include "GameCore/AI/CivicAnalysis.hpp"
inline bool GameCore::AI::CivicAnalysis::IsOwned() const {
    return m_isOwned;
}
namespace GameCore::AI {
inline CivicAnalysis::CivicAnalysis()
    : m_player(nullptr), m_civic(static_cast<decltype(m_civic)>(-1)), m_isOwned(false),
    m_isFavored(false), m_hasBoost(false), m_isRepeatable(false), m_soloValue(0), m_fullValue(0),
    m_turnsToUnlock(-1), m_nextCivicNeeded(static_cast<decltype(m_nextCivicNeeded)>(-1)) {}
}
namespace GameCore::AI {
inline GameCore::CivicTypes CivicAnalysis::NextCivicNeeded() const { return m_nextCivicNeeded; }
}
namespace GameCore::AI {
inline CivicAnalysis::~CivicAnalysis() = default;
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivicAnalysis::Value() const {
    return m_fullValue;
}
}
namespace GameCore::AI {
inline void CivicAnalysis::Increase(GameCore::FixedPoint value) {
    m_fullValue += value;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivicAnalysis::SoloValue() const {
    return m_soloValue;
}
}
