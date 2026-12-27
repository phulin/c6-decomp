#pragma once
#include "GameCore/AI/BeliefAnalysisJob.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/BeliefAnalysis.hpp"
inline void GameCore::AI::BeliefAnalysisJob::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline void BeliefAnalysisJob::Initialize(::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > & evaluations) { m_evaluations = &evaluations; }
}
namespace GameCore::AI {
inline BeliefAnalysisJob::BeliefAnalysisJob() : m_evaluations(nullptr), m_isUpdated(false) {}
}
