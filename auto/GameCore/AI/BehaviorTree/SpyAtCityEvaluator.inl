#pragma once
#include "GameCore/AI/BehaviorTree/SpyAtCityEvaluator.hpp"
namespace GameCore::AI::BehaviorTree {
inline SpyAtCityEvaluator::SpyAtCityEvaluator(const GameCore::PlotCoord & destination)
    : m_destination(destination) {}
}
