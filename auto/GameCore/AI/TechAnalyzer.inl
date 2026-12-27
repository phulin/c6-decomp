#pragma once
#include "GameCore/AI/TechAnalyzer.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
inline bool GameCore::AI::TechAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
inline void GameCore::AI::TechAnalyzer::SetUpdated() {
    this->m_isUpdated = true;
}
inline void GameCore::AI::TechAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline TechAnalyzer::TechAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void TechAnalyzer::Initialize(::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) { m_analyzers = &analyzers; }
}
