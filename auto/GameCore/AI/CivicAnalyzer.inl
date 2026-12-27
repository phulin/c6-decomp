#pragma once
#include "GameCore/AI/CivicAnalyzer.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
inline void GameCore::AI::CivicAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
inline bool GameCore::AI::CivicAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
namespace GameCore::AI {
inline CivicAnalyzer::CivicAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void CivicAnalyzer::Initialize(::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) { m_analyzers = &analyzers; }
}
