#pragma once
#include "GameCore/AI/PolicyAnalyzer.hpp"
#include "GameCore/AI/PolicyAnalysis.hpp"
inline bool GameCore::AI::PolicyAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
inline void GameCore::AI::PolicyAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline PolicyAnalyzer::PolicyAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void PolicyAnalyzer::Initialize(::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) {
    m_analyzers = &analyzers;
}
}
