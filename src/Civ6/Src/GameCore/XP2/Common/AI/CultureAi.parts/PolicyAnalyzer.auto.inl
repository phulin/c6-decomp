#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
inline bool GameCore::AI::PolicyAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
inline void GameCore::AI::PolicyAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
