#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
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
