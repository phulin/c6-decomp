#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.parts/NavalEscortEvaluator.hpp"
namespace GameCore::AI::BehaviorTree {
inline NavalEscortEvaluator::NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range)
    : m_escortsNeeded(numNeeded), m_opCenter(center), m_range(range) {}
}
