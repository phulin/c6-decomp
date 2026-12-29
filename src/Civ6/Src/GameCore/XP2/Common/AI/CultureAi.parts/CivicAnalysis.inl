#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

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
