#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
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
