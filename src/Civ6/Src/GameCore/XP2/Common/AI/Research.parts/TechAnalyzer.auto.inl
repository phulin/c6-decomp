#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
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
namespace GameCore::AI {
inline TechAnalyzer::TechAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void TechAnalyzer::Initialize(::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers) { m_analyzers = &analyzers; }
}
