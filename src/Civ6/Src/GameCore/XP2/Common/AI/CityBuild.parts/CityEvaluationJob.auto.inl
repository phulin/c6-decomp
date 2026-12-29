#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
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
namespace GameCore::AI {
inline CityEvaluationJob::CityEvaluationJob() : m_evaluations(nullptr), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void CityEvaluationJob::Initialize(
    ::Types::Vector<CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0>> & evaluations) {
    m_evaluations = &evaluations;
}
}
