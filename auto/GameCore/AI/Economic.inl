#pragma once
#include "GameCore/AI/Economic.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::AI {
inline GameCore::FixedPoint Economic::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost.get()[static_cast<int>(yield)];
}
}
