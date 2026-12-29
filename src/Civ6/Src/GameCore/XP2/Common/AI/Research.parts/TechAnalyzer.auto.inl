#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
inline bool GameCore::AI::TechAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
inline void GameCore::AI::TechAnalyzer::SetUpdated() {
    this->m_isUpdated = true;
}
inline void GameCore::AI::TechAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
