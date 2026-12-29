#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
inline void GameCore::AI::CivicAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
inline bool GameCore::AI::CivicAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
