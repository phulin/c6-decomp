#pragma once
#include "GameCore/AI/Tactical.hpp"
#include "FAutoVariableAccess.inl"
inline bool GameCore::AI::Tactical::IsInitialized() const {
    return m_Initialized;
}
namespace GameCore::AI {
inline void Tactical::PlotChaseTargetMoves() {
    GatherUnitMoveList();
    if (m_UnitsForMove.size()) ExecuteChaseTargetMoves();
}
}
namespace GameCore::AI {
inline void Tactical::EstablishPriorities() {
    m_prioritizedMoves.edit().Update();
}
}
