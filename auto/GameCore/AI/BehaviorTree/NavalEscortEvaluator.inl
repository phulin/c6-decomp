#pragma once
#include "GameCore/AI/BehaviorTree/NavalEscortEvaluator.hpp"
namespace GameCore::AI::BehaviorTree {
inline NavalEscortEvaluator::NavalEscortEvaluator(uint numNeeded, const GameCore::PlotCoord & center, int range)
    : m_escortsNeeded(numNeeded), m_opCenter(center), m_range(range) {}
}
