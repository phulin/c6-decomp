#include "GameCore/AI/CityEvaluationJob.hpp"
#include "GameCore/AI/CityPlotEvaluation.hpp"

// Linux XP2 RVA 0x1fd0a50
void GameCore::AI::CityEvaluationJob::ResetTurn() {
    this->m_isUpdated = false;
}

// Linux XP2 RVA 0x1fd10a0
bool GameCore::AI::CityEvaluationJob::IsUpdated() const {
    return m_isUpdated;
}

// Linux XP2 RVA 0x1fe6430
void GameCore::AI::CityEvaluationJob::MarkUpdated() {
    this->m_isUpdated = true;
}
