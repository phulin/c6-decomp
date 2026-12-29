#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::AI {
inline void Tactical::ExecuteMoveToPlot(PlotCoord kLocation, bool bSaveMoves) {
    ExecuteMoveToPlot(m_UnitsForMove[0].GetID(), kLocation, bSaveMoves);
}
}
