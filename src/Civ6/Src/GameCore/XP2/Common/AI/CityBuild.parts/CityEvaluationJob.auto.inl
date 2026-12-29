#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
inline void GameCore::AI::CityEvaluationJob::ResetTurn() {
    this->m_isUpdated = false;
}
inline bool GameCore::AI::CityEvaluationJob::IsUpdated() const {
    return m_isUpdated;
}
inline void GameCore::AI::CityEvaluationJob::MarkUpdated() {
    this->m_isUpdated = true;
}
