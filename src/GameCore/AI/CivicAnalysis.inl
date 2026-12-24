#pragma once

#include "GameCore/AI/CivicAnalysis.hpp"

// Linux XP2 RVA 0x2037930
inline int GameCore::AI::CivicAnalysis::TurnsNeeded() const {
    return m_turnsToUnlock;
}

// Linux XP2 RVA 0x203b700
inline bool GameCore::AI::CivicAnalysis::HasBoost() const {
    return m_hasBoost;
}

// Linux XP2 RVA 0x2037960
inline GameCore::CivicTypes GameCore::AI::CivicAnalysis::GoalCivic() const { return m_civic; }
