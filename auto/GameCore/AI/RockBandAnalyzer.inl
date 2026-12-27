#pragma once
#include "GameCore/AI/RockBandAnalyzer.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/RockBandAnalysis.hpp"
inline void GameCore::AI::RockBandAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline RockBandAnalyzer::RockBandAnalyzer()
    : m_analyzers(nullptr), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void RockBandAnalyzer::Initialize(::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner) {
    m_analyzers = &analyzers;
    m_owner = owner;
}
}
