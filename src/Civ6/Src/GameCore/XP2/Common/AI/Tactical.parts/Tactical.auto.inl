#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
namespace GameCore::AI {
inline void Tactical::ExecuteMoveToPlot(PlotCoord kLocation, bool bSaveMoves) {
    ExecuteMoveToPlot(m_UnitsForMove[0].GetID(), kLocation, bSaveMoves);
}
}
