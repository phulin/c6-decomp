#pragma once
#include "GameCore/AI/ResolutionAnalyzer.hpp"
#include "GameCore/AI/ResolutionAnalysis.hpp"
inline void GameCore::AI::ResolutionAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline ResolutionAnalyzer::ResolutionAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void ResolutionAnalyzer::Initialize(::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) {
    m_analyzers = &analyzers;
}
}
