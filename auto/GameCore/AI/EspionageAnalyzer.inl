#pragma once
#include "GameCore/AI/EspionageAnalyzer.hpp"
#include "Types/Vector.inl"
#include "GameCore/AI/EspionageCityAnalysis.inl"
namespace GameCore::AI {
inline EspionageAnalyzer::EspionageAnalyzer() {
    m_analyzers = nullptr;
    m_playerId = static_cast<PlayerTypes>(-1);
    m_isUpdated = false;
}
}
namespace GameCore::AI {
inline void EspionageAnalyzer::Initialize(
    ::Types::Vector<EspionageCityAnalysis, ::Types::LinearAlloc::Default<1, 0>>& analyzers, PlayerTypes playerId) {
    m_analyzers = &analyzers;
    m_playerId = playerId;
    m_isUpdated = false;
}
}
